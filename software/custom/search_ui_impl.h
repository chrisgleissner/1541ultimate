// Included by software/userinterface/assembly_search.cc only.
#include "assembly_server.h"

// Set when the server changes under an open search window, whose root must stay
// alive until the last window is gone. Several user interfaces share that root.
static bool search_root_stale = false;
static int search_windows = 0;

CustomAssemblySearch :: CustomAssemblySearch(UserInterface *ui, Browsable *root) : AssemblySearch(ui, root)
{
    search_windows++;
}

CustomAssemblySearch :: ~CustomAssemblySearch()
{
    search_windows--;
}

// The root and the form fields point into the presets, so both go together, and
// only when no window shows them.
static void renew_search_root(void)
{
    search_root_stale = search_windows > 0;
    if (!search_root_stale) {
        assembly_gui.resetRoot();
        assembly.clear_presets();
    }
}

static void apply_search_server(UserInterface *ui)
{
    int server = ui->cfg->get_value(CFG_USERIF_SEARCH_SERVER);
    const char *host = server == 1 ? "commoserve.files.commodore.net" :
                       server == 2 ? ui->cfg->get_string(CFG_USERIF_SEARCH_HOST) : "hackerswithstyle.se";
#if U64 == 2
    const char *client = server == 1 ? "Commodore" : "Spiffy";
#else
    const char *client = server == 1 ? "Commodore" : "Ultimate";
#endif
    if (!custom_search_server_is(host, client)) {
        custom_set_search_server(host, client);
        renew_search_root();
    }
}

void custom_prepare_search(UserInterface *ui)
{
    if (search_root_stale) {
        renew_search_root();
    }
    if (ui) {
        apply_search_server(ui);
    }
}

void custom_toggle_search_server(UserInterface *ui)
{
    int server = ui->cfg->get_value(CFG_USERIF_SEARCH_SERVER);
    if (server == 0) {
        server = 1;
    } else if (server == 1) {
        const char *custom_host = ui->cfg->get_string(CFG_USERIF_SEARCH_HOST);
        server = custom_host && *custom_host && strcmp(custom_host, "hackerswithstyle.se") ? 2 : 0;
    } else {
        server = 0;
    }
    ui->cfg->set_value(CFG_USERIF_SEARCH_SERVER, server);
    ui->cfg->write();
    apply_search_server(ui);
}

void custom_toggle_search_server_from_browser(UserInterface *ui, Screen *screen)
{
    custom_toggle_search_server(ui);
    int server = ui->cfg->get_value(CFG_USERIF_SEARCH_SERVER);
    const char *message = server == 1 ? "Server: CommoServe" :
                          server == 2 ? "Server: Custom" : "Server: Assembly64";
    screen->set_status(message, ui->color_status);
}

void CustomAssemblySearch :: set_server_footer(void)
{
    int server = user_interface->cfg->get_value(CFG_USERIF_SEARCH_SERVER);
    const char *name = server == 1 ? "CommoServe" :
                       server == 2 ? user_interface->cfg->get_string(CFG_USERIF_SEARCH_HOST) : "Assembly64";
    char status[80];
    sprintf(status, "Server: %s", name);
    screen->set_status(status, user_interface->color_status);
}

void CustomAssemblySearch :: init(Screen *screen, Keyboard *k)
{
    AssemblySearch :: init(screen, k);
    set_server_footer();
}

int CustomAssemblySearch :: handle_key(int c)
{
    if (c == KEY_CTRL_W) {
        custom_toggle_search_server(user_interface);
        while (state->level > 0) {
            state->level_up();
        }
        state->refresh = true;
        state->do_refresh();
        set_server_footer();
        return 0;
    }
    int ret = AssemblySearch :: handle_key(c);
    if (ret >= MENU_NOP) {
        set_server_footer();
    }
    return ret;
}
