// Included by software/u64/u64_config.cc only.

// While the SID player runs, the machine uses the video standard the tune was
// made for, and the player may set the CPU speed through $D031 for fast forward
// and rewind. Only the hardware gets these values: the store holds the user's
// settings throughout, so saving it never writes the session to flash.
static bool sidSessionActive;

// Applies the three settings to the hardware and puts the store back as it was.
static void sid_session_apply(ConfigStore *cfg, int systemMode, int speedRegs, int speedPref)
{
    static const uint8_t ids[3] = { CFG_SYSTEM_MODE, CFG_SPEED_REGS, CFG_SPEED_PREF };
    const int values[3] = { systemMode, speedRegs, speedPref };
    bool flashStale = cfg->is_flash_stale();
    int stored[3];
    for (int i = 0; i < 3; i++) {
        stored[i] = cfg->get_value(ids[i]);
        cfg->set_value(ids[i], values[i]);
    }
    cfg->effectuate();
    for (int i = 0; i < 3; i++) {
        cfg->find_item(ids[i])->setValueQuietly(stored[i]);
    }
    cfg->set_need_flash_write(flashStale);
}

void SidPlayerSessionBegin(int clockFlags)
{
    if (!u64_configurator) {
        return;
    }
    ConfigStore *cfg = u64_configurator->cfg;
    sidSessionActive = true;
    int mode = cfg->get_value(CFG_SYSTEM_MODE);
    bool palTiming = !(color_timings[mode]->mode_bits & (VIDEO_FMT_CYCLES_64 | VIDEO_FMT_CYCLES_65));
    int clock = (clockFlags >> 2) & 3; // SID header: 1 = PAL, 2 = NTSC, 3 = both
    if ((clock == 1) && !palTiming) {
        mode = 0; // PAL
    } else if ((clock == 2) && palTiming) {
        mode = 1; // NTSC
    }
    int speedPref = cfg->get_value(CFG_SPEED_PREF);
    if (cfg->get_value(CFG_SPEED_REGS) == 0) {
        speedPref = 0; // with the turbo off, the tune still plays at 1 MHz
    }
    printf("SID session: system mode %d\n", mode);
    sid_session_apply(cfg, mode, 2 /* U64 Turbo Registers */, speedPref);
}

void SidPlayerSessionEnd(void)
{
    if (!sidSessionActive || !u64_configurator) {
        return;
    }
    sidSessionActive = false;
    ConfigStore *cfg = u64_configurator->cfg;
    printf("SID session ends\n");
    sid_session_apply(cfg, cfg->get_value(CFG_SYSTEM_MODE), cfg->get_value(CFG_SPEED_REGS),
                      cfg->get_value(CFG_SPEED_PREF));
}
