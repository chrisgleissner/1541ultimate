// Included by software/filetypes/filetype_sid.cc only.

// Overridden on U64, which can switch the video standard and offers turbo registers.
void SidPlayerSessionBegin(int clockFlags) __attribute__((weak));

void SidPlayerSessionBegin(int clockFlags) { }

// Defined by c64_subsys.cc and u64_config.cc; ends the session if the player does
// not start.
void SidPlayerSessionEnd(void);

// ROML is the player; ROMH is BASIC with the player's code for $AC00 on top.
static void custom_load_sid_cart(uint8_t *rom, const uint8_t *player, int size, const uint8_t *basic)
{
    memcpy(rom + 0x2000, basic, 8192);
    memcpy(rom, player, (size < 0x2000) ? size : 0x2000);
    if (size > 0x2C00) {
        memcpy(rom + 0x2C00, player + 0x2C00, size - 0x2C00);
    }
}
