#pragma once

#include <string>

namespace xpt {
namespace aircraft_compat {

enum class PanelConfigStatus {
    Ready,
    InvalidJson,
    MissingPanel,
    InvalidGeometry
};

struct PanelConfig {
    PanelConfigStatus status = PanelConfigStatus::InvalidJson;
    int left = 0;
    int bottom = 0;
    int width = 0;
    int height = 0;
    bool enabled = false;
    bool captureClicks = true;

    bool usable() const { return status == PanelConfigStatus::Ready; }
};

PanelConfig inspectPanelConfig(const std::string& text);
const char* statusDescription(PanelConfigStatus status);

} // namespace aircraft_compat
} // namespace xpt
