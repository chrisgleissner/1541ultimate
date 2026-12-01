// Identifiers used by the fork's customizations. The configuration item IDs are
// kept far above the ones upstream allocates, so a new upstream setting does not
// reuse one of them.
#ifndef CUSTOM_IDS_H_
#define CUSTOM_IDS_H_

#define CFG_USERIF_SEARCH_SERVER 0xE0
#define CFG_USERIF_SEARCH_HOST   0xE1

// In the two LED stores; their other items use the identifiers of led_strip.h.
#define CFG_LIGHT_AUTO_SID       0xE0

#ifndef KEY_CTRL_W
#define KEY_CTRL_W 0x17
#endif

#endif /* CUSTOM_IDS_H_ */
