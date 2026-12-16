#pragma once

#include <string>

namespace xpt {
namespace storage {

struct Paths {
    std::string root;
    std::string settingsFile;
    std::string notesFile;
    std::string logbookFile;
    std::string documentsDir;
    std::string checklistsDir;
    std::string backgroundsDir;
    std::string browserProfileDir;
    std::string tileCacheDir;
    std::string localConnectDir;
    std::string ourAirportsDir;
    std::string airspaceDir;
    std::string logsDir;
    std::string runtimeLogFile;
};

Paths resolve(const std::string& xPlaneSystemPath, char separator);

} // namespace storage
} // namespace xpt
