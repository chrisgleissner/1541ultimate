// Host test of the settings the SID player session borrows: make -C software/custom/tests
#include <assert.h>
#include <stdio.h>
#include "../sid_override.h"

int main()
{
    sid_override_t o = { 0, 0 };
    // a session borrows the setting and gives it back
    assert(sid_override_user(o, false, 3) == 3);
    o.applied = 1;
    assert(sid_override_end(o, 1) == 3);
    // a second tune during the session keeps the user's value
    assert(sid_override_user(o, true, 1) == 3);
    // the user changes the setting while a tune plays: it stays
    assert(sid_override_end(o, 4) == 4);
    // and the next tune of the same session takes it as the user's value
    assert(sid_override_user(o, true, 4) == 4);
    o.applied = 0;
    assert(sid_override_end(o, 0) == 4);

    puts("sid_override_test: OK");
    return 0;
}
