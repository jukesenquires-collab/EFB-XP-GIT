# EFB-XP Rebuild Specification

This document records the user's expanded rebuild requirements as the additive
target for EFB-XP. It supplements the existing product and its working features;
it does not replace them. The work is phased, and this document is a
specification, not evidence that any feature is complete.

Windows 11 with X-Plane 12 is the sole simulator/plugin/installer target.
Remote browser clients such as iPad and Android remain in scope; macOS and Linux
plugin builds and installers are not required.

## Product and architecture

Build an independent, professional EFB platform for X-Plane 12, with an
original EFB-XP identity and an architecture informed by AlphaFloor's
documented behavior. XPTablet remains a reference for useful existing
functionality; EFB-XP must not depend on XPTablet.

AlphaFloor's supplied package did not include its plugin source. Reuse code or
assets only when source access and licensing permit. Where source is
unavailable, implement original code against documented interfaces and do not
claim to have reused or reproduced hidden internals.

EFB-XP owns its settings, data, database, app registry, cache, profile,
authentication, logs, internal API, network services, and update state. Keep
these separate from XPTablet; do not migrate or overwrite XPTablet user data
automatically. Share only simulator data and information obtained through
authorized integrations.

Inspect supplied source, archives, images, screenshots, logos, configurations,
and documentation. Maintain an evidence-based inventory of existing, missing,
partial, aircraft-specific, licensed, and credential-dependent functionality.
An icon, control, configuration file, or compatibility claim is not proof that
the feature works.

## Three shared display modes

All modes are views of one EFB-XP session. They use the same applications,
settings, flight plan, and integrations; changes made in one mode must update
the others without creating duplicate or conflicting sessions.

### 3D cockpit

- Integrate with compatible aircraft tablets and use the existing screen when
  safe, instead of creating a competing tablet.
- Support automatic AviTab-compatible detection and aircraft-specific adapters
  where documented interfaces require them.
- Investigate Laminar A330-300 Avionics API, ToLiss, Aerobask DA42 NG,
  Airfoillabs C172 Digital, Zibo 737, FlightFactor, Rotate, freeware, payware,
  and other AviTab-compatible aircraft.
- Read applicable `AviTab.json` settings and determine screen region,
  dimensions, aspect ratio, touch/mouse inputs, and takeover safety.
- Provide a way to release a screen and restore the aircraft's normal tablet.
- Integrate brightness, power, and aircraft controls only where supported.
- Advertise compatibility only after testing the actual aircraft behavior.
- Provide a standalone cockpit tablet adapter for supported aircraft that do
  not expose a compatible screen.

### Resizable 2D popup

- Provide a full EFB window for every aircraft, independently movable and
  resizable across monitors.
- Persist position and size, support keyboard and mouse interaction, and
  provide a configurable open/close shortcut.
- Keep popup state synchronized with the cockpit and remote views.

### Wi-Fi remote EFB

- Host a secure local web interface for iPad, Android, phones, and modern
  browsers; show the LAN URL and provide a QR code.
- Require no cloud account or companion-app installation for local use.
- Use a responsive, semantic interface with real-time WebSocket
  synchronization, touch-friendly controls, pinch zoom, smooth scrolling,
  connection status, automatic reconnection, and multiple paired devices where
  practical.
- Provide full application access as it is implemented. Do not treat
  screenshot streaming as the remote EFB; any legacy picture transport is not
  a substitute for shared semantic state and app functionality.
- Preserve secure pairing, local-network boundaries, TLS, token handling, and
  explicit user approval for sensitive actions.

## Aircraft detection and compatibility

On aircraft load, identify the aircraft and its directory, inspect relevant
AviTab configuration, find display geometry and interaction interfaces, check
for plugin conflicts, and select a verified adapter or safe fallback.

The design must allow new aircraft adapters without rewriting the EFB core.
Support a generic AviTab-compatible path where it is genuinely compatible, and
specific adapters for aircraft that need them. Never assume that the presence
of `AviTab.json` alone proves takeover or input compatibility.

## Core interface

- Use a restrained, professional aviation design with clear typography,
  spacing, contrast, and responsive layouts.
- Reduce launcher icon size; use minimal recognizable symbols, restrained
  colors, consistent proportions, and subtle active states.
- The home screen should support flight overview, callsign, aircraft,
  departure/destination/alternate, Zulu and local time, progress, phase, ETA,
  weather, aircraft status, notifications, widgets, and quick access.
- Replace two-dot pagination with previous/next arrows and a numerical
  `PAGE n / total` indicator, including disabled states, transitions, touch,
  swipe, and correct page counts.
- Provide a persistent dock with pinning, unpinning, rearranging, highlighting,
  quick switching, and customization.
- Preserve existing useful EFB-XP behavior while the interface is redesigned.

## Application ecosystem

Build an independent App Store with search, categories, install/uninstall,
updates, descriptions, versions, installed-app listing, persistent settings,
and appropriate permissions. Combine related functions into coherent apps
where that improves workflows; do not add icons for unimplemented features.
Every visible feature must work or clearly state why it is unavailable.

Target application groups:

- **Flight Operations:** SimBrief OFP and dispatch, flight planning and
  progress, navigation log, flight logbook, route analysis.
