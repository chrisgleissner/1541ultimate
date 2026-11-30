// Included by software/u64/led_strip.cc only, at its end.
//
// Lighting of the keyboard with LEDs (C64 Ultimate). The settings carry the
// names and values the stock firmware offers in "Keyboard Lighting", so a REST
// client works with both. The controller is at U64II_BLINGBOARD_LEDS and is
// driven like the case light controller.
#if U64 == 2

#include "keyboard_layout.h"
#include "sid_session_state.h"

#define CFG_KB_MODE        0x01
#define CFG_KB_AUTO_SID    0x02
#define CFG_KB_PATTERN     0x03
#define CFG_KB_SIDSELECT   0x04
#define CFG_KB_INTENSITY   0x05
#define CFG_KB_FIXED_COLOR 0x06
#define CFG_KB_FIXED_TINT  0x07

typedef enum {
    e_kb_off = 0,
    e_kb_fixed,
    e_kb_sid,
    e_kb_rainbow,
    e_kb_sparkle,
    e_kb_default,
    e_kb_programmatic,
} kb_mode_t;

#define KB_DEFAULT_COLOR 15 // Royal Blue

static const char *kb_modes[] = { "Off", "Fixed Color", "SID Music", "Rainbow", "Rainbow Sparkle",
                                  "Default", "Programmatic" };
static const char *kb_patterns[] = { "Single Color", "Left to Right", "Right to Left", "Outward", "Circular" };
static const char *kb_sidsel[] = { "UltiSID1-A", "UltiSID1-B", "UltiSID1-C", "UltiSID1-D",
                                   "UltiSID2-A", "UltiSID2-B", "UltiSID2-C", "UltiSID2-D" };
static const char *kb_en_dis[] = { "Disabled", "Enabled" };

static struct t_cfg_definition kb_cfg_definition[] = {
    { CFG_KB_MODE,        CFG_TYPE_ENUM,  "LedStrip Mode",          "%s", kb_modes,     0,  6,  e_kb_default },
    { CFG_KB_AUTO_SID,    CFG_TYPE_ENUM,  "LedStrip Auto SID Mode", "%s", kb_en_dis,    0,  1,  1  },
    { CFG_KB_PATTERN,     CFG_TYPE_ENUM,  "LedStrip Pattern",       "%s", kb_patterns,  0,  4,  0  },
    { CFG_KB_SIDSELECT,   CFG_TYPE_ENUM,  "LedStrip SID Select",    "%s", kb_sidsel,    0,  7,  0  },
    { CFG_KB_INTENSITY,   CFG_TYPE_VALUE, "Strip Intensity",        "%d", NULL,         0, 31,  6  },
    { CFG_KB_FIXED_COLOR, CFG_TYPE_ENUM,  "Fixed Color",            "%s", fixed_colors, 0, 24, KB_DEFAULT_COLOR },
    { CFG_KB_FIXED_TINT,  CFG_TYPE_ENUM,  "Color tint",             "%s", color_tints,  0,  3,  0  },
    { CFG_TYPE_END,       CFG_TYPE_END,   "", "", NULL, 0, 0, 0 }
};

#define KBLED_DATA ( (volatile uint8_t *)(U64II_BLINGBOARD_LEDS))
#define KBLED_PROTOCOL_WS 0x40 // LED_MAP value: normal data access, WS2812 output

class KeyboardLights : public ConfigurableObject
{
    volatile uint8_t mode, auto_sid, pattern, sidsel, intensity, hue, tint;
    volatile bool changed;
    int offset;
    uint32_t random;

    static int hot_effectuate(ConfigItem *item)
    {
        item->store->set_need_effectuate();
        item->store->effectuate();
        ((KeyboardLights *)item->store->get_first_object())->update_menu();
        return 1;
    }

    static void task(void *a)
    {
        ((KeyboardLights *)a)->run();
    }

    // The mode in effect: Auto SID Mode shows the music while the SID player runs.
    int active_mode(void)
    {
        if (auto_sid && custom_sid_session_active && mode != e_kb_off && mode != e_kb_programmatic) {
            return e_kb_sid;
        }
        return mode;
    }

