#!/bin/sh
# A merge can drop a hook, or upstream can add code that bypasses one, without a
# conflict and without a compile error. Each line below states how often a hook
# must appear in an upstream file.
cd "$(dirname "$0")/../.." || exit 1
failed=0

expect() { # file count fixed-string
    found=$(grep -cF -- "$3" "$1")
    if [ "$found" -ne "$2" ]; then
        echo "hooks_test: $1: expected $2 line(s) with '$3', found $found" >&2
        failed=1
    fi
}

expect network/assembly.cc 1 '#include "../custom/assembly_server_impl.h"'
expect network/assembly.cc 4 'custom_search_send('
expect network/assembly.cc 0 '        send('
expect network/assembly.cc 4 '"Host: " HOSTNAME "\r\n"'
expect network/assembly.cc 4 '"Client-Id: Ultimate\r\n"'
expect network/assembly.cc 1 'gethostbyname_r(custom_search_host()'
expect network/assembly.cc 1 '#if 0 // custom: the archive servers do not depend on the blackboard'
expect network/assembly.h 1 '#include "../custom/assembly_members.h"'
expect userinterface/assembly_search.h 1 '#include "../custom/search_ui.h"'
expect userinterface/assembly_search.h 1 '#include "../custom/assembly_gui_members.h"'
expect userinterface/assembly_search.h 1 'custom_prepare_search(cmd_ui);'
expect userinterface/assembly_search.h 1 'new CustomAssemblySearch('
# upstream's own "New Search.." action; another one would bypass the window count
expect userinterface/assembly_search.h 1 'new AssemblySearch('
expect userinterface/assembly_search.cc 1 '#include "../custom/search_ui_impl.h"'
expect userinterface/tree_browser.cc 1 'custom_toggle_search_server_from_browser('
expect userinterface/userinterface.cc 1 '#include "../custom/userif_config.h"'
expect userinterface/userinterface.cc 1 'CUSTOM_USERIF_SEARCH_ITEMS'
expect userinterface/userinterface.cc 1 'CUSTOM_HELP_SEARCH'
expect io/c64/c64_subsys.cc 1 '#include "../../custom/sid_session_c64.h"'
expect io/c64/c64_subsys.cc 1 'custom_on_c64_command(cmd);'
expect filetypes/filetype_sid.cc 1 '#include "../custom/sid_session_filetype.h"'
expect filetypes/filetype_sid.cc 1 'custom_load_sid_cart('
expect filetypes/filetype_sid.cc 1 'SidPlayerSessionBegin(mus_file ? 0 : flags);'
expect filetypes/filetype_sid.cc 1 'SidPlayerSessionEnd();'
expect u64/led_strip.cc 1 '#include "../custom/lights_init.h"'
expect u64/led_strip.cc 1 'if (custom_lights_init()) {'
expect u64/led_strip.cc 1 '#include "../custom/lights.h"'
expect u64/u64_config.cc 1 '#include "../custom/sid_session_u64.h"'

[ "$failed" -eq 0 ] && echo "hooks_test: OK"
exit "$failed"
