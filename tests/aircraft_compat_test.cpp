#include <iostream>
#include <string>

#include "aircraft_compat.h"

int main() {
    int failures = 0;
    auto check = [&](bool condition, const char* name) {
        if (!condition) {
            std::cerr << "FAIL: " << name << '\n';
            ++failures;
        }
    };

    const auto valid = xpt::aircraft_compat::inspectPanelConfig(
        R"({"panel":{"left":12,"bottom":34,"width":800,"height":480,"enabled":true,"disable_capture_window":true}})");
    check(valid.usable(), "accepts a complete panel geometry");
    check(valid.left == 12 && valid.bottom == 34 && valid.width == 800 && valid.height == 480,
          "returns the configured panel bounds");
    check(valid.enabled && !valid.captureClicks, "reads panel flags");

    const auto defaults = xpt::aircraft_compat::inspectPanelConfig(R"({"panel":{"width":640,"height":384}})");
    check(defaults.usable() && defaults.left == 0 && defaults.bottom == 0,
          "allows omitted origin coordinates with valid dimensions");
    check(!defaults.enabled && defaults.captureClicks, "uses safe defaults for optional flags");

    check(xpt::aircraft_compat::inspectPanelConfig(R"({"about":"aircraft has a tablet"})").status ==
              xpt::aircraft_compat::PanelConfigStatus::MissingPanel,
          "does not infer a panel from unrelated config content");
    check(xpt::aircraft_compat::inspectPanelConfig(R"({"panel":{"width":800}})").status ==
              xpt::aircraft_compat::PanelConfigStatus::InvalidGeometry,
          "rejects incomplete panel geometry");
    check(xpt::aircraft_compat::inspectPanelConfig(R"({"panel":{"width":0,"height":480}})").status ==
              xpt::aircraft_compat::PanelConfigStatus::InvalidGeometry,
          "rejects zero-sized panels");
    check(xpt::aircraft_compat::inspectPanelConfig(R"({"panel":{"left":1e100,"width":800,"height":480}})").status ==
              xpt::aircraft_compat::PanelConfigStatus::InvalidGeometry,
          "rejects coordinates outside safe integer bounds");
    check(xpt::aircraft_compat::inspectPanelConfig(R"({"panel":{"width":800,"height":480}} trailing)").status ==
              xpt::aircraft_compat::PanelConfigStatus::InvalidJson,
          "rejects valid JSON followed by trailing data");

    return failures ? 1 : 0;
}
