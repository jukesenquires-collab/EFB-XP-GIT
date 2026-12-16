#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "aptdat.h"

namespace fs = std::filesystem;

int main() {
    const fs::path root = fs::temp_directory_path() /
        ("xptablet-aptdat-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const fs::path apt = root / "Global Scenery" / "Global Airports" / "Earth nav data" / "apt.dat";
    fs::create_directories(apt.parent_path());
    {
        std::ofstream out(apt);
        auto airport = [&](const char* code, const char* name, double lat, double lon) {
            out << "1 0 0 0 " << code << " " << name << "\n"
                << "1302 datum_lat " << lat << "\n"
                << "1302 datum_lon " << lon << "\n"
                << "99\n";
        };
        airport("KAAA", "Airport A", 8, 0);
        airport("KBBB", "Airport B", 20, 0);
        airport("KCCC", "Airport C", 0, 20);
        airport("KDDD", "Airport D", 0, 179.5);
    }

    struct StopIndex { ~StopIndex() { xpt::aptdat::stop(); } } stopIndex;
    const std::string rootWithSeparator = root.string() + fs::path::preferred_separator;
    xpt::aptdat::start(rootWithSeparator);

    bool ready = false;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (std::chrono::steady_clock::now() < deadline) {
        std::vector<std::shared_ptr<const xpt::AptGeo>> layouts;
        std::vector<xpt::AptPoint> points;
        bool indexing = true;
        int count = 0;
        xpt::aptdat::get(layouts, points, indexing, count);
        if (!indexing && count == 4) { ready = true; break; }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    int failures = 0;
    if (!ready) {
        std::cerr << "FAIL: airport index did not finish loading the fixture\n";
        ++failures;
    } else {
        const auto nearest = xpt::aptdat::nearest(0, 0, 2);
        if (nearest.size() != 2 || nearest[0].icao != "KAAA" || nearest[1].icao == "KDDD") {
            std::cerr << "FAIL: nearest airports include airports outside the old six-degree search window\n";
            ++failures;
        }
        const auto acrossDateLine = xpt::aptdat::nearest(0, -179.5, 1);
        if (acrossDateLine.size() != 1 || acrossDateLine[0].icao != "KDDD") {
            std::cerr << "FAIL: nearest airport search wraps across the international date line\n";
            ++failures;
        }
        if (!xpt::aptdat::nearest(0, 0, 0).empty()) {
            std::cerr << "FAIL: a zero result limit returns no airports\n";
            ++failures;
        }
    }

    xpt::aptdat::stop();
    fs::remove_all(root);
    return failures ? 1 : 0;
}
