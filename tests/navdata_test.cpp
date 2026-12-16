#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "navdata.h"

namespace fs = std::filesystem;

int main() {
    const fs::path dir = fs::temp_directory_path() /
        ("xptablet-navdata-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(dir);
    const std::string root = dir.string() + fs::path::preferred_separator;
    const fs::path path = dir / "earth_nav.dat";
    int failures = 0;
    auto check = [&](const char* name, const std::string& expected) {
        const std::string actual = xpt::navdata::airacCycle(path.string());
        if (actual != expected) {
            std::cerr << "FAIL: " << name << " (expected '" << expected << "', got '" << actual << "')\n";
            ++failures;
        }
    };
    {
        std::ofstream out(path, std::ios::binary);
        out << "I\r\n1100 Version - data cycle 2602, build 20261215, metadata NavXP1100.1\r\n";
    }
    check("reads an AIRAC cycle from the X-Plane header", "2602");
    {
        std::ofstream out(path, std::ios::binary);
        out << "I\n1100 Version - data cycle 2A02, build 20261215\n";
    }
    check("rejects a malformed cycle", "");
    {
        std::ofstream out(path, std::ios::binary);
        out << "I\n1100 Version - data cycle 2602x, build 20261215\n";
    }
    check("rejects a cycle with a trailing character", "");
    {
        const fs::path defaultNav = dir / "Resources" / "default data" / "earth_nav.dat";
        fs::create_directories(defaultNav.parent_path());
        std::ofstream out(defaultNav, std::ios::binary);
        out << "I\r\n1100 Version - data cycle 2602, build 20261215\r\n";
    }
    {
        const auto source = xpt::navdata::activeSource(root);
        if (source.kind != xpt::navdata::SourceKind::XPlaneDefault ||
            !fs::equivalent(source.navPath, dir / "Resources" / "default data" / "earth_nav.dat") ||
            xpt::navdata::airacCycle(source.navPath) != "2602") {
            std::cerr << "FAIL: selects and reads the default X-Plane navigation data\n";
            ++failures;
        }
    }
    {
        const fs::path customNav = dir / "Custom Data" / "earth_nav.dat";
        fs::create_directories(customNav.parent_path());
        std::ofstream out(customNav, std::ios::binary);
        out << "I\r\n1100 Version - data cycle 2602, build 20261215\r\n";
    }
    {
        const auto source = xpt::navdata::activeSource(root);
        if (source.kind != xpt::navdata::SourceKind::CustomData ||
            !fs::equivalent(source.navPath, dir / "Custom Data" / "earth_nav.dat") ||
            xpt::navdata::airacCycle(source.navPath) != "2602") {
            std::cerr << "FAIL: prefers and reads Custom Data when present\n";
            ++failures;
        }
    }
    fs::remove(dir / "Custom Data" / "earth_nav.dat");
    {
        const auto source = xpt::navdata::activeSource(root);
        if (source.kind != xpt::navdata::SourceKind::XPlaneDefault) {
            std::cerr << "FAIL: falls back to default X-Plane data when Custom Data is absent\n";
            ++failures;
        }
    }
    fs::remove_all(dir);
    return failures ? 1 : 0;
}
