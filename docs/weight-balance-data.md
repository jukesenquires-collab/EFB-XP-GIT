# Weight & Balance data support

The page displays the imported SimBrief load sheet and compares its ZFW, TOW and LDW with the limits in that same plan. Its limit bars
are visual comparisons, not a dispatch or airworthiness determination. Displayed weights remain in SimBrief's selected units; no
unit conversion is performed.

No seat map or numeric CG envelope is drawn. The SimBrief data consumed by `src/simbrief.cpp` contains aggregate empty, passenger,
baggage, freight, payload, fuel and weight-limit values, but no per-station arms or CG envelope. ToLiss' public
[GAMING product page](https://toliss.com/pages/toliss-gaming) lists seven different aircraft models. The W&B page is gated by a
generic ToLiss flag; although the app also knows the aircraft ICAO type, it has no verified per-variant station-data table.
Publicly accessible product information did not provide verified station arms, loading limits or envelope points for those variants.
ToLiss directs technical support to its
[X-Plane.org support forum](https://forums.x-plane.org/forums/forum/391-toliss/); this implementation does not treat unverified
forum material as authoritative model data.

Until exact variant-specific data and a supported runtime interface are verified, the page explicitly marks the CG envelope
unavailable and directs pilots to the aircraft MCDU. It does not infer a CG from total weights or model a seat/station layout, and it
does not change passenger, cargo or fuel loads in X-Plane.

References: [SimBrief Dispatch documentation](https://www.simbrief.com/system/briefing.php);
[ToLiss GAMING aircraft list and support information](https://toliss.com/pages/toliss-gaming).
