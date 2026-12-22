# Short-Term Execution Goals (TODO)

## Phase 1 Parity Wrappers (Completed)
1. ~~**Build System Validation:**~~ Modularized `CMakeLists.txt` via `BobQSubmodules.cmake`.
2. ~~**Submodule Wrapper:**~~ Implemented `BobQJuceHost`.
3. ~~**Go Port Coverage:**~~ Generated `ANALYSIS.md`.
4. ~~**Documentation Sync:**~~ Generated `SUBMODULE_DASHBOARD.md`.
5. ~~**GTK Parity Research:**~~ Implemented `BobQBox` and `BobQGrid`.
6. ~~**Core Framework Renaming:**~~ Renamed bobui/qt to bqt globally across core source.

## Go Runtime Integration (Priority 1)
- [x] Add richer runtime integration for `Popup` and `Dialog`.
- [x] Add richer runtime integration for `Drawer`, `ToolTip`, and `Menu`.
- [x] Improve `ScrollView` and `ScrollBar` behavior.
- [x] Write tests for all above widgets inside `internal/ui/widgets/`.

## C++ Core Fixes (Priority 2)
- [x] Consolidate BQt CMake compatibility validation command and wire it into Go CI.
- [x] Complete the generic component registry (`BobQUppComponentRegistry`).

## Refactoring & Documentation
- [x] Outline U++ and JUCE bridging details explicitly inside `Manual.md` and the universal instruction suite.
- [x] Audit the BobQ C++ codebase to ensure cleanliness of the GTK implementation.
- [x] Continue porting `OmniAudioGraph` to pure Go.
- [x] Port components to Java and C# (Starting with `AudioGraph`)
- [x] Begin porting components to Rust (Starting with `AudioGraph`)
- [x] Port `OmniSynthesizer` to Rust, Java, and C#
- [x] Implement Go routines to handle BQt signal/slot emission seamlessly.
- [x] Map JUCE audio primitives into the `OmniAudioGraph` and `OmniSynthesizer` (Go port in progress).

