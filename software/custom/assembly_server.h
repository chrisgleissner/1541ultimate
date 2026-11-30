// The server the Assembly client talks to.
#ifndef CUSTOM_ASSEMBLY_SERVER_H_
#define CUSTOM_ASSEMBLY_SERVER_H_

#include <stddef.h>

const char *custom_search_host(void);
bool custom_search_server_is(const char *host, const char *client);
void custom_set_search_server(const char *host, const char *client);
int  custom_search_send(int fd, const char *request, size_t length, int flags);

#endif /* CUSTOM_ASSEMBLY_SERVER_H_ */
