#include "efb_identity.h"
#include "efb_storage.h"

#include <cstdio>
#include <string>

namespace {

bool check(bool ok, const char* message) {
    if (!ok) std::fprintf(stderr, "FAIL: %s\n", message);
    return ok;
}

} // namespace

int main() {
    bool ok = true;
    const xpt::storage::Paths windows = xpt::storage::resolve("C:\\X-Plane 12\\", '\\');
    ok &= check(windows.root == "C:\\X-Plane 12\\Output\\EFB-XP", "Windows storage root");
    ok &= check(windows.settingsFile == "C:\\X-Plane 12\\Output\\EFB-XP\\settings.prf", "settings are inside EFB-XP storage");
    ok &= check(windows.notesFile == "C:\\X-Plane 12\\Output\\EFB-XP\\notes.txt", "notes are inside EFB-XP storage");
    ok &= check(windows.logbookFile == "C:\\X-Plane 12\\Output\\EFB-XP\\logbook.txt", "logbook is inside EFB-XP storage");
    ok &= check(windows.browserProfileDir == "C:\\X-Plane 12\\Output\\EFB-XP\\browser", "browser profile is isolated");
    ok &= check(windows.localConnectDir == "C:\\X-Plane 12\\Output\\EFB-XP\\localconnect", "pairing data is isolated");
    ok &= check(windows.logsDir == "C:\\X-Plane 12\\Output\\EFB-XP\\logs", "logs are isolated");
    ok &= check(windows.runtimeLogFile == "C:\\X-Plane 12\\Output\\EFB-XP\\logs\\efbxp.log", "runtime log is private");
    const std::string ownedPaths[] = {
        windows.settingsFile, windows.notesFile, windows.logbookFile, windows.documentsDir, windows.checklistsDir,
        windows.backgroundsDir, windows.browserProfileDir, windows.tileCacheDir, windows.localConnectDir,
        windows.ourAirportsDir, windows.airspaceDir, windows.logsDir, windows.runtimeLogFile
    };
    for (const std::string& path : ownedPaths) {
        ok &= check(path.compare(0, windows.root.size() + 1, windows.root + "\\") == 0, "all owned state is below the EFB-XP root");
        ok &= check(path.find("\\Output\\preferences\\") == std::string::npos, "EFB-XP does not use X-Plane's shared preferences directory");
    }

    const xpt::storage::Paths posix = xpt::storage::resolve("/opt/xplane", '/');
    ok &= check(posix.tileCacheDir == "/opt/xplane/Output/EFB-XP/tiles", "POSIX cache path");
    ok &= check(posix.documentsDir == "/opt/xplane/Output/EFB-XP/Documents", "user documents path");
    ok &= check(posix.checklistsDir == "/opt/xplane/Output/EFB-XP/Checklists", "user checklist path");
    ok &= check(posix.backgroundsDir == "/opt/xplane/Output/EFB-XP/backgrounds", "user backgrounds path");
    ok &= check(posix.ourAirportsDir == "/opt/xplane/Output/EFB-XP/ourairports", "airport cache path");
    ok &= check(posix.airspaceDir == "/opt/xplane/Output/EFB-XP/vatspy", "airspace cache path");
    ok &= check(xpt::storage::resolve("", '/').root.empty(), "missing X-Plane path disables storage resolution");
    ok &= check(xpt::storage::resolve("/opt/xplane", ':').root.empty(), "invalid separator disables storage resolution");
    ok &= check(xpt::storage::resolve("/opt/xplane", '\0').root.empty(), "missing separator disables storage resolution");

    const auto withoutAviTab = xpt::identity::compatibilityPrefixes(false);
    ok &= check(withoutAviTab.datarefs.size() == 1 && withoutAviTab.datarefs[0] == "xptablet", "legacy datarefs are explicit aliases");
    ok &= check(withoutAviTab.commands.size() == 1 && withoutAviTab.commands[0] == "XPTablet", "legacy commands are explicit aliases");
    const auto withAviTab = xpt::identity::compatibilityPrefixes(true);
    ok &= check(withAviTab.datarefs.size() == 2 && withAviTab.datarefs[1] == "avitab", "AviTab datarefs are adapter-only aliases");
    ok &= check(withAviTab.commands.size() == 2 && withAviTab.commands[1] == "AviTab", "AviTab commands are adapter-only aliases");
    ok &= check(std::string(xpt::identity::kPluginSignature) == "org.efbxp.plugin", "plugin has an EFB-XP identity");
    ok &= check(std::string(xpt::identity::kCommandPrefix) == "efbxp" && std::string(xpt::identity::kDatarefPrefix) == "efbxp",
                "owned APIs use the EFB-XP namespace");
    return ok ? 0 : 1;
}
