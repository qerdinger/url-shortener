// Local entry point wiring the real HTTP fetcher (libcurl) to the handlers.
// Deliberately thin and excluded from the coverage gate (needs network).
//   ./build/app goto
//   ./build/app register '{"url":"https://example.com"}'
#include <curl/curl.h>

#include <iostream>
#include <stdexcept>
#include <string>

#include "goto_svc.hpp"
#include "register_svc.hpp"

static size_t sink(char* p, size_t sz, size_t n, void* out) {
    static_cast<std::string*>(out)->append(p, sz * n);
    return sz * n;
}

static std::string httpGet(const std::string& address) {
    CURL* c = curl_easy_init();
    if (!c) throw std::runtime_error("curl init failed");
    std::string out;
    curl_easy_setopt(c, CURLOPT_URL, address.c_str());
    curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, sink);
    curl_easy_setopt(c, CURLOPT_WRITEDATA, &out);
    curl_easy_setopt(c, CURLOPT_FAILONERROR, 1L);
    CURLcode rc = curl_easy_perform(c);
    curl_easy_cleanup(c);
    if (rc != CURLE_OK) throw std::runtime_error(curl_easy_strerror(rc));
    return out;
}

int main(int argc, char** argv) {
    std::string which = argc > 1 ? argv[1] : "";
    svc::Response r;
    if (which == "goto") {
        r = goto_svc::handler(httpGet);
    } else if (which == "register") {
        std::optional<std::string> body;
        if (argc > 2) body = argv[2];
        r = register_svc::handler(body);
    } else {
        std::cerr << "usage: app goto | app register '<json body>'\n";
        return 2;
    }
    std::cout << r.statusCode << "\n" << r.body << "\n";
    return 0;
}
