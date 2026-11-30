// Included by software/network/assembly.cc only, after its HOSTNAME definition.
#include "assembly_server.h"
#include "search_headers.h"

static char search_host[64] = HOSTNAME;
static char search_client[16] = "Ultimate";

const char *custom_search_host(void)
{
    return search_host;
}

bool custom_search_server_is(const char *host, const char *client)
{
    return strcmp(search_host, host) == 0 && strcmp(search_client, client) == 0;
}

void custom_set_search_server(const char *host, const char *client)
{
    strncpy(search_host, host, sizeof(search_host) - 1);
    search_host[sizeof(search_host) - 1] = 0;
    strncpy(search_client, client, sizeof(search_client) - 1);
    search_client[sizeof(search_client) - 1] = 0;
}

// lwIP copies the data before send() returns, so the buffer can go right after.
int custom_search_send(int fd, const char *request, size_t length, int flags)
{
    char *rewritten = new char[length + CUSTOM_SEARCH_HEADER_GROWTH];
    custom_rewrite_search_headers(rewritten, request, HOSTNAME, search_host, search_client);
    int result = send(fd, rewritten, strlen(rewritten), flags);
    delete[] rewritten;
    return result;
}
