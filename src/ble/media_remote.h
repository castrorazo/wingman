#ifndef MEDIA_REMOTE_H
#define MEDIA_REMOTE_H

#include <stdbool.h>

/* Initialize BLE media remote */
int media_remote_init(void);

/* Start advertising */
int media_remote_advertise(void);

/* Check if connected */
bool media_remote_is_connected(void);

/* Media control commands */
void media_remote_play_pause(void);
void media_remote_next_track(void);
void media_remote_prev_track(void);
void media_remote_volume_up(void);
void media_remote_volume_down(void);
void media_remote_mute(void);

#endif