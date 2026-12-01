// Included by software/u64/u64_config.cc only.
#if U64 == 2

#include "sid_override.h"

// While the SID player runs, the machine uses the video standard the tune was
// made for, and the player may set the CPU speed through $D031 for fast forward
// and rewind. The values go into the store, because the C64 reset handler applies
// the stored settings. Nothing is written to flash, and the user's settings come
// back when the C64 leaves the player.
static const uint8_t sidSessionItems[3] = { CFG_SYSTEM_MODE, CFG_SPEED_REGS, CFG_SPEED_PREF };
static sid_override_t sidSession[3];
static bool sidSessionActive;

void SidPlayerSessionBegin(int clockFlags)
{
    if (!u64_configurator) {
        return;
    }
    ConfigStore *cfg = u64_configurator->cfg;
    bool flashStale = cfg->is_flash_stale();
    int user[3];
    for (int i = 0; i < 3; i++) {
        user[i] = sid_override_user(sidSession[i], sidSessionActive, cfg->get_value(sidSessionItems[i]));
    }
    sidSessionActive = true;

    int mode = user[0];
    bool palTiming = !(color_timings[mode]->mode_bits & (VIDEO_FMT_CYCLES_64 | VIDEO_FMT_CYCLES_65));
    int clock = (clockFlags >> 2) & 3; // SID header: 1 = PAL, 2 = NTSC, 3 = both
    if ((clock == 1) && !palTiming) {
        mode = 0; // PAL
    } else if ((clock == 2) && palTiming) {
        mode = 1; // NTSC
    }
    sidSession[0].applied = mode;
    sidSession[1].applied = 2; // U64 Turbo Registers
    // with the turbo off before, the tune still plays at 1 MHz
    sidSession[2].applied = (user[1] == 0) ? 0 : user[2];

    printf("SID session: system mode %d -> %d\n", user[0], mode);
    for (int i = 0; i < 3; i++) {
        cfg->set_value(sidSessionItems[i], sidSession[i].applied);
    }
    cfg->effectuate();
    cfg->set_need_flash_write(flashStale);
}

void SidPlayerSessionEnd(void)
{
    if (!sidSessionActive || !u64_configurator) {
        return;
    }
    sidSessionActive = false;
    ConfigStore *cfg = u64_configurator->cfg;
    bool flashStale = cfg->is_flash_stale();
    printf("SID session ends\n");
    // the turbo preference before the register switch, as the register switch reads it
    static const int order[3] = { 0, 2, 1 };
    for (int n = 0; n < 3; n++) {
        int i = order[n];
        cfg->set_value(sidSessionItems[i], sid_override_end(sidSession[i], cfg->get_value(sidSessionItems[i])));
    }
    cfg->effectuate();
    cfg->set_need_flash_write(flashStale);
}

#endif // U64 == 2
