// Host test of the case LED maps and the Auto SID timing: make -C software/custom/tests
#include <assert.h>
#include <stdio.h>
#include "../case_layout.h"
#include "../sid_activity.h"

int main()
{
    for (int led = 0; led < CASE_LEDS; led++) {
        assert(case_led_column(led) >= 0 && case_led_column(led) < CASE_COLUMNS);
        for (int p = e_case_single; p <= e_case_outward; p++) {
            int position = case_ring_position((case_pattern_t)p, led);
            assert(position >= 0 && position < CASE_LEDS);
        }
    }
    // the two front strips run in parallel from the left
    assert(case_ring_position(e_case_left_to_right, 0) == 0);
    assert(case_ring_position(e_case_left_to_right, 30) == 0);
    assert(case_ring_position(e_case_left_to_right, 29) == CASE_LEDS - 1);
    assert(case_ring_position(e_case_right_to_left, 59) == 0);
    // a color moving outward starts in the middle
    assert(case_ring_position(e_case_outward, 14) < 4 && case_ring_position(e_case_outward, 0) == CASE_LEDS - 1);
    // the serpentine visits every position once
    bool seen[CASE_LEDS] = { false };
    for (int led = 0; led < CASE_LEDS; led++) {
        int position = case_ring_position(e_case_serpentine, led);
        assert(!seen[position]);
        seen[position] = true;
    }

    sid_activity_t a = { false, 0 };
    assert(!sid_activity_update(a, 0, 100, 50));
    assert(sid_activity_update(a, 7, 200, 50));
    assert(sid_activity_update(a, 0, 249, 50));
    assert(!sid_activity_update(a, 0, 250, 50));
    // across the wrap of the tick counter
    assert(sid_activity_update(a, 1, 0xFFFFFFF0u, 50));
    assert(sid_activity_update(a, 0, 20, 50));
    assert(!sid_activity_update(a, 0, 40, 50));

    puts("case_layout_test: OK");
    return 0;
}