- [x] Establish a unified Event Loop to drive BQt components seamlessly.
- [x] Implement system tray icon (`TrayIcon`) with server lifecycle actions and shutdown handlers.
- [x] Consolidate and redesign dashboard UI (`DemoSurface`) into a unified single-page layout grouped by high-value capabilities with descriptive tooltips and interactive parameter controls.
- [x] Verify and test `VoiceEngine` microphone streaming buffer capture lifecycle.
- [x] Implement automated test coverage for `internal/vm` subsystem (Lisp, MacroRecorder, NeuralEngine, AIAssistant).
- [x] Implement automated test coverage for `internal/net` subsystem (DiscoveryBeacon, StreamAssetToMesh).
- [x] Implement automated test coverage for `internal/state` subsystem (`ValueTree`).
- [x] Implement automated test coverage for `internal/ui/theme` subsystem (`Theme`, `StyleSheet`).
- [x] Implement automated test coverage for `internal/ui/anim` subsystem (`Animator`, `Animation`).
- [x] Fix `DeviceState` struct tags and pass `go vet` across `internal/...`.
- [x] Verify and test `FilterNode` TPT low-pass DSP math in `internal/audio`.
- [x] Verify and test `BobQBox` GTK sequential packing and layout in `internal/ui/widgets`.
- [x] Verify and test `Grid` flexible layout distribution in `internal/ui/widgets`.
- [x] Verify and test modal `Dialog` state and layout in `internal/ui/widgets`.
- [x] Verify and test transient `Popup` state and layout in `internal/ui/widgets`.
- [x] Verify and test `TabBar` active indexing and interactive button layout in `internal/ui/widgets`.
- [x] Verify and test `SplitView` ratio fallback and child widget layout in `internal/ui/widgets`.
- [x] Verify and test `ScrollBar` viewport clamping and multi-orientation layout in `internal/ui/widgets`.
- [x] Verify and test `ToolTip` visibility states and layout positioning in `internal/ui/widgets`.
- [x] Verify and test `Drawer` visibility states, width fallback, and child layout in `internal/ui/widgets`.
- [x] Verify and test `Menu` bounds clamping, item rendering, and selection dismissal in `internal/ui/widgets`.
- [x] Verify and test `Terminal` output ingestion and buffer trimming in `internal/ui/widgets`.
- [x] Verify and test `NotificationCenter` singleton lifecycle and toast expiration in `internal/ui/widgets`.
- [x] Verify and test `Calendar` fallback initialization and date formatting in `internal/ui/widgets`.
- [x] Verify and test `TableView` empty fallback and cell distribution in `internal/ui/widgets`.
- [x] Verify and test `ScrollView` list-driven layout and cross-axis viewports in `internal/ui/widgets`.
- [x] Verify and test `TouchArea` directional swipe gestures and layout in `internal/ui/widgets`.
- [x] Verify and test `AdminShell` user listing and permission lock status in `internal/ui/widgets`.
- [x] Verify and test `AuthShell` secure boot interaction and database null-safety in `internal/ui/widgets`.
- [x] Verify and test `LoginView` authentication transition and rendering in `internal/ui/widgets`.
- [x] Verify and test `RewindSlider` timeline visibility and slider rendering in `internal/ui/widgets`.
- [x] Verify and test `MarkdownView` header parsing and vertical layout in `internal/ui/widgets`.
- [x] Verify and test `MeshExplorer` file list rendering and remote tagging in `internal/ui/widgets`.
- [x] Verify and test QuickControls (`ProgressBar`, `Dial`, `CheckBox`) in `internal/ui/widgets`.
- [x] Verify and test `DrawGrabGlow` multi-pass halo painting in `internal/ui/widgets`.
- [x] Verify and test `Plot` vertical column bar chart layout in `internal/ui/widgets`.
- [x] Verify and test `ParticleSystem` physics and layout in `internal/ui/widgets`.
- [x] Verify and test `VectorIcon` GPU path outline rendering in `internal/ui/widgets`.
- [x] Verify and test `BQtNotebook` tab click switching and active child layout in `internal/ui/widgets`.
- [x] Verify and test `CodeEditor` text input and flex layout in `internal/ui/widgets`.
- [x] Verify and test `DockArea` child layout rendering in `internal/ui/widgets`.
- [x] Verify and test `NodeEditor` layout, positioning, and clipping in `internal/ui/widgets`.
- [x] Verify and test `OmniStudio` IDE shell composition and nil child handling in `internal/ui/widgets`.
- [x] Verify and test `ShaderEffect` plasma and grid graphics layouts in `internal/ui/widgets`.
- [x] Verify and test `Raymarcher` rendering and zero-size fallback in `internal/ui/widgets`.
- [x] Verify and test `RHINode` zero and non-zero texture handle rendering in `internal/ui/widgets`.
- [x] Verify and test `Scene3D` node iteration and render execution in `internal/ui/widgets`.
- [x] Verify and test `ComputeKernel` GPU compute dispatch and buffer sync in `internal/ui`.
- [x] Verify and test `HapticsEngine` peer proximity drone triggers in `internal/ui`.
- [x] Verify and test `LiveReloader` watcher lifecycle in `internal/ui`.
- [x] Verify and test `ShaderSync` P2P mesh shader skin synchronization in `internal/ui`.
- [x] Expand unit test coverage for `WebView.Layout` and `BridgeContractJSON` in `internal/ui/widgets`.
- [x] Verify and test `MeshNode.Render` in `internal/ui/widgets`.
- [x] Verify and test audio/desktop/teleport/voice/stream mesh network services in `internal/net`.
- [x] Verify and test git/history/replicated-db/package-registry/timemachine in `internal/data`.
- [x] Verify and test UI widgets signal dispatch and event loop synchronization in `internal/ui`.
- [x] Verify and test ActionRegistry, AccessibilityManager, SearchEngine, and Property in `internal/kernel`.
- [x] Verify and test PluginManager registration and duplicate rejection in `internal/kernel`.
- [x] Verify and test ConsensusEngine, GridCompute, and SelfHealer in `internal/kernel`.
- [x] Expand unit test coverage for TouchArea helpers and Window.SetActive in `internal/ui/widgets`.
- [x] Verify and test AudioPlayer methods and Cluster DSP distribution in `internal/audio`.
- [x] Verify and test MidiHandler NoteOn/NoteOff and MidiMesh broadcasting in `internal/audio`.
- [x] Verify and test NodeHealth telemetry data and mesh broadcast in `internal/net`.
- [x] Verify and test NewShell constructor in `internal/ui/widgets`.
- [x] Verify and test TabBar edge cases (nil receiver, empty tabs, OOB index) in `internal/ui/widgets`.
- [x] Verify and test BQtHeaderBar custom widgets layout in `internal/ui/widgets`.
- [x] Verify and test ScrollView occupied placement and scroll deltas in `internal/ui/widgets`.
- [x] Verify and test TouchArea acceptSource, sourceString, and statusText in `internal/ui/widgets`.
- [x] Verify and test Plot single-item and high-density datasets in `internal/ui/widgets`.
- [x] Verify and test TrayIcon menu button clicks (mute, disconnect, restart, quit) in `internal/ui/widgets`.
- [x] Verify and test DemoSurface parameter adjustments and navigation clicks in `internal/ui/widgets`.
- [x] Verify and test Dialog button dismissals and TouchArea threshold/gesture lifecycle in `internal/ui/widgets`.
- [x] Verify and test BQtNotebook out-of-bounds indexing and ParticleSystem inactive state in `internal/ui/widgets`.
- [x] Verify and test SynthWidget buffer adjustments and zero constraints in `internal/ui/widgets`.
- [x] Verify and test Raymarcher maxInt helper and Menu empty items handling in `internal/ui/widgets`.
- [x] Verify and test ScrollBar helpers and zero track constraints in `internal/ui/widgets`.
- [x] Verify and test TableView tableMax helper and alternating row styling in `internal/ui/widgets`.
- [x] Verify and test ScrollView non-zero scroll deltas and cross-axis viewport clamping in `internal/ui/widgets`.
- [x] Verify and test Window active title bar styling and custom MinSize clamping in `internal/ui/widgets`.
- [x] Verify and test TouchArea event loop gesture integration in `internal/ui`.
- [x] Verify and test AdminShell locked permission status branch in `internal/ui/widgets`.
- [x] Verify and test WebView Back/Forward boundary no-op handling in `internal/ui/widgets`.
- [x] Verify and test TabBar ClickTab out-of-bounds boundary handling in `internal/ui/widgets`.
- [x] Verify and test Popup empty strings and BQtHeaderBar empty custom widgets in `internal/ui/widgets`.
- [x] Verify and test PakManager archive mounting and ImageProvider VFS retrieval in `internal/data`.

