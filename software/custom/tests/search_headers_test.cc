// Host test of the request rewrite: make -C software/custom/tests
#include <assert.h>
#include <string>
#include "../search_headers.h"

static std::string rewrite(const std::string &in, const char *host, const char *client)
{
    std::string out(in.size() + CUSTOM_SEARCH_HEADER_GROWTH, '\0');
    custom_rewrite_search_headers(&out[0], in.c_str(), "hackerswithstyle.se", host, client);
    return out.c_str();
}

int main()
{
    const std::string request =
        "GET /leet/search/aql/presets HTTP/1.1\r\n"
        "Accept-encoding: identity\r\n"
        "Host: hackerswithstyle.se\r\n"
        "User-Agent: Assembly Query\r\n"
        "Client-Id: Ultimate\r\n"
        "Connection: close\r\n"
        "\r\n";

    assert(rewrite(request, "hackerswithstyle.se", "Ultimate") == request);

    std::string expected = request;
    expected.replace(expected.find("hackerswithstyle.se"), 19, "commoserve.files.commodore.net");
    expected.replace(expected.find("Ultimate"), 8, "Commodore");
    assert(rewrite(request, "commoserve.files.commodore.net", "Commodore") == expected);

    // The longest host and client the server settings hold.
    const std::string host(63, 'h'), client(15, 'c');
    std::string longest = request;
    longest.replace(longest.find("hackerswithstyle.se"), 19, host);
    longest.replace(longest.find("Ultimate"), 8, client);
    assert(rewrite(request, host.c_str(), client.c_str()) == longest);

    puts("search_headers_test: OK");
    return 0;
}
