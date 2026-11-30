// Host test of the keyboard LED maps: make -C software/custom/tests
#include <assert.h>
#include <stdio.h>
#include "../keyboard_layout.h"

int main()
{
    for (int led = 0; led < KB_LEDS; led++) {
        kb_position_t p = keyboard_led_position(led);
        assert(p.x < KB_WIDTH && p.y < KB_HEIGHT);
        for (int pattern = e_kb_single; pattern <= e_kb_circular; pattern++) {
            uint8_t bytes[3];
            keyboard_map_bytes((kb_pattern_t)pattern, led, bytes);
            int position = keyboard_ring_position((kb_pattern_t)pattern, led);
            assert(position >= 0 && position < KB_RING);
            // green, red, blue of one ring color, inside the 252 color bytes
            assert(bytes[1] == 3 * position && bytes[0] == bytes[1] + 1 && bytes[2] == bytes[1] + 2);
        }
        assert(keyboard_ring_position(e_kb_single, led) == 0);
        assert(keyboard_ring_position(e_kb_left_to_right, led) +
               keyboard_ring_position(e_kb_right_to_left, led) == KB_WIDTH - 1);
    }
    // The measured wiring: the space bar runs right to left, then the rows of
    // keys run alternately left to right and right to left, bottom to top.
    for (int led = 0; led < KB_SPACE_LEDS; led++) {
        assert(keyboard_led_position(led).y == KB_HEIGHT - 1);
        assert(led == 0 || keyboard_led_position(led).x < keyboard_led_position(led - 1).x);
    }
    static const struct { int first, last, y, step; } rows[] = {
        { 5, 20, 3, 1 }, { 21, 36, 2, -1 }, { 37, 52, 1, 1 }, { 53, 69, 0, -1 },
    };
    for (int r = 0; r < 4; r++) {
        for (int led = rows[r].first; led <= rows[r].last; led++) {
            assert(keyboard_led_position(led).y == rows[r].y);
            assert(led == rows[r].first ||
                   rows[r].step * (keyboard_led_position(led).x - keyboard_led_position(led - 1).x) > 0);
        }
    }
    // The function keys F7, F5, F3 and F1 form the rightmost column.
    const int function_keys[] = { 20, 21, 52, 53 };
    for (int f = 0; f < 4; f++) {
        assert(keyboard_led_position(function_keys[f]).x == keyboard_led_position(20).x);
        assert(keyboard_led_position(function_keys[f]).y == 3 - f);
    }
    assert(keyboard_led_position(KB_SHIFT_LOCK).y == 2);
    assert(keyboard_led_position(KB_BACK).y == 0);

    puts("keyboard_layout_test: OK");
    return 0;
}