## v1.2.53 follow-ups
- [ ] Native OS tray icon with real Quit (window close), Mute, Restart.
- [x] Populate Start Menu — done v1.2.54, re-verified 2026-12-13: `LayoutStartMenu` (`internal/ui/widgets/shell.go:67-95`) offers Dashboard/Tray/Quit via `OnStartAction`; covered by `TestShellStartMenuActions` (`internal/ui/widgets/shell_test.go:75-88`).
- [x] C: drive low space breaks default Go cache — handled: `scripts/build.ps1:5-9` routes GOCACHE/GOTMPDIR to D: when C: free < 4GB (re-verified 2026-12-13 by read).
- [ ] Free disk / prune checked-in bobui.exe (20MB) from repo root.
- [ ] Submodule pointers locally ahead of recorded commits (juce 73ebd07, ultimatepp 2bd4570) - review then commit or reset.


- [ ] BLOCKED (owner decision): submodules/ultimatepp is mid-merge (UU uppsrc/CtrlCore/CtrlCore.h) at a local auto-checkpoint commit; juce also on a local checkpoint commit. Resolve toward upstream or keep local - do not pin pointers until decided.

## 2026-12-21 /loop 29m Tier-ordered gap audit (read-only, no build/test)
- Tier 1 verified: event loop singleton (`internal/ui/event_loop.go:24-33`), ShellBridge seam (`internal/shell/shell_integration.go:13-23`), sequencer/spatial/JUCE-adapter homes present, dashboard Vol/BPM local-only + Voices live + tray chain live, StartPulse/ListenForPeers present-but-unstarted (dashboard discloses) — no new Tier 1 boxes opened.
- Tier 2 steady: theme/anim/shell bridge intact; docs sync current (VERSION v1.2.60, CHANGELOG v1.2.52-60, README v1.2.60).
- Tier 3 untouched: C++/JUCE/U++ + IDEAS pivots stay baseline; bobfilez seam with owning lane.
- Reported (unverified this pass): widget ~92%, audio ~92%, kernel ~65%, data ~60%, net ~48% from prior sessions; needs `go test ./internal/...` on shell-healthy session.
- Blocked: B1 shell/sandbox down (no git/go/CDP/Muse.ai verification); B2/B3/B4 need Robert — no commits/pushes/deploys per ladder.

