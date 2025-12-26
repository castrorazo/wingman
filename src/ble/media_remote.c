#include "media_remote.h"
#include <zephyr/kernel.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/settings/settings.h>
#include <zephyr/sys/printk.h>

/* * HID Report Map: This is a "map" that tells the connected device (Phone/PC) 
 * exactly what kind of HID device this is. 
 * This specific map defines a "Consumer Control" device (Media Keys).
 */
static const uint8_t hid_report_map[] = {
    0x05, 0x0C,
    0x09, 0x01,
    0xA1, 0x01,
    0x85, 0x01,
    0x15, 0x00,
    0x25, 0x01,
    0x75, 0x01,
    0x95, 0x08,
    0x09, 0xCD,
    0x09, 0xB5,
    0x09, 0xB6,
    0x09, 0xE9,
    0x09, 0xEA,
    0x09, 0xE2,
    0x09, 0xB0,
    0x09, 0xB1,
    0x81, 0x02,
    0xC0
};
/* HID Information: Defines the HID version (1.1) and device capabilities. */
static const uint8_t hid_info[] = { 0x11, 0x01, 0x00, 0x02 };
/* Report Reference: Links the report to an ID (0x01) and type (Input). */
static const uint8_t report_ref[] = { 0x01, 0x01 };
static uint8_t protocol_mode = 0x01;
/* Bitmask definitions for specific media keys based on the HID map above */
#define KEY_PLAY_PAUSE    BIT(0)
#define KEY_NEXT_TRACK    BIT(1)
#define KEY_PREV_TRACK    BIT(2)
#define KEY_VOLUME_UP     BIT(3)
#define KEY_VOLUME_DOWN   BIT(4)
#define KEY_MUTE          BIT(5)

//these variables will persist and retain the value between function calls. 
static struct bt_conn *current_conn;   // Pointer to the active BLE connection
static bool is_connected = false;       // True if a device is physically connected
static bool notifications_enabled = false; // True if the Phone/PC has subscribed to key presses
static uint8_t hid_report[2] = {0x01, 0x00}; // The actual data packet sent over BLE

/* Debounce - prevent rapid button presses */
static int64_t last_key_time = 0;
#define DEBOUNCE_MS 200

/* Forward declarations */
static int start_advertising(void);

/* GATT Callbacks */
static ssize_t read_hid_info(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                             void *buf, uint16_t len, uint16_t offset)
{
    return bt_gatt_attr_read(conn, attr, buf, len, offset, hid_info, sizeof(hid_info));
}

static ssize_t read_report_map(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                               void *buf, uint16_t len, uint16_t offset)
{
    return bt_gatt_attr_read(conn, attr, buf, len, offset, hid_report_map, sizeof(hid_report_map));
}

static ssize_t read_protocol_mode(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                                  void *buf, uint16_t len, uint16_t offset)
{
    return bt_gatt_attr_read(conn, attr, buf, len, offset, &protocol_mode, sizeof(protocol_mode));
}

static ssize_t write_protocol_mode(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                                   const void *buf, uint16_t len, uint16_t offset, uint8_t flags)
{
    if (len != 1) return BT_GATT_ERR(BT_ATT_ERR_INVALID_ATTRIBUTE_LEN);
    protocol_mode = *((uint8_t *)buf);
    printk("Protocol mode: %d\n", protocol_mode);
    return len;
}

static ssize_t read_report(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                           void *buf, uint16_t len, uint16_t offset)
{
    return bt_gatt_attr_read(conn, attr, buf, len, offset, &hid_report[1], 1);
}

static ssize_t read_report_ref(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                               void *buf, uint16_t len, uint16_t offset)
{
    return bt_gatt_attr_read(conn, attr, buf, len, offset, report_ref, sizeof(report_ref));
}

static void ccc_changed(const struct bt_gatt_attr *attr, uint16_t value)
{
    notifications_enabled = (value == BT_GATT_CCC_NOTIFY);
    printk("HID notifications %s\n", notifications_enabled ? "enabled" : "disabled");
}

static ssize_t write_ctrl_point(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                                const void *buf, uint16_t len, uint16_t offset, uint8_t flags)
{
    printk("HID Control Point: %d\n", *((uint8_t *)buf));
    return len;
}

/* HID Service */
BT_GATT_SERVICE_DEFINE(hid_svc,
    BT_GATT_PRIMARY_SERVICE(BT_UUID_HIDS),
    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_INFO, BT_GATT_CHRC_READ, BT_GATT_PERM_READ,
                           read_hid_info, NULL, NULL),
    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_REPORT_MAP, BT_GATT_CHRC_READ, BT_GATT_PERM_READ,
                           read_report_map, NULL, NULL),
    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_PROTOCOL_MODE,
                           BT_GATT_CHRC_READ | BT_GATT_CHRC_WRITE_WITHOUT_RESP,
                           BT_GATT_PERM_READ | BT_GATT_PERM_WRITE,
                           read_protocol_mode, write_protocol_mode, NULL),
    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_REPORT,
                           BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY,
                           BT_GATT_PERM_READ_ENCRYPT,
                           read_report, NULL, NULL),
    BT_GATT_CCC(ccc_changed, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE_ENCRYPT),
    BT_GATT_DESCRIPTOR(BT_UUID_HIDS_REPORT_REF, BT_GATT_PERM_READ,
                       read_report_ref, NULL, NULL),
    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_CTRL_POINT,
                           BT_GATT_CHRC_WRITE_WITHOUT_RESP,
                           BT_GATT_PERM_WRITE,
                           NULL, write_ctrl_point, NULL),
);

