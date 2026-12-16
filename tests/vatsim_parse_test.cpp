#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "vatsim_parse.h"

int main() {
    int failures = 0;
    auto check = [&](bool condition, const char* name) {
        if (!condition) {
            std::cerr << "FAIL: " << name << '\n';
            ++failures;
        }
    };

    std::unordered_map<std::string, xpt::VatsimPilot> pilots;
    std::vector<xpt::VatsimController> controllers;
    wx::Json feed;

    check(wx::parseJson(R"({"pilots":[],"controllers":[],"atis":[]})", feed), "parse a complete empty feed");
    check(xpt::vatsim::readFeed(feed, pilots, controllers), "accept a complete empty feed");
    check(pilots.empty() && controllers.empty(), "empty feed produces empty live data");

    check(wx::parseJson(R"({"pilots":[{"callsign":"TEST123","name":"Pilot"}],"controllers":[],"atis":[]})", feed),
          "parse a feed with a pilot");
    check(xpt::vatsim::readFeed(feed, pilots, controllers), "accept a feed with a pilot");
    check(pilots.size() == 1 && pilots.count("TEST123") == 1, "read the pilot from the feed");

    check(wx::parseJson(R"({"pilots":[{"callsign":"TEST123","name":"Pilot"}],"controllers":[{"callsign":"TEST_TWR","facility":4,"frequency":"118.000"}],"atis":[]})", feed),
          "parse a feed with a controller");
    check(xpt::vatsim::readFeed(feed, pilots, controllers), "accept a feed with a controller");
    check(pilots.size() == 1 && pilots.count("TEST123") == 1 &&
          controllers.size() == 1 && controllers[0].callsign == "TEST_TWR",
          "read the pilot and controller from the feed");

    check(wx::parseJson(R"({"pilots":[],"controllers":[],"atis":[{"callsign":"TEST_ATIS","frequency":"118.000","text_atis":["RUNWAY 18 IN USE"]}]})", feed),
          "parse a feed with ATIS");
    check(xpt::vatsim::readFeed(feed, pilots, controllers), "accept a feed with ATIS");
    check(controllers.size() == 1 && controllers[0].callsign == "TEST_ATIS" &&
          controllers[0].facility == 7 && controllers[0].text == "RUNWAY 18 IN USE",
          "read the ATIS information from the feed");

    check(wx::parseJson(R"({"pilots":[{"callsign":"TEST123","name":"Pilot"}],"controllers":[{"callsign":"TEST_TWR","facility":4,"frequency":"118.000"}],"atis":[]})", feed),
          "parse the snapshot to preserve");
    check(xpt::vatsim::readFeed(feed, pilots, controllers), "restore the pilot and controller snapshot");

    check(wx::parseJson(R"({"pilots":[],"controllers":[]})", feed), "parse feed missing ATIS");
    check(!xpt::vatsim::readFeed(feed, pilots, controllers), "reject feed missing ATIS");
    check(pilots.size() == 1 && pilots.count("TEST123") == 1 &&
          controllers.size() == 1 && controllers[0].callsign == "TEST_TWR",
          "rejection preserves the last good pilot and controller data");

    check(wx::parseJson(R"({"pilots":[],"controllers":{},"atis":[]})", feed), "parse feed with malformed controllers");
    check(!xpt::vatsim::readFeed(feed, pilots, controllers), "reject non-array controller list");

    check(wx::parseJson(R"({"pilots":[{}],"controllers":[],"atis":[]})", feed), "parse pilot without callsign");
    check(!xpt::vatsim::readFeed(feed, pilots, controllers), "reject pilot without callsign");

    check(!xpt::vatsim::readPilots(R"({"controllers":[]})", pilots), "reject pilot-only feed without pilots");
    return failures ? 1 : 0;
}
