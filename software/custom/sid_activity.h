// Auto SID Mode: the lights show the music while the selected SID sounds, and go
// back to the configured mode after a few seconds of silence.
#ifndef CUSTOM_SID_ACTIVITY_H_
#define CUSTOM_SID_ACTIVITY_H_

#include <stdint.h>

typedef struct {
    bool     sounding;
    uint32_t last; // time of the last sound
} sid_activity_t;

// 'level' is non-zero while a voice sounds; 'now' and 'hold' share a time unit.
static inline bool sid_activity_update(sid_activity_t &a, int level, uint32_t now, uint32_t hold)
{
    if (level) {
        a.sounding = true;
        a.last = now;
    } else if (a.sounding && (now - a.last) >= hold) {
        a.sounding = false;
    }
    return a.sounding;
}

#endif /* CUSTOM_SID_ACTIVITY_H_ */
