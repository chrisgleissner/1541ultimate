// Slot order for choosing a SID player target. Prefer built-in UltiSID engines
// when SID-reactive lighting is active because only they provide readable
// envelope data to the LED controllers.
#ifndef CUSTOM_SID_AUTOCONFIG_ORDER_H_
#define CUSTOM_SID_AUTOCONFIG_ORDER_H_

static inline int sid_autoconfig_slot(bool prefer_ultisid, int position)
{
    static const int socket_first[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    static const int ultisid_first[] = { 2, 3, 6, 7, 0, 1, 4, 5 };

    if (position < 0 || position >= 8) {
        return -1;
    }
    return prefer_ultisid ? ultisid_first[position] : socket_first[position];
}

#endif
