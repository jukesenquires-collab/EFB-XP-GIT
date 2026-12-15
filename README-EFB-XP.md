# EFB-XP (personal build of XPTablet) - build 3, Windows 11

Based on XPTablet by Alpine Aviation (see LICENSE.txt: personal use; the licence's terms still apply to this build).
NOT tested inside X-Plane. Test it and report what you see.

## Build (nothing to install): GitHub Actions
1. Free GitHub account -> new PRIVATE repository.
2. Unzip EFB-XP-source.zip, upload the CONTENTS of the xptsrc folder (keep the .github folder).
3. Actions tab -> "build" runs (15-25 min). Download the artifact "EFB-XP".
4. Close X-Plane, extract the artifact, and run `SETUP.bat` from the EFB-XP folder. Enter your X-Plane 12 folder when prompted;
   the installer copies EFB-XP into Resources/plugins and does not delete files. If XPTablet is already installed, remove its old
   plugin folder yourself to avoid two tablet plugins competing.
   Settings, notes, logbook and the paired iPad carry over (same data folders as XPTablet).
5. X-Plane: Plugins menu -> EFB-XP.

## What this build has
- New logo (tablet with a runway in it), wordmark in the status bar, iPad home-screen icon. Sources: tools/make_logo.py, assets/xptablet_logo.png.
- Home screen: "Flight Dispatch" card (route, callsign, aircraft, OFP READY, progress), "Clock" card (sim date + Zulu),
  glossy tiles. Add the cards with: long-press the home screen -> + -> Add Widget -> Flight Dispatch / Clock. (Your existing layout is kept.)
- App Store (Aircraft Management): Take-off Perf, Landing Perf, Weight & Balance - ToLiss aircraft only (other aircraft see a notice).
    * Take-off / Landing Perf show SimBrief's own runway analysis (V1/VR/V2, flaps, thrust/flex, Vref, distance dry/wet).
      They need the plan generated in SimBrief with "Runway Analysis" ticked, for an aircraft type SimBrief supports.
      The field names come from SimBrief's published format; I could not test against a real plan. The MCDU's PERF page is the reference.
    * Weight & Balance shows the plan's load sheet against max ZFW / TOW / LDW. No CG (SimBrief has none).
- App Store web apps: Aviation Weather, ATC Bookings (VATSIM), Flight Plan DB, Windy.
  Already in the store: Navigraph, VATSIM Radar/Hub, SimBrief, ForeFlight, SkyVector, Hoppie ACARS, D-ATIS, Discord, Flightradar24...
- Lighter iPad link (see EFB-XP-changes.patch): TCP_NODELAY, 2 ms server wake, tap steps not capped, light pictures while moving then sharp,
  separate changes sent separately, touch-moves once per screen refresh. Settings -> Performance: set the tablet rate to 60.
- Settings -> Data shows the AIRAC cycle from the active earth_nav.dat (Custom Data first, then X-Plane's default); it says when the
  header does not include a readable cycle.
- Dispatch: "Reload OFP" button (top right): asks SimBrief for your latest plan (needs your SimBrief ID in Settings, Accounts), then the Flight Plan page
  shows its review window; the Flight Dispatch card, Take-off/Landing Perf and Weight & Balance all follow the imported plan.
- Update checker off, no skunkcrafts_updater.cfg (it would restore the original).

## Tests that pass here
ui_shot (every screen drawn, incl. the new ones) and localserver_test (real TLS, incl. the new picture-pieces test).
