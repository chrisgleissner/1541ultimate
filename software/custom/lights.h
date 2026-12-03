// Included by software/u64/led_strip.cc only, at its end.
//
// Case and keyboard lighting of the C64 Ultimate. The settings carry the names
// and values the stock firmware offers in "LED Strip Settings" and "Keyboard
// Lighting", so a REST client works with both, and the modes follow what the
// stock firmware 1.2.1 shows on the machine. Both controllers are driven like the
// upstream case light controller.
#if U64 == 2

#include "ids.h"
#include "case_layout.h"
#include "keyboard_layout.h"
#include "sid_activity.h"

typedef enum {
    e_light_off = 0,
    e_light_fixed,
    e_light_sid,
    e_light_rainbow,
    e_light_rainbow_sparkle,
    e_light_sparkle,
    e_light_default,
    e_light_programmatic,
} light_mode_t;

#define LIGHT_DEFAULT_COLOR   3                          // Amber: the "Default" mode
#define LIGHT_SID_HOLD        (4 * configTICK_RATE_HZ)   // silence before leaving Auto SID
#define LIGHT_RING            CASE_LEDS                  // colors in a controller's ring
static_assert(KB_RING == LIGHT_RING, "both controllers have the same ring");

static const char *case_modes[] = { "Off", "Fixed Color", "SID Music", "Rainbow", "Rainbow Sparkle",
                                    "Sparkle", "Default", "Programmatic" };
static const char *kb_modes[] = { "Off", "Fixed Color", "SID Music", "Rainbow", "Rainbow Sparkle",
                                  "Default", "Programmatic" };