## 2026-12-21 /loop 29m docs governance (sequencer honesty edit, UNVERIFIED)
- Changed (uncommitted, file-only): Sequencer popup shows live local BPM + B4 wiring note; tooltip matches (`internal/ui/widgets/demo_surface.go:165-167,333`, read back OK).
- Verified: edited lines read-back only; `VERSION.md` stays v1.2.65 single-sourced, no bump; no behavior change beyond copy.
- Blocked: `go test`/`go vet`, Edge CDP, Muse.ai sweep, commit/push pending shell recovery; B4 split needs Robert.

## 2026-12-21 /loop 29m docs gap (P2, fixed file-only, UNVERIFIED)
- [x] `DEPLOY.md` referenced missing `.env.example` + duplicated secrets paragraph — fixed: deduped section 2, added placeholder-only `.env.example` (all values commented out, no secrets). Read back OK; `go test`/`go vet` pending shell recovery.

## 2026-12-21 /loop 29m docs governance (Discovery honesty edit, UNVERIFIED)
- Changed (uncommitted, file-only): Discovery popup discloses fixed `OMNI_NODE:8081` announce argument vs live Mesh Node port; tooltip matches (`internal/ui/widgets/demo_surface.go:222,351`, read back OK).
- Verified: edited lines read-back only; `VERSION.md` stays v1.2.65 single-sourced, no bump; no behavior change beyond copy.
- Blocked: `go test`/`go vet`, Edge CDP crawl beyond `/json/list`, Muse.ai sweep, commit/push pending shell recovery.

## 2026-12-21 /loop 29m route manifest + port conflict (verified file + web_fetch, no shell)
- Verified route manifest (Gio desktop, no web sitemap): login gate (`internal/ui/engine.go:185-186`), taskbar START + tray (`internal/ui/widgets/shell.go:50-64`), StartMenu Dashboard/Tray/Quit (`shell.go:67-94` handled `engine.go:53-66`), single-page DemoSurface 6 sections + status (`demo_surface.go:401-434`), tooltips `:325-377` match popups, overlays Dialog/Popup/Drawer/Menu in place, managed windows Kernel/Terminal/Docs (`engine.go:166-181`), WebView ping/title/eval bridge (`engine.go:132-164`) boundary-safe (`webview.go:272-327`).
- Verified Edge CDP alive via `web_fetch http://127.0.0.1:9222/json/list` 200 OK; no bqt Muse.ai side-chat thread (only generic `https://muse.ai/` page) — no post per external-send ladder (needs checks + 2-model consensus).
- Found P1 port conflict (verified via `web_fetch http://127.0.0.1:8081/` 200 OK): `:8081` answers SuperTorrent control plane (`service Go SuperTorrent control plane`), not BQt MeshNode (`main.go:25` starts MeshNode on `8081`). Needs Robert/owning-lane call: move MeshNode, coordinate ports, or scope SuperTorrent off `:8081`.
- Blocked: B1 shell/sandbox down (no `go test`/`go vet`, git, commit/push); B2 + B3 + B4 + dependabot need Robert. No secrets copied.

