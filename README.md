# XPTablet

A cockpit tablet for X-Plane 12 by Alpine Aviation. Freeware.

XPTablet appears on the tablet of any aircraft that was built for AviTab, with no change to the aircraft: it reads the same
`AviTab.json` file in the aircraft folder, and provides the same `avitab/panel_*` datarefs and `AviTab/*` commands. Aircraft without
a tablet get a floating window (Plugins > XPTablet, or the command `XPTablet/toggle_tablet`), which is also a VR window.

XPTablet and AviTab cannot both own the cockpit tablet. If AviTab is installed, XPTablet leaves the cockpit tablet to it and runs
in its window only; remove AviTab from `Resources/plugins` to let XPTablet take its place.

## Status

Version 1.1.9. In it: the tablet in AviTab's place on aircraft built for AviTab (and in a floating window
on the others), the home screen and App Store, the moving map with VATSIM traffic and airspaces, airports, charts and documents,
SimBrief flight plans and the Dispatch briefing, weather (WXPlane's own page when it is installed), checklists, notes, a logbook,
ground services and pushback, the browser and web apps, media controls, and Local Connect.

With AviTab not installed, XPTablet answers to AviTab's plugin signature as well, so aircraft that look for AviTab by it (the
Aerobask DA42) switch between their own tablet pages and this one.

## Install

Download `XPTablet` from the [releases page](https://github.com/domvid2005/XPTablet/releases), or install and update it with the
SkunkCrafts Updater. Copy the `XPTablet` folder into `X-Plane 12/Resources/plugins/`.

The user manual (how to use each app, with pictures) is `assets/docs/XPTablet_User_Manual.pdf`; it ships in the plugin's `docs`
folder and opens in the tablet's Documents app. The forum description is `docs/forum-description.md`.

## Local Connect

Open Settings > Local Connect, switch it on, and visit the shown address in a phone, tablet, or computer browser on the same
private network. The Windows ZIP also includes `EFB-XP-Setup.exe` and the `EFB-XP Remote` launcher; the launcher opens the full
tablet in your default browser. The browser may warn that the TLS certificate was created on the simulator computer; continue
only if you recognize and trust that computer. Enter the pairing code shown in X-Plane once; the device then reconnects with its
stored token.

The responsive remote page shows live aircraft position and Dispatch information; choose **Full tablet** to operate the actual
EFB-XP tablet remotely. The full view uses the existing paired picture-and-input stream, so tablet apps, forms, and games remain
the same as in the cockpit. Read `docs/WINDOWS_INSTALL.md` for Windows setup and certificate guidance.

The server remains off until enabled, binds only to the computer's private-network address, and requires TLS, a same-origin
WebSocket, and one-time device pairing. Five wrong pairing codes lock out that address for a minute; only token hashes are
stored, and Forget removes a device. Up to four paired devices can connect. A paired device can read flight and Dispatch data
and request the supported Dispatch actions, so pair only devices you trust.

Source: `src/localserver.cpp` (TLS server, pairing, and both remote protocols), `src/localpage.h` (responsive and full-tablet
views), and `src/plugin.cpp` (live tablet state and input). Tests: `ctest` (server over real TLS and launcher address validation)
and `tests/e2e_localconnect.mjs` (browser pairing, live state, Dispatch, tablet images, and remote input against
`tests/local_host.cpp`, a stand-in for the simulator plugin).

## Build

    cmake -S . -B build -DXPLANE_SDK=/path/to/XPSDK
    cmake --build build --config Release
    ctest --test-dir build -C Release

The plugin lands in `build/package/XPTablet/`. `-DXPT_BUILD_PLUGIN=OFF` builds only the tablet's screens and their off-line test
(`ui_shot`, which also writes PNG pictures of the screens into the build folder).

## Layout

- `src/plugin.cpp` - the X-Plane side: cockpit tablet, floating window, datarefs, commands
- `src/tabletui.cpp` - the tablet's screens (Dear ImGui, no X-Plane calls)
- `src/tabrender.cpp` - turns ImGui's output into clipped triangles
- `tests/ui_shot.cpp` - draws every screen off-line
- `tools/make_logo.py` - draws `assets/xptablet_logo.png`

## License

XPTablet is freeware, copyright (c) 2026 Alpine Aviation: free to download and use, with its source visible here. Selling it,
re-uploading it elsewhere or publishing changed versions needs written permission. The full terms are in `LICENSE.txt`.

Third-party notices: `LICENSES.txt` (those parts keep their own licenses).