- **Navigation:** Navigraph Charts where authorized, moving map, airport
  charts, SID/STAR and approach browser, airways, navaids, waypoints, AIRAC
  information.
- **VATSIM:** live radar/traffic, ATC and controller information, ATIS, and
  pilot details. Investigate VatSpy-compatible functionality without claiming
  a Windows desktop program can run inside the tablet.
- **Aviation Weather:** METAR, TAF, NOTAMs, SIGMET, radar, winds aloft,
  turbulence, and weather-route maps.
- **Aircraft Management:** take-off and landing performance, weight and
  balance, fuel, and ground services.
- **Communications:** ACARS, CPDLC, and PDC through Hoppie where supported.
- **Utilities and Entertainment:** checklists, notes, calculator, browser,
  world clock, unit converter, aviation news, and genuinely playable,
  lightweight games.
- **Documents and Customization:** flight documents, backgrounds, themes,
  widgets, layouts, and dock settings.

Each app needs a suitable interface, persistent settings, error handling, and
real data. Do not represent fake data or non-functional buttons as integrations.

## Flight and aircraft functions

### SimBrief

Provide pilot-ID configuration, import latest, refresh, review/accept/dismiss,
and display the OFP, callsign, aircraft, flight number, origin, destination,
alternate, route, level, cost index, fuel, payload, passenger/cargo weights,
ZFW, TOW, departure/arrival estimates, navigation log, weather, NOTAMs, ATC
flight plan, and full briefing where supplied. A new accepted plan updates
dependent apps. Include ETA and actual-time fields in the navlog; update ETA
after take-off with a setting to disable it.

### Performance and loading

Provide take-off, landing, and weight-and-balance tools with runway,
conditions, wind, pressure/temperature, aircraft load, configuration, speeds,
distances, weights, limits, and warnings where supported.

Weight and balance should include a functional seat/loading view for
passengers, cargo, and fuel, ZFW/TOW/landing weight, CG, and a CG envelope.
Use verified aircraft-specific station arms, loading interfaces, limits, and
calculations only. Identify whether values are planned, simulator-reported, or
applied. Unsupported or unverified aircraft must not receive invented limits
or calculations.

### Navigation data

Display the active AIRAC cycle and data source in Settings. Identify whether
X-Plane is using Navigraph Custom Data or default data, and show when charts
and simulator procedures may differ. Respect navigation-data licensing.

### Ground services

Where supported, provide jetways, passenger/cargo doors, ground power, air,
chocks, refuelling, pushback, and handling. Use real simulator or aircraft
status and document unsupported services.

### Shared cockpit

Investigate actual multiplayer synchronization. Show remote users and identify
local versus remote state. Keep flight plans and sessions consistent where
the simulator or aircraft supports it; never assume datarefs synchronize.

## Integrations, licensing, and performance

Use official APIs where possible and websites where appropriate for
Navigraph, SimBrief, VATSIM, Hoppie, Aviation Weather, Windy, Flight Plan
Database, Discord, and other listed services. Respect credentials, API
restrictions, privacy, and licensing; disclose integrations that need
developer approval or user credentials.

Provide Low Latency, Balanced, High Quality, and Custom performance modes.
Optimize rendering, network traffic, semantic state updates, touch response,
memory, CPU, caching, background tasks, and app startup. Avoid unnecessary
continuous image streaming and avoid degrading X-Plane frame rate.

## Windows installation, updates, and documentation

Provide a branded Windows executable installer and ZIP package with install,
uninstall, repair, and update workflows; detect or browse for X-Plane, show
progress and useful errors, check dependencies, and report success. Back up
and preserve EFB-XP settings/data during updates. Uninstall only EFB-XP-owned
files and never delete unrelated simulator data. Disclose code-signing status.

Rewrite the user README and add developer architecture/API/aircraft-adapter
documentation. Cover features, installation/removal/updates, configuration,
all display modes, AviTab compatibility, integrations, aircraft support,
troubleshooting, known limitations, credits, and licenses. Document only
features that have actually been implemented and tested.

## Delivery order

1. Inventory supplied material and current behavior; record evidence and
   constraints.
2. Isolate EFB-XP identity, storage, settings, app registry, and internal
   interfaces while preserving existing useful features.
3. Implement and verify cockpit detection/adapters and display takeover.
4. Deliver the synchronized 3D, 2D popup, and secure semantic remote modes.
5. Redesign the shell and app ecosystem; implement apps in focused layers.
6. Add verified integrations, aircraft-specific performance/loading, ground
   services, and multiplayer support where technically available.
7. Build the Windows installer, update/uninstall behavior, and documentation.
8. Test on Windows 11/X-Plane 12 with actual aircraft, remote browser devices,
   multi-monitor setups, and performance. macOS/Linux plugin validation is out
   of scope.

## Acceptance and reporting

Do not call the rebuild complete until the three modes share one session,
storage is independent, advertised aircraft and integrations are verified,
apps and installer behavior work, documentation matches reality, and the
acceptance tests have passed. Track implementation and evidence by layer.
Report missing credentials, unavailable aircraft, unsupported APIs, licensing
limits, canceled CI, and unperformed X-Plane tests plainly. A successful
compile or mock test is not a substitute for in-simulator validation.
