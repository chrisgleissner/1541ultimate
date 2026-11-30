// Server selection for the online search, and the search window that shows it.
// Included by assembly_search.h after class AssemblySearch.
#ifndef CUSTOM_SEARCH_UI_H_
#define CUSTOM_SEARCH_UI_H_

#include "ids.h"

// Applies the configured server before a search window opens.
void custom_prepare_search(UserInterface *ui);

// Selects the next server. With search_open, the open window keeps its root until
// the next search.
void custom_toggle_search_server(UserInterface *ui, bool search_open);

// The C=+W action of the file browser.
void custom_toggle_search_server_from_browser(UserInterface *ui, Screen *screen);

// AssemblySearch with the C=+W key and the server name in the status line.
class CustomAssemblySearch: public AssemblySearch
{
    void set_server_footer(void);
public:
    CustomAssemblySearch(UserInterface *ui, Browsable *root) : AssemblySearch(ui, root) { }
    void init(Screen *screen, Keyboard *k);
    int handle_key(int c);
};

#endif /* CUSTOM_SEARCH_UI_H_ */
