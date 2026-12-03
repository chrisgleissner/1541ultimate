// Host test for SID player target preference.
#include <assert.h>
#include <stdio.h>
#include "../sid_autoconfig_order.h"

int main()
{
    static const int socket_first[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    static const int ultisid_first[] = { 2, 3, 6, 7, 0, 1, 4, 5 };

    for (int position = 0; position < 8; position++) {
        assert(sid_autoconfig_slot(false, position) == socket_first[position]);
        assert(sid_autoconfig_slot(true, position) == ultisid_first[position]);
    }
    assert(sid_autoconfig_slot(true, -1) == -1);
    assert(sid_autoconfig_slot(true, 8) == -1);

    puts("sid_autoconfig_order_test: OK");
    return 0;
}
