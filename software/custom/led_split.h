// Included by software/u64/led_strip.cc before LedStrip's functions.

// $D200-$D3FF reaches the LED controllers while either the case light or the
// keyboard is in Programmatic mode. Both settings share this one switch.
static volatile bool custom_case_programmatic;
static volatile bool custom_keyboard_programmatic;

static void custom_update_led_split(void)
{
    C64_VIC_SPLIT = (custom_case_programmatic || custom_keyboard_programmatic) ? 1 : 0;
}