    // Loads the controller's map; direct maps every byte to its own address.
    void load_map(bool direct, kb_pattern_t p)
    {
        KBLED_DATA[LED_MAP] = 1;
        for (int i = 0; i < 3 * KB_RING; i++) {
            KBLED_DATA[i] = (uint8_t)i;
        }
        if (!direct) {
            for (int led = 0; led < KB_LEDS; led++) {
                uint8_t bytes[3];
                keyboard_map_bytes(p, led, bytes);
                KBLED_DATA[3 * led + 0] = bytes[0];
                KBLED_DATA[3 * led + 1] = bytes[1];
                KBLED_DATA[3 * led + 2] = bytes[2];
            }
        }
        KBLED_DATA[LED_MAP] = KBLED_PROTOCOL_WS;
    }

    void show(int from)
    {
        KBLED_DATA[LED_INTENSITY] = intensity << 2;
        KBLED_DATA[LED_STARTADDR] = from;
        KBLED_DATA[LED_START] = 0;
    }

    // Writes one color at 'at' of the ring.
    void put(int at, RGB c)
    {
        KBLED_DATA[at + 0] = c.r;
        KBLED_DATA[at + 1] = c.g;
        KBLED_DATA[at + 2] = c.b;
    }

    // Adds a color at the start of the pattern; the older ones move along.
    void shift_in(RGB c)
    {
        put(offset, c);
        show(offset);
        offset = (offset <= 0) ? 3 * (KB_RING - 1) : offset - 3;
    }

    RGB selected_color(int color, int color_tint)
    {
        RGB c = { 255, 255, 255 };
        if (color < 24) {
            c = hue_index_to_rgb(color, 24);
        }
        return tint_with_white(c, tint_factors[color_tint]);
    }

    // A rainbow across the keyboard with single LEDs flashing white.
    void sparkle_frame(int phase)
    {
        random = random * 1103515245 + 12345;
        int flash = (random >> 16) % (4 * KB_LEDS);
        for (int led = 0; led < KB_LEDS; led++) {
            int band = pattern ? keyboard_ring_position((kb_pattern_t)pattern, led) : 0;
            RGB c = hue_index_to_rgb((phase + 768 - band * 12) % 768, 768);
            c = tint_with_white(c, tint_factors[tint]);
            if (led == flash) {
                c.r = c.g = c.b = 255;
            }
            KBLED_DATA[3 * led + 0] = c.g;
            KBLED_DATA[3 * led + 1] = c.r;
            KBLED_DATA[3 * led + 2] = c.b;
        }
        show(0);
    }

    void run(void)
    {
        int hue_phase = 0;
        int running = -1;

        setup_config_menu();
        effectuate_registered_settings();
        update_menu();

        while (1) {
            int now = active_mode();
            if (changed || now != running) {
                changed = false;
                running = now;
                offset = 0;
                // Sparkle writes each LED itself; Programmatic leaves the C64 in charge.
                bool direct = (now == e_kb_sparkle) || (now == e_kb_programmatic);
                bool single = (now == e_kb_off) || (now == e_kb_fixed) || (now == e_kb_default);
                load_map(direct, single ? e_kb_single : (kb_pattern_t)pattern);
                if (now != e_kb_programmatic) {
                    for (int i = 0; i < 3 * KB_RING; i++) {
                        KBLED_DATA[i] = 0;
                    }
                }
            }

            switch (running) {
            case e_kb_programmatic:
                vTaskDelay(50);
                break;
            case e_kb_fixed:
                put(0, selected_color(hue, tint));
                show(0);
                vTaskDelay(50);
                break;
            case e_kb_default:
                put(0, selected_color(KB_DEFAULT_COLOR, 0));
                show(0);
                vTaskDelay(50);
                break;
            case e_kb_sid: {
                RGB c;
                c.r = C64_VOICE_ADSR(sidsel * 4 + 0);
                c.g = C64_VOICE_ADSR(sidsel * 4 + 1);
                c.b = C64_VOICE_ADSR(sidsel * 4 + 2);
                shift_in(c);
                vTaskDelay(3);
                break;
            }
            case e_kb_rainbow:
                hue_phase = (hue_phase + 4) % 768;
                shift_in(tint_with_white(hue_index_to_rgb(hue_phase, 768), tint_factors[tint]));
                vTaskDelay(16);
                break;
            case e_kb_sparkle:
                hue_phase = (hue_phase + 4) % 768;
                sparkle_frame(hue_phase);
                vTaskDelay(16);
                break;
            default: // off
                put(0, RGB { 0, 0, 0 });
                show(0);
                vTaskDelay(200);
                break;
            }
        }
    }

    void setup_config_menu(void)
    {
        ConfigGroup *grp = ConfigGroupCollection :: getGroup(GROUP_NAME_LEDS, SORT_ORDER_CFG_LEDS);
        grp->append(ConfigItem::heading("Keyboard Lights"));
        grp->append(cfg->find_item(CFG_KB_MODE)->set_item_altname("Mode"));
        grp->append(cfg->find_item(CFG_KB_AUTO_SID)->set_item_altname("Auto SID Mode"));
        grp->append(cfg->find_item(CFG_KB_PATTERN)->set_item_altname("Pattern"));
        grp->append(cfg->find_item(CFG_KB_SIDSELECT)->set_item_altname("SID Select"));
        grp->append(cfg->find_item(CFG_KB_INTENSITY)->set_item_altname("Intensity"));
        grp->append(cfg->find_item(CFG_KB_FIXED_COLOR)->set_item_altname("Color"));
        grp->append(cfg->find_item(CFG_KB_FIXED_TINT)->set_item_altname("Tint"));
        grp->append(ConfigItem::separator());
    }

    void update_menu(void)
    {
        int m = cfg->get_value(CFG_KB_MODE);
        bool animated = (m == e_kb_sid) || (m == e_kb_rainbow) || (m == e_kb_sparkle);
        bool lit = (m != e_kb_off) && (m != e_kb_programmatic);
        cfg->find_item(CFG_KB_AUTO_SID)->setEnabled(lit);
        cfg->find_item(CFG_KB_PATTERN)->setEnabled(animated);
        cfg->find_item(CFG_KB_INTENSITY)->setEnabled(m != e_kb_off && m != e_kb_programmatic);
        cfg->find_item(CFG_KB_FIXED_COLOR)->setEnabled(m == e_kb_fixed);
        cfg->find_item(CFG_KB_FIXED_TINT)->setEnabled(m == e_kb_fixed || m == e_kb_rainbow || m == e_kb_sparkle);
    }

public:
    KeyboardLights() : changed(true), offset(0), random(1)
    {
        register_store(0x4B424C44, "Keyboard Lighting", kb_cfg_definition);
        cfg->set_sort_order(SORT_ORDER_CFG_LEDS);
        for (int id = CFG_KB_MODE; id <= CFG_KB_FIXED_TINT; id++) {
            cfg->set_change_hook(id, KeyboardLights :: hot_effectuate);
        }
        cfg->hide();
        xTaskCreate(KeyboardLights :: task, "Keyboard Lights", configMINIMAL_STACK_SIZE, this, PRIO_REALTIME, NULL);
    }

    void effectuate_settings(void)
    {
        mode      = cfg->get_value(CFG_KB_MODE);
        auto_sid  = cfg->get_value(CFG_KB_AUTO_SID);
        pattern   = cfg->get_value(CFG_KB_PATTERN);
        sidsel    = cfg->get_value(CFG_KB_SIDSELECT);
        intensity = cfg->get_value(CFG_KB_INTENSITY);
        hue       = cfg->get_value(CFG_KB_FIXED_COLOR);
        tint      = cfg->get_value(CFG_KB_FIXED_TINT);
        custom_keyboard_programmatic = (mode == e_kb_programmatic);
        custom_update_led_split();
        // The task reloads the map, also when the same mode is selected again,
        // which restores the lighting after a program wrote to the controller.
        changed = true;
    }
};

static void init_keyboard_lights(void *_a, void *_b)
{
    if (BLINGBOARD_INSTALLED) {
        new KeyboardLights();
    }
}
InitFunction keyboard_lights_init_func("Keyboard Lights", init_keyboard_lights, NULL, NULL, 62);

#endif // U64 == 2