// The keyboard has no "Sparkle": its values map to the modes by these tables.
static const uint8_t case_mode_ids[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
static const uint8_t kb_mode_ids[] = { 0, 1, 2, 3, 4, 6, 7 };
static const char *case_patterns[] = { "SingleColor", "Left to Right", "Right to Left", "Serpentine", "Outward" };
static const char *kb_patterns[] = { "Single Color", "Left to Right", "Right to Left", "Outward", "Circular" };
static const char *light_en_dis[] = { "Disabled", "Enabled" };

#define LIGHT_ITEMS(modes, mode_max, mode_def, patterns, intensity_def)                                    \
    { CFG_LED_MODE,        CFG_TYPE_ENUM,  "LedStrip Mode",          "%s", modes,        0, mode_max, mode_def }, \
    { CFG_LIGHT_AUTO_SID,  CFG_TYPE_ENUM,  "LedStrip Auto SID Mode", "%s", light_en_dis, 0,  1,  1 },       \
    { CFG_LED_PATTERN,     CFG_TYPE_ENUM,  "LedStrip Pattern",       "%s", patterns,     0,  4,  0 },       \
    { CFG_LED_SIDSELECT,   CFG_TYPE_ENUM,  "LedStrip SID Select",    "%s", sidsel,       0,  7,  0 },       \
    { CFG_LED_INTENSITY,   CFG_TYPE_VALUE, "Strip Intensity",        "%d", NULL,         0, 31,  intensity_def }, \
    { CFG_LED_FIXED_COLOR, CFG_TYPE_ENUM,  "Fixed Color",            "%s", fixed_colors, 0, 24, 15 },       \
    { CFG_LED_FIXED_TINT,  CFG_TYPE_ENUM,  "Color tint",             "%s", color_tints,  0,  3,  0 },       \
    { CFG_TYPE_END,        CFG_TYPE_END,   "", "", NULL, 0, 0, 0 }

static struct t_cfg_definition case_light_config[] = { LIGHT_ITEMS(case_modes, 7, 6, case_patterns, 25) };
static struct t_cfg_definition kb_light_config[] = { LIGHT_ITEMS(kb_modes, 6, 5, kb_patterns, 6) };

// What differs between the two controllers.
typedef struct {
    const char *store_name;
    const char *heading;
    uint32_t store_id;
    t_cfg_definition *items;
    const uint8_t *mode_ids;
    uint32_t base;
    int leds;
    uint8_t protocol; // LED_MAP value for normal data access
    bool green_first; // byte order of the LEDs
    int (*ring_position)(int pattern, int led);
} light_group_t;

static int case_group_position(int pattern, int led)
{
    return case_ring_position((case_pattern_t)pattern, led);
}

static int kb_group_position(int pattern, int led)
{
    return keyboard_ring_position((kb_pattern_t)pattern, led);
}

static const light_group_t case_light_group = { "LED Strip Settings", "Case Lights", 0x4C454453,
    case_light_config, case_mode_ids, C64_IO_LED, CASE_LEDS, 0x40, false, case_group_position };
static const light_group_t kb_light_group = { "Keyboard Lighting", "Keyboard Lights", 0x4B424C44,
    kb_light_config, kb_mode_ids, U64II_BLINGBOARD_LEDS, KB_LEDS, 0x40, true, kb_group_position };

// $D200-$D3FF reaches the controllers while either group is in Programmatic mode.
static volatile bool light_programmatic[2];
static volatile bool sid_lighting_requested[2];

bool custom_sid_lighting_active(void)
{
    return sid_lighting_requested[0] || sid_lighting_requested[1];
}

class Lights : public ConfigurableObject
{
    const light_group_t &group;
    const int index;
    volatile uint8_t mode, auto_sid, pattern, sidsel, intensity, hue, tint;
    volatile bool changed;
    volatile uint8_t *regs;
    int offset;
    uint32_t random;

    static int hot_effectuate(ConfigItem *item)
    {
        item->store->set_need_effectuate();
        item->store->effectuate();
        ((Lights *)item->store->get_first_object())->update_menu();
        return 1;
    }

    static void task(void *a)
    {
        ((Lights *)a)->run();
    }

    // Loads the controller's map: for each byte it sends, the ring address held at
    // the same offset. Direct maps every byte to its own address.
    void load_map(bool direct, int p)
    {
        regs[LED_MAP] = 1;
        for (int i = 0; i < 3 * LIGHT_RING; i++) {
            regs[i] = (uint8_t)i;
        }
        if (!direct) {
            for (int led = 0; led < group.leds; led++) {
                int base = 3 * group.ring_position(p, led);
                regs[3 * led + 0] = base + (group.green_first ? 1 : 0);
                regs[3 * led + 1] = base + (group.green_first ? 0 : 1);
                regs[3 * led + 2] = base + 2;
            }
        }
        regs[LED_MAP] = group.protocol;
    }

    void show(int from)
    {
        regs[LED_INTENSITY] = intensity << 2;
        regs[LED_STARTADDR] = from;
        regs[LED_START] = 0;
    }

    // Writes a color of the ring, which holds red, green, blue.
    void put(int at, RGB c)
    {
        regs[at + 0] = c.r;
        regs[at + 1] = c.g;
        regs[at + 2] = c.b;
    }

    // Adds a color at the start of the pattern; the older ones move along.
    void shift_in(RGB c)
    {
        put(offset, c);
        show(offset);
        offset = (offset <= 0) ? 3 * (LIGHT_RING - 1) : offset - 3;
    }

    RGB selected_color(int color, int color_tint)
    {
        RGB c = { 255, 255, 255 };
        if (color < 24) {
            c = hue_index_to_rgb(color, 24);
        }
        return tint_with_white(c, tint_factors[color_tint]);
    }

    // A base color, or a rainbow, with single LEDs flashing white.
    void sparkle_frame(bool rainbow, int phase)
    {
        random = random * 1103515245 + 12345;
        int flash = (random >> 16) % (2 * group.leds);
        for (int led = 0; led < group.leds; led++) {
            RGB c = selected_color(LIGHT_DEFAULT_COLOR, 0);
            if (rainbow) {
                int position = group.ring_position(pattern, led);
                c = hue_index_to_rgb((phase + 768 - 4 * position) % 768, 768);
                c = tint_with_white(c, tint_factors[tint]);
            }
            if (led == flash) {
                c.r = c.g = c.b = 255;
            }
            regs[3 * led + 0] = group.green_first ? c.g : c.r;
            regs[3 * led + 1] = group.green_first ? c.r : c.g;
            regs[3 * led + 2] = c.b;
        }
        show(0);
    }

    void run(void)
    {
        int phase = 0;
        int running = -1;
        sid_activity_t activity = { false, 0 };

        setup_config_menu();
        effectuate_registered_settings();
        update_menu();

        while (1) {
            RGB envelopes;
            envelopes.r = C64_VOICE_ADSR(sidsel * 4 + 0);
            envelopes.g = C64_VOICE_ADSR(sidsel * 4 + 1);
            envelopes.b = C64_VOICE_ADSR(sidsel * 4 + 2);
            bool sounding = sid_activity_update(activity, envelopes.r | envelopes.g | envelopes.b,
                                                xTaskGetTickCount(), LIGHT_SID_HOLD);
            int now = mode;
            if (auto_sid && sounding && now != e_light_off && now != e_light_programmatic) {
                now = e_light_sid;
            }
            if (changed || now != running) {
                changed = false;
                running = now;
                offset = 0;
                // The sparkle modes write each LED; Programmatic leaves the C64 in charge.
                bool direct = (now == e_light_rainbow_sparkle) || (now == e_light_sparkle) ||
                              (now == e_light_programmatic);
                bool moving = (now == e_light_sid) || (now == e_light_rainbow);
                load_map(direct, moving ? pattern : 0);
                if (now != e_light_programmatic) {
                    for (int i = 0; i < 3 * LIGHT_RING; i++) {
                        regs[i] = 0;
                    }
                }
                if (index == 0) {
                    U64_LEDSTRIP_EN = (now == e_light_off) ? 0 : 1;
                }
            }

            switch (running) {
            case e_light_fixed:
                put(0, selected_color(hue, tint));
                show(0);
                vTaskDelay(10);
                break;
            case e_light_default:
                put(0, selected_color(LIGHT_DEFAULT_COLOR, 0));
                show(0);
                vTaskDelay(10);
                break;
            case e_light_sid:
                shift_in(envelopes);
                vTaskDelay(3);
                break;
            case e_light_rainbow:
                phase = (phase + 4) % 768;
                shift_in(tint_with_white(hue_index_to_rgb(phase, 768), tint_factors[tint]));
                vTaskDelay(16);
                break;
            case e_light_rainbow_sparkle:
            case e_light_sparkle:
                phase = (phase + 4) % 768;
                sparkle_frame(running == e_light_rainbow_sparkle, phase);
                vTaskDelay(16);
                break;
            case e_light_off:
                put(0, RGB { 0, 0, 0 });
                show(0);
                vTaskDelay(50);
                break;
            default: // programmatic
                vTaskDelay(10);
                break;
            }
        }
    }

    void setup_config_menu(void)
    {
        static const uint8_t ids[] = { CFG_LED_MODE, CFG_LIGHT_AUTO_SID, CFG_LED_PATTERN, CFG_LED_SIDSELECT,
                                       CFG_LED_INTENSITY, CFG_LED_FIXED_COLOR, CFG_LED_FIXED_TINT };
        static const char *names[] = { "Mode", "Auto SID Mode", "Pattern", "SID Select", "Intensity",
                                       "Color", "Tint" };
        ConfigGroup *grp = ConfigGroupCollection :: getGroup(GROUP_NAME_LEDS, SORT_ORDER_CFG_LEDS);
        grp->append(ConfigItem::heading(group.heading));
        for (unsigned i = 0; i < sizeof(ids); i++) {
            grp->append(cfg->find_item(ids[i])->set_item_altname(names[i]));
        }
        grp->append(ConfigItem::separator());
    }

    void update_menu(void)
    {
        int m = group.mode_ids[cfg->get_value(CFG_LED_MODE)];
        bool lit = (m != e_light_off) && (m != e_light_programmatic);
        bool patterned = lit && (m != e_light_fixed) && (m != e_light_default) && (m != e_light_sparkle);
        // the music shows in its own mode, and in the others through Auto SID Mode
        bool sid = (m == e_light_sid) || (lit && cfg->get_value(CFG_LIGHT_AUTO_SID));
        cfg->find_item(CFG_LIGHT_AUTO_SID)->setEnabled(lit);
        cfg->find_item(CFG_LED_PATTERN)->setEnabled(patterned || sid);
        cfg->find_item(CFG_LED_SIDSELECT)->setEnabled(sid);
        cfg->find_item(CFG_LED_INTENSITY)->setEnabled(lit);
        cfg->find_item(CFG_LED_FIXED_COLOR)->setEnabled(m == e_light_fixed);
        cfg->find_item(CFG_LED_FIXED_TINT)->setEnabled(m == e_light_fixed || (patterned && m != e_light_sid));
    }

public:
    Lights(const light_group_t &g, int which) : group(g), index(which), mode(0), auto_sid(0), pattern(0),
        sidsel(0), intensity(0), hue(0), tint(0), changed(true), regs((volatile uint8_t *)g.base),
        offset(0), random(1 + which)
    {
        register_store(g.store_id, g.store_name, g.items);
        cfg->set_sort_order(SORT_ORDER_CFG_LEDS);
        for (t_cfg_definition *d = g.items; d->type != CFG_TYPE_END; d++) {
            cfg->set_change_hook(d->id, Lights :: hot_effectuate);
        }
        cfg->hide();
        xTaskCreate(Lights :: task, g.heading, configMINIMAL_STACK_SIZE, this, PRIO_REALTIME, NULL);
    }

    void effectuate_settings(void)
    {
        mode      = group.mode_ids[cfg->get_value(CFG_LED_MODE)];
        auto_sid  = cfg->get_value(CFG_LIGHT_AUTO_SID);
        pattern   = cfg->get_value(CFG_LED_PATTERN);
        sidsel    = cfg->get_value(CFG_LED_SIDSELECT);
        intensity = cfg->get_value(CFG_LED_INTENSITY);
        hue       = cfg->get_value(CFG_LED_FIXED_COLOR);
        tint      = cfg->get_value(CFG_LED_FIXED_TINT);
        sid_lighting_requested[index] =
            (mode == e_light_sid) ||
            (auto_sid && mode != e_light_off && mode != e_light_programmatic);
        light_programmatic[index] = (mode == e_light_programmatic);
        C64_VIC_SPLIT = (light_programmatic[0] || light_programmatic[1]) ? 1 : 0;
        // The task reloads the map, also when the same mode is selected again,
        // which restores the lighting after a program wrote to the controller.
        changed = true;
    }
};

// This fork targets the C64 Ultimate. Nothing the firmware can read told it apart
// from an Elite II (BLINGBOARD_INSTALLED reads 0 on it, and the board revision is
// the same), so every U64==2 build drives both controllers.
bool custom_lights_init(void)
{
    new Lights(case_light_group, 0);
    new Lights(kb_light_group, 1);
    return true;
}

#else

bool custom_sid_lighting_active(void)
{
    return false;
}

bool custom_lights_init(void)
{
    return false;
}

#endif // U64 == 2