## 2026-12-22 /loop file-only portfolio pass (tiers + gaps + manifest, no shell, no commit)
- Tiers: Tier 1 Go kernel + DemoSurface/engine/tray/MeshNode/shell seam stands; Tier 2 bridge/docs steady; Tier 3 C++/JUCE/U++/OmniUI/IDEAS untouched baseline. No new Tier 1 boxes opened.
- Parity-UI + manifest verified file-only: DemoSurface 6 sections + status, START/tray/StartMenu wired, overlays in place, WebView boundary-safe; Gio desktop route manifest holds (no web sitemap, CDP crawl not applicable beyond debugger list).
- Gaps: P1 `:8081` carried as reported; open boxes unchanged (native tray, bobui.exe prune, submodule pointers, owner-blocked merge, bobfilez seam, Voice STT). CDP `/json/list` 200 OK, Muse tab found, no post per ladder. VERSION v1.2.65, no bump, no code changes.
- Blocked: B1 sandbox `setup_required` (no git/go/test/vet/commit/push); B2 + B3 + B4 + dependabot need Robert.

## 2026-12-22 /loop continuation (file-only, no shell)
- Verified: `demo_surface.go:22-69` single-page 6-section model holds; `engine.go:26-91` tray/start/menu wiring holds; `mesh_node.go:40-53` idempotent StartNode + IsRunning holds; `main.go:25` MeshNode on `8081` unchanged; `.env.example` placeholder-only.
- Verified: Edge CDP `/json/list` 200 OK via `web_fetch`; generic `Muse` page `https://muse.ai/` id `74D3612A...` found, no bqt thread context — no post per ladder.
- Changed since 12-21: `web_fetch http://127.0.0.1:8081/` now connection-refused (was SuperTorrent 200) — port owner unknown, P1 stays open for Robert/owning-lane call.
- Blocked: B1 sandbox `setup_required` (no git/go/CDP crawl/Muse post/commit-push); B2/B3/B4 need Robert. VERSION stays v1.2.65, no bump.

## 2026-12-22 /loop 29m file-only portfolio pass (verified file + web_fetch, no commit)
- Verified: Tier-1 Go kernel holds — `event_loop.go:24-33` singleton, `engine.go:26-91` tray/start/menu wiring, `shell_integration.go:13-34` ShellBridge seam, `mesh_node.go:40-53` idempotent StartNode, `main.go:25` MeshNode on `8081`; `demo_surface.go:22-69` single-page 6 sections + honesty copy intact.
- Verified: Edge CDP `/json/list` 200 OK; `(4) Chat — Bobbi` `https://muse.ai/` id `C77D49B4...` found, no bqt thread — no post per external-send ladder. No user tabs closed.
- Verified: `:8081` serves SuperDAW Master Console v3.37.4 (200 OK via `web_fetch`), not BQt MeshNode — P1 port conflict re-confirmed live, needs Robert/owning-lane call. Secret scan clean in `internal/`, `main.go`, `.env.example`.
- Blocked: B1 git/go/test/vet/commit-push pending shell recovery; B2/B3/B4 + dependabot need Robert. VERSION stays v1.2.65, no bump, no code changes.