static const struct bt_gatt_attr *report_attr = &hid_svc.attrs[8];

/* Connection Callbacks */
/****These functions manage the lifecycle of the Bluetooth radio. *****/

//riggered when a device connects. It immediately requests Security Level 2 (pairing/encryption),
// which is required for HID devices.
static void connected(struct bt_conn *conn, uint8_t err)
{
    if (err) {
        printk("BLE connection failed (err %u)\n", err);
        return;
    }
    
    char addr[BT_ADDR_LE_STR_LEN];
    bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));
    printk("BLE connected to %s\n", addr);
    
    current_conn = bt_conn_ref(conn);
    is_connected = true;
    
    int sec_err = bt_conn_set_security(conn, BT_SECURITY_L2);
    if (sec_err) {
        printk("Security request failed (err %d)\n", sec_err);
    } else {
        printk("Security requested\n");
    }
}
//Cleans up memory and calls start_advertising() so the board can be found again.
static void disconnected(struct bt_conn *conn, uint8_t reason)
{
    printk("BLE disconnected (reason %u)\n", reason);
    
    if (current_conn) {
        bt_conn_unref(current_conn);
        current_conn = NULL;
    }
    is_connected = false;
    notifications_enabled = false;
    
    k_msleep(500);
    start_advertising();
}

static void security_changed(struct bt_conn *conn, bt_security_t level,
                             enum bt_security_err err)
{
    char addr[BT_ADDR_LE_STR_LEN];
    bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

    if (err) {
        printk("Security failed: %s level %u err %d\n", addr, level, err);
    } else {
        printk("Security changed: %s level %u\n", addr, level);
    }
}

BT_CONN_CB_DEFINE(conn_callbacks) = {
    .connected = connected,
    .disconnected = disconnected,
    .security_changed = security_changed,
};

/* Advertising */
static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
    BT_DATA_BYTES(BT_DATA_UUID16_ALL, BT_UUID_16_ENCODE(BT_UUID_HIDS_VAL)),
    BT_DATA_BYTES(BT_DATA_GAP_APPEARANCE, 0x80, 0x01),
};

static const struct bt_data sd[] = {
    BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME, sizeof(CONFIG_BT_DEVICE_NAME) - 1),
};

static int start_advertising(void)
{
    struct bt_le_adv_param adv_param = {
        .id = BT_ID_DEFAULT,
        .sid = 0,
        .secondary_max_skip = 0,
        .options = BT_LE_ADV_OPT_CONN,
        .interval_min = BT_GAP_ADV_FAST_INT_MIN_2,
        .interval_max = BT_GAP_ADV_FAST_INT_MAX_2,
        .peer = NULL,
    };

    int err = bt_le_adv_start(&adv_param, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));
    if (err && err != -EALREADY) {
        printk("Advertising failed (err %d)\n", err);
        return err;
    }
    printk("BLE advertising started\n");
    return 0;
}

static void bt_ready_cb(int err)
{
    if (err) {
        printk("Bluetooth init failed (err %d)\n", err);
        return;
    }

    printk("Bluetooth initialized\n");

    if (IS_ENABLED(CONFIG_SETTINGS)) {
        settings_load();
        printk("Settings loaded\n");
    }

    k_msleep(100);
    start_advertising();
}

/* Simple key send with debounce */
static void send_consumer_key(uint8_t key)
{
    int64_t now = k_uptime_get();

    /* Debounce - ignore if pressed too quickly */
    if ((now - last_key_time) < DEBOUNCE_MS) {
        printk("Debounced\n");
        return;
    }
    last_key_time = now;

    if (!is_connected || !current_conn) {
        printk("Not connected\n");
        return;
    }

    if (!notifications_enabled) {
        printk("Notifications not enabled\n");
        return;
    }

    printk("Sending key: 0x%02X\n", key);

    /* Key press */
    hid_report[1] = key;
    bt_gatt_notify(current_conn, report_attr, &hid_report[1], 1);

    /* Short delay then release */
    k_msleep(30);

    /* Key release */
    hid_report[1] = 0x00;
    bt_gatt_notify(current_conn, report_attr, &hid_report[1], 1);
}

/* Public API */
int media_remote_init(void)
{
    int err = bt_enable(bt_ready_cb);
    if (err) {
        printk("bt_enable failed (err %d)\n", err);
        return err;
    }
    return 0;
}

int media_remote_advertise(void)
{
    return start_advertising();
}

bool media_remote_is_connected(void)
{
    return is_connected && notifications_enabled;
}

void media_remote_play_pause(void)
{
    printk("Play/Pause\n");
    send_consumer_key(KEY_PLAY_PAUSE);
}

void media_remote_next_track(void)
{
    printk("Next Track\n");
    send_consumer_key(KEY_NEXT_TRACK);
}

void media_remote_prev_track(void)
{
    printk("Previous Track\n");
    send_consumer_key(KEY_PREV_TRACK);
}

void media_remote_volume_up(void)
{
    printk("Volume Up\n");
    send_consumer_key(KEY_VOLUME_UP);
}

void media_remote_volume_down(void)
{
    printk("Volume Down\n");
    send_consumer_key(KEY_VOLUME_DOWN);
}

void media_remote_mute(void)
{
    printk("Mute\n");
    send_consumer_key(KEY_MUTE);
}