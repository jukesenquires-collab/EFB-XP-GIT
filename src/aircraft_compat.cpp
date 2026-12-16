#include "aircraft_compat.h"

#include <cmath>
#include <limits>

#include "json_mini.h"

namespace xpt {
namespace aircraft_compat {
namespace {

bool coordinate(const wx::Json* panel, const char* key, bool required, int& out) {
    const wx::Json* value = panel ? panel->get(key) : nullptr;
    if (!value) {
        out = 0;
        return !required;
    }
    if (value->type != wx::Json::Num || !std::isfinite(value->num)) return false;
    const double rounded = std::round(value->num);
    if (rounded < std::numeric_limits<int>::min() || rounded > std::numeric_limits<int>::max()) return false;
    if (required && (value->num <= 0 || rounded <= 0)) return false;
    out = static_cast<int>(rounded);
    return true;
}

bool flag(const wx::Json* panel, const char* key) {
    const wx::Json* value = panel ? panel->get(key) : nullptr;
    if (!value) return false;
    if (value->type == wx::Json::Bool) return value->b;
    return value->type == wx::Json::Num && std::isfinite(value->num) && value->num != 0;
}

} // namespace

PanelConfig inspectPanelConfig(const std::string& text) {
    PanelConfig result;
    wx::Json root;
    if (!wx::parseJson(text, root)) return result;

    const wx::Json* panel = root.get("panel");
    if (!panel || panel->type != wx::Json::Obj) {
        result.status = PanelConfigStatus::MissingPanel;
        return result;
    }

    if (!coordinate(panel, "left", false, result.left) ||
        !coordinate(panel, "bottom", false, result.bottom) ||
        !coordinate(panel, "width", true, result.width) ||
        !coordinate(panel, "height", true, result.height)) {
        result.status = PanelConfigStatus::InvalidGeometry;
        return result;
    }

    result.enabled = flag(panel, "enabled");
    result.captureClicks = !flag(panel, "disable_capture_window");
    result.status = PanelConfigStatus::Ready;
    return result;
}

const char* statusDescription(PanelConfigStatus status) {
    switch (status) {
        case PanelConfigStatus::Ready: return "panel geometry recognized";
        case PanelConfigStatus::InvalidJson: return "invalid JSON";
        case PanelConfigStatus::MissingPanel: return "no panel section";
        case PanelConfigStatus::InvalidGeometry: return "invalid or incomplete panel geometry";
    }
    return "unknown panel configuration";
}

} // namespace aircraft_compat
} // namespace xpt
