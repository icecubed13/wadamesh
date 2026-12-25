# ThinkNode M9 usability development

Experimental branch only. Preserve upstream mesh protocol, identity, data, existing shortcuts and both controller addresses. No release or keyboard-controller flash before hardware verification.

## Stage 1: keyboard
- [x] Explicit host-side case-state component and test source (not yet integrated).
- [x] Implement composer-only Case action in the existing long-OK edit menu, cycling abc / Abc / ABC. Case mode is indicated in the message counter, one-shot is consumed by the next ASCII letter, and mode resets on leaving the composer or locking/sleeping. No password, PIN or terminal transformation. Host case tests pass; physical menu navigation and display still need verification.
- [ ] Verify Elecrow controller source, revision, flashing/recovery and ability to emit Sym+Shift events. Stock controller only returns final characters; do not guess chords or intercept printable characters.
- [ ] Sticky symbol, text editing, repeat/debounce controls, draft preservation, undo. Preserve existing double-space language selection unless user changes preference.
## Stage 2: Wi-Fi
- [x] Inspect existing saved slots and auto-join in UITask and rejoin code; upstream WifiRoam already iterates saved auto-join profiles when active AP is absent.
- [x] Implement 16-slot storage policy and test legacy slot keys and SSID-specific password retention.
- [x] Implement M9 full-storage rejection, explicit forget confirmation, saved password edit/reconnect, connection-start failure feedback, and avoid interrupting an existing Wi-Fi connection merely by opening Settings. A deliberate scan may briefly disconnect. Firmware compilation and physical navigation/switching checks still required.
- [ ] Connection priority, optional idle shutdown, remaining failure handling and hardware migration checks. Keep credentials local and out of logs/exports; retain existing profiles and avoid scan/reconnect conflicts.
## Further stages
- [ ] Messaging: drafts per conversation, search, favorites, templates, outbox, length and acknowledgments, confirmation and optional local dictionary.
- [ ] Navigation: configurable physical buttons where events exist, focus retention, contextual labels, accelerated scrolling and compact control panel.
- [ ] Hardware: backlight brightness/timeout (controller dependent), alerts, motion, GPS, battery estimates, compass, charging, storage and USB.
- [ ] Operating profiles: everyday, extended battery, field, silent and custom; preserve mesh reception by default.
- [ ] Repeater tools: telemetry, reachability, coverage CSV/KML, diagnostics and remote configuration; GFSK/GDFU only after compatibility and recovery verification.

## Verification
- Host test: `c++ -std=c++17 -Wall -Wextra -Werror test/test_m9_case_mode.cpp -o /tmp/m9-case && /tmp/m9-case`
- Existing M9 keyboard and Wi-Fi regression suites.
- PlatformIO target: `ThinkNode_M9_companion_radio_touch`.
- Simulator navigation and actual M9 tests on both supported revisions where hardware is available.
- No merge, release or flashing until reviewed. Never report unrun tests as passed.
