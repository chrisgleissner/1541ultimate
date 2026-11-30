// Points an Assembly request, as upstream builds it, at the selected server.
#ifndef CUSTOM_SEARCH_HEADERS_H_
#define CUSTOM_SEARCH_HEADERS_H_

#include <stdio.h>
#include <string.h>

// Room the rewritten request needs beyond the original one.
#define CUSTOM_SEARCH_HEADER_GROWTH 96

// Copies 'in' to 'out' up to and including the header line 'line', writing
// 'name' and 'value' in its place. Returns the rest of 'in'.
static inline const char *custom_replace_header(char *&out, const char *in, const char *line,
                                                const char *name, const char *value)
{
    const char *at = strstr(in, line);
    if (!at) {
        return in;
    }
    memcpy(out, in, at - in);
    out += at - in;
    out += sprintf(out, "%s%s\r\n", name, value);
    return at + strlen(line);
}

// 'out' holds at least strlen(in) + CUSTOM_SEARCH_HEADER_GROWTH bytes; host and
// client are at most 63 and 15 characters. The request carries Host before
// Client-Id.
static inline void custom_rewrite_search_headers(char *out, const char *in, const char *default_host,
                                                 const char *host, const char *client)
{
    char line[96];
    sprintf(line, "Host: %s\r\n", default_host);
    in = custom_replace_header(out, in, line, "Host: ", host);
    in = custom_replace_header(out, in, "Client-Id: Ultimate\r\n", "Client-Id: ", client);
    strcpy(out, in);
}

#endif /* CUSTOM_SEARCH_HEADERS_H_ */
