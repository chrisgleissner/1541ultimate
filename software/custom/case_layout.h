// Where the case LEDs of the C64 Ultimate sit, for the lighting patterns.
//
// Measured by lighting one LED at a time in Programmatic mode: 84 LEDs. 0-29
// run left to right along the lower front edge, 30-59 left to right along the
// upper front edge, and 60-83 left to right under the keys, from the left edge of
// the key block to its right end, short of the function keys.
#ifndef CUSTOM_CASE_LAYOUT_H_
#define CUSTOM_CASE_LAYOUT_H_

#define CASE_LEDS     84
#define CASE_COLUMNS  30

typedef enum {
    e_case_single = 0,
    e_case_left_to_right,
    e_case_right_to_left,
    e_case_serpentine,
    e_case_outward,
} case_pattern_t;

// Column of an LED, 0 (left) to CASE_COLUMNS - 1.
static inline int case_led_column(int led)
{
    if (led < 60) {
        return led % CASE_COLUMNS;
    }
    return ((led - 60) * 26) / 23; // the strip under the keys is shorter
}

// Which color of the ring an LED shows; 0 is where a new color appears.
static inline int case_ring_position(case_pattern_t pattern, int led)
{
    int column = case_led_column(led);
    switch (pattern) {
    case e_case_left_to_right:
        return (column * (CASE_LEDS - 1)) / (CASE_COLUMNS - 1);
    case e_case_right_to_left:
        return ((CASE_COLUMNS - 1 - column) * (CASE_LEDS - 1)) / (CASE_COLUMNS - 1);
    case e_case_serpentine:
        // under the keys from the left, back along the upper edge, then the lower
        if (led >= 60) {
            return led - 60;
        }
        return led >= 30 ? 24 + (59 - led) : 54 + led;
    case e_case_outward: {
        int d = 2 * column - (CASE_COLUMNS - 1);
        return ((d < 0 ? -d : d) * (CASE_LEDS - 1)) / (CASE_COLUMNS - 1);
    }
    default:
        return 0;
    }
}

#endif /* CUSTOM_CASE_LAYOUT_H_ */
