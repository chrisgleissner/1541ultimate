// Included by software/io/c64/c64_subsys.cc only.

// Overridden on U64, which restores the settings the SID player session changed.
void SidPlayerSessionEnd(void) __attribute__((weak));

void SidPlayerSessionEnd(void) { }

// Ends the session before a command that takes the C64 away from whatever it
// runs, the SID player included. The SID and MUS carts are the only carts that
// require the UCI at $DFFC.
static void custom_on_c64_command(SubsysCommand *cmd)
{
    switch (cmd->functionID) {
        case MENU_C64_RESET:
        case MENU_C64_REBOOT:
        case MENU_C64_CLEARMEM:
        case MENU_C64_HARD_BOOT:
        case C64_DMA_LOAD:
        case C64_DMA_LOAD_MNT:
        case C64_DMA_LOAD_RAW:
        case C64_DRIVE_LOAD:
        case C64_DMA_BUFFER:
        case MENU_C64_POWERCYCLE:
            break;
        case C64_START_CART:
            if (cmd->mode && (((cart_def *)cmd->mode)->require & CART_UCI_DFFC)) {
                return;
            }
            break;
        default:
            return;
    }
    SidPlayerSessionEnd();
}
