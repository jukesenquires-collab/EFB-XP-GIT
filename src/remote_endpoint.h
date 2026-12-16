#pragma once

#include <string>

namespace xpt {
namespace remote {

inline bool tabletUrl(std::string endpoint, std::string& url) {
    if (endpoint.size() > 128) return false;
    const std::string whitespace = " \t\r\n";
    const std::size_t first = endpoint.find_first_not_of(whitespace);
    if (first == std::string::npos) return false;
    endpoint = endpoint.substr(first, endpoint.find_last_not_of(whitespace) - first + 1);
    if (endpoint.compare(0, 8, "https://") == 0) endpoint.erase(0, 8);
    else if (endpoint.find("://") != std::string::npos) return false;
    if (!endpoint.empty() && endpoint.back() == '/') endpoint.pop_back();
    if (endpoint.empty() || endpoint.find_first_of("/?#@") != std::string::npos) return false;

    const std::size_t colon = endpoint.find(':');
    if (colon != std::string::npos && endpoint.find(':', colon + 1) != std::string::npos) return false;
    const std::string host = endpoint.substr(0, colon);
    unsigned octets[4] = {};
    std::size_t at = 0;
    for (unsigned i = 0; i < 4; ++i) {
        const std::size_t dot = host.find('.', at);
        const std::size_t end = i == 3 ? host.size() : dot;
        if (end == std::string::npos || end == at) return false;
        unsigned value = 0;
        for (std::size_t j = at; j < end; ++j) {
            const char c = host[j];
            if (c < '0' || c > '9') return false;
            value = value * 10 + static_cast<unsigned>(c - '0');
            if (value > 255) return false;
        }
        octets[i] = value;
        at = end + 1;
    }
    if (at != host.size() + 1) return false;
    const bool privateAddress = octets[0] == 10 ||
        (octets[0] == 172 && octets[1] >= 16 && octets[1] <= 31) ||
        (octets[0] == 192 && octets[1] == 168) ||
        (octets[0] == 169 && octets[1] == 254);
    if (!privateAddress) return false;

    unsigned port = 8443;
    if (colon != std::string::npos) {
        const std::string text = endpoint.substr(colon + 1);
        if (text.empty()) return false;
        port = 0;
        for (char c : text) {
            if (c < '0' || c > '9') return false;
            port = port * 10 + static_cast<unsigned>(c - '0');
            if (port > 65535) return false;
        }
        if (port == 0) return false;
    }

    url = "https://" + std::to_string(octets[0]) + "." + std::to_string(octets[1]) + "." +
        std::to_string(octets[2]) + "." + std::to_string(octets[3]) + ":" + std::to_string(port) + "/?view=tablet";
    return true;
}

} // namespace remote
} // namespace xpt
