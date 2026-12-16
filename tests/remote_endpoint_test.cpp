#include "remote_endpoint.h"

#include <cstdio>
#include <string>

int main() {
    int failures = 0;
    const auto accepts = [&](const std::string& input, const std::string& expected) {
        std::string actual;
        if (!xpt::remote::tabletUrl(input, actual) || actual != expected) {
            std::printf("FAIL: address rejected or changed unexpectedly: %s\n", input.c_str());
            ++failures;
        }
    };
    const auto rejects = [&](const std::string& input) {
        std::string actual;
        if (xpt::remote::tabletUrl(input, actual)) {
            std::printf("FAIL: unsafe address accepted: %s\n", input.c_str());
            ++failures;
        }
    };

    accepts("192.168.1.20", "https://192.168.1.20:8443/?view=tablet");
    accepts(" https://10.2.3.4:9443/ ", "https://10.2.3.4:9443/?view=tablet");
    accepts("172.16.0.1:1", "https://172.16.0.1:1/?view=tablet");
    accepts("172.31.255.255:65535", "https://172.31.255.255:65535/?view=tablet");
    accepts("169.254.3.8", "https://169.254.3.8:8443/?view=tablet");
    accepts("192.168.001.001", "https://192.168.1.1:8443/?view=tablet");
    rejects("");
    rejects("localhost:8443");
    rejects("127.0.0.1:8443");
    rejects("172.32.0.1");
    rejects("192.0.2.1");
    rejects("https://192.168.1.20:8443/path");
    rejects("https://user@192.168.1.20:8443");
    rejects("http://192.168.1.20:8443");
    rejects("192.168.1.20:0");
    rejects("192.168.1.20:65536");
    rejects("192.168.1.20:");
    rejects("192.168.1");
    rejects("192.168.1.256");
    rejects("[fe80::1]");
    rejects(std::string(129, '1'));
    return failures ? 1 : 0;
}