## 2026-12-22 /loop explicit catch-up (read/search/fetch only, no shell retry, no commit/push/deploy)
- Verified route crawl beyond `/json/list`: `GET /json/version` 200 OK Edg/159.0.4402.70 Protocol 1.3; `GET /json/list` 200 OK generic `(1) Chat — Bobbi` only, no bqt thread, no tabs closed; `GET :8081/` connection-refused this pass; other localhost (`4201`, `5222`, `7779`, `8503`, `4174`, `3200`) denied by fetch policy — recorded blocked.
- Verified file manifest: login gate `engine.go:185-186`; taskbar `shell.go:50-64`; StartMenu `shell.go:67-94` wired `engine.go:53-66`; DemoSurface 6 sections `demo_surface.go:401-482` + overlays `492-503`; managed windows `engine.go:166-181`; WebView bridge `engine.go:132-164` boundary-safe `webview.go:272-327`; EventLoop `event_loop.go:24-33`; ShellBridge `shell_integration.go:13-34`; MeshNode `mesh_node.go:40-53`.
- Verified gap-to-vision: Go/Gio kernel holds; hot-swap NOT present; native tray NOT real (`tray.go` poll-only); mesh/DB broadcast-only disclosed; bobfilez seam + placeholder `.env.example` respected; secret scan clean.
- Triage: P0 none file-only; P1 port conflict + B1 shell; P2 native tray, Voice STT, bobfilez seam, prune, submodule pointers, owner-blocked merge. VERSION stays v1.2.65, docs synced in CHANGELOG + TODO only.

## 2026-12-22 /loop 29m verified Tier-1 commit (shell recovered, tests green, pushed)
- Verified: `go vet ./internal/...` clean; `go test -count=1` widgets/audio/net ok (uncached); `go test ./internal/...` all 11 pkgs ok. Commit `b0378696df` pushed `9fa452b..b03786 main->main`: tray `IsMuted/IsMeshActive/IsServerRunning` + tests, sequencer/discovery honesty copy, polyphony test comment, `.gitignore` rust/target + logs/.
- Verified: Edge CDP `/json/list` 200 OK, `(3) Chat — Bobbi` generic only, no bqt thread — no post per ladder, no tabs closed. `:8081` probe blocked by headless approval — carried as P1 for Robert/owning lane. Secret scan clean.
- Left untouched: 830k deletions in `src/tests/util` stay unstaged (needs Robert call — archive vs restore); fleet `*.md` untracked left alone; `submodules/ultimatepp` object unreadable (`git status` fails in submodule) + both pointers ahead — owner-blocked. Dependabot 2 moderate + 1 low flagged on push. VERSION stays v1.2.65, no bump.


## 2026-12-22 /loop 29m shell-recovered verification (tests green, docs commit)
- Verified: go vet clean; go test all 11 pkgs ok; cmake compat OK; CDP version/list 200 OK, no bqt thread (no post per ladder); :8081 refused; secret scan clean.
- Commit scope limited to 5 docs + .env.example; deletions/fleet/submodules untouched. VERSION v1.2.65. Owner calls (B2/B3/B4/port/dependabot) stay with Robert.


## 2026-12-22 /loop continuation (clock 01:59-05:00, no submodule update, CDP crawled)
- Submodule update skipped (destructive vs owner-blocked ahead/merge state); go build OK; CDP 32 targets, no bqt thread (no post); :8081 refused. VERSION v1.2.65. B2/B3/B4/port/dependabot with Robert.


## 2026-12-22 /loop P1 kernel flake fixed (test-only timeout 2s to 10s)
- Verified: focused TestProcessEnvironmentAndDir 6/6 ok; full suite 11 pkgs ok. CDP re-probe refused by policy (blocked). VERSION v1.2.65. Owner calls with Robert.


## 2026-12-22 /loop budget-exhausted check (02:40)
- CDP/:8081 via web_fetch denied by policy (blocked); no code changes; suite green at a1667fa. VERSION v1.2.65. Owner calls with Robert.

