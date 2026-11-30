// Settings and help text of the online search, for userinterface.cc.
#ifndef CUSTOM_USERIF_CONFIG_H_
#define CUSTOM_USERIF_CONFIG_H_

#include "ids.h"

static const char *search_servers[] = { "Assembly64", "CommoServe", "Custom" };

#define CUSTOM_USERIF_SEARCH_ITEMS \
    { CFG_USERIF_SEARCH_SERVER, CFG_TYPE_ENUM, "Online Search Server", "%s", search_servers, 0, 2, 0 }, \
    { CFG_USERIF_SEARCH_HOST, CFG_TYPE_STRING, "Online Search Host", "%s", NULL, 0, 63, (int)"hackerswithstyle.se" },

#define CUSTOM_HELP_SEARCH \
    "F6:         Search Online Archive\n" \
    "C= W:       Toggle archive server\n"

#endif /* CUSTOM_USERIF_CONFIG_H_ */
