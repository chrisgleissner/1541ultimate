// Where the keyboard LEDs sit, for the lighting patterns.
//
// Measured on a C64 Ultimate (firmware 1.2.1) by lighting one LED at a time in
// Programmatic mode and photographing the keyboard: 71 LEDs, one per key and
// five under the space bar. LED 35 is at the shift lock position and showed no
// light; LED 70 is a single light at the back, above the gap between the main
// key block and the function keys. The horizontal positions follow the key
// widths of the C64 keyboard.
#ifndef CUSTOM_KEYBOARD_LAYOUT_H_
#define CUSTOM_KEYBOARD_LAYOUT_H_

#include <stdint.h>

#define KB_LEDS          71
#define KB_SPACE_LEDS    5
#define KB_SHIFT_LOCK    35
#define KB_BACK          70
// Positions in the controller's color ring, which holds 84 colors.
#define KB_RING          84

// Horizontal positions are key centres in half key widths, 0 (left) to
// KB_WIDTH - 1; rows run from 0 (number row) to KB_HEIGHT - 1 (space bar).
#define KB_WIDTH         38
#define KB_HEIGHT        5

typedef enum {
    e_kb_single = 0,
    e_kb_left_to_right,
    e_kb_right_to_left,
    e_kb_outward,
    e_kb_circular,
} kb_pattern_t;

typedef struct { uint8_t x, y; } kb_position_t;

static inline kb_position_t keyboard_led_position(int led)
{
    static const kb_position_t positions[KB_LEDS] = {
        { 22, 4 }, //  0 SPACE
        { 19, 4 }, //  1 SPACE
        { 15, 4 }, //  2 SPACE
        { 11, 4 }, //  3 SPACE
        {  8, 4 }, //  4 SPACE
        {  1, 3 }, //  5 C=
        {  4, 3 }, //  6 LSHIFT
        {  6, 3 }, //  7 Z
        {  8, 3 }, //  8 X
        { 10, 3 }, //  9 C
        { 12, 3 }, // 10 V
        { 14, 3 }, // 11 B
        { 16, 3 }, // 12 N
        { 18, 3 }, // 13 M
        { 20, 3 }, // 14 ,
        { 22, 3 }, // 15 .
        { 24, 3 }, // 16 /
        { 26, 3 }, // 17 RSHIFT
        { 29, 3 }, // 18 CRSRDOWN
        { 31, 3 }, // 19 CRSRRIGHT
        { 36, 3 }, // 20 F7
        { 36, 2 }, // 21 F5
        { 30, 2 }, // 22 RETURN
        { 27, 2 }, // 23 =
        { 25, 2 }, // 24 ;
        { 23, 2 }, // 25 :
        { 21, 2 }, // 26 L
        { 19, 2 }, // 27 K
        { 17, 2 }, // 28 J
        { 15, 2 }, // 29 H
        { 13, 2 }, // 30 G
        { 11, 2 }, // 31 F
        {  9, 2 }, // 32 D
        {  7, 2 }, // 33 S
        {  5, 2 }, // 34 A
        {  3, 2 }, // 35 SHIFTLOCK
        {  1, 2 }, // 36 RUN/STOP
        {  2, 1 }, // 37 CTRL
        {  4, 1 }, // 38 Q
        {  6, 1 }, // 39 W
        {  8, 1 }, // 40 E
        { 10, 1 }, // 41 R
        { 12, 1 }, // 42 T
        { 14, 1 }, // 43 Y
        { 16, 1 }, // 44 U
        { 18, 1 }, // 45 I
        { 20, 1 }, // 46 O
        { 22, 1 }, // 47 P
        { 24, 1 }, // 48 @
        { 26, 1 }, // 49 *
        { 28, 1 }, // 50 UPARROW
        { 30, 1 }, // 51 RESTORE
        { 36, 1 }, // 52 F3
        { 36, 0 }, // 53 F1
        { 31, 0 }, // 54 INST/DEL
        { 29, 0 }, // 55 CLR/HOME
        { 27, 0 }, // 56 POUND
        { 25, 0 }, // 57 -
        { 23, 0 }, // 58 +
        { 21, 0 }, // 59 0
        { 19, 0 }, // 60 9
        { 17, 0 }, // 61 8
        { 15, 0 }, // 62 7
        { 13, 0 }, // 63 6
        { 11, 0 }, // 64 5
        {  9, 0 }, // 65 4
        {  7, 0 }, // 66 3
        {  5, 0 }, // 67 2
        {  3, 0 }, // 68 1
        {  1, 0 }, // 69 LARROW
        { 33, 0 }, // 70 back, between the key block and the function keys
    };
    return positions[led];
}

// Which color of the ring an LED shows. A new color enters at position 0 and
// moves to higher positions, so the position is the distance an LED is from where
// the pattern starts.
static inline int keyboard_ring_position(kb_pattern_t pattern, int led)
{
    kb_position_t p = keyboard_led_position(led);
    // Twice the offset from the centre of the keyboard, rows scaled to the
    // width of a key (two positions).
    int dx = 2 * p.x - (KB_WIDTH - 1);
    int dy = 2 * (2 * p.y - (KB_HEIGHT - 1));
    switch (pattern) {
    case e_kb_left_to_right:
        return p.x;
    case e_kb_right_to_left:
        return KB_WIDTH - 1 - p.x;
    case e_kb_outward:
        return (dx < 0 ? -dx : dx) / 2;
    case e_kb_circular: {
        // Angle around the centre in 48 steps, from a "diamond angle" that needs
        // no trigonometry: 12 steps per quadrant.
        int ax = dx < 0 ? -dx : dx;
        int ay = dy < 0 ? -dy : dy;
        int step = (ax + ay) ? (12 * ay) / (ax + ay) : 0;
        if (dx >= 0) {
            return dy >= 0 ? step : (48 - step) % 48;
        }
        return dy >= 0 ? 24 - step : 24 + step;
    }
    default:
        return 0;
    }
}

// The controller reads, for each byte it sends, the ring address held at the same
// offset of its map. The keyboard LEDs take green, red, blue; the ring holds red,
// green, blue.
static inline void keyboard_map_bytes(kb_pattern_t pattern, int led, uint8_t bytes[3])
{
    int base = 3 * keyboard_ring_position(pattern, led);
    bytes[0] = base + 1;
    bytes[1] = base + 0;
    bytes[2] = base + 2;
}

#endif /* CUSTOM_KEYBOARD_LAYOUT_H_ */
