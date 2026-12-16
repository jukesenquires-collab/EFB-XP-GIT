#include "efb_storage.h"

namespace xpt {
namespace storage {
namespace {

std::string cleanBase(std::string path) {
    while (path.size() > 1 && (path.back() == '/' || path.back() == '\\')) path.pop_back();
    return path;
}

std::string child(const std::string& base, const char* name, char separator) {
    if (base.empty()) return {};
    if (base.size() == 1 && (base[0] == '/' || base[0] == '\\')) return base + name;
    return base + separator + name;
}

} // namespace

Paths resolve(const std::string& xPlaneSystemPath, char separator) {
    Paths paths;
    if (xPlaneSystemPath.empty()) return paths;
    if (separator != '/' && separator != '\\') return paths;

    const std::string xPlaneRoot = cleanBase(xPlaneSystemPath);
    const std::string output = child(xPlaneRoot, "Output", separator);
    paths.root = child(output, "EFB-XP", separator);
    paths.settingsFile = child(paths.root, "settings.prf", separator);
    paths.notesFile = child(paths.root, "notes.txt", separator);
    paths.logbookFile = child(paths.root, "logbook.txt", separator);
    paths.documentsDir = child(paths.root, "Documents", separator);
    paths.checklistsDir = child(paths.root, "Checklists", separator);
    paths.backgroundsDir = child(paths.root, "backgrounds", separator);
    paths.browserProfileDir = child(paths.root, "browser", separator);
    paths.tileCacheDir = child(paths.root, "tiles", separator);
    paths.localConnectDir = child(paths.root, "localconnect", separator);
    paths.ourAirportsDir = child(paths.root, "ourairports", separator);
    paths.airspaceDir = child(paths.root, "vatspy", separator);
    paths.logsDir = child(paths.root, "logs", separator);
    paths.runtimeLogFile = child(paths.logsDir, "efbxp.log", separator);
    return paths;
}

} // namespace storage
} // namespace xpt
