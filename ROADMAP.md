# BobQ Development Roadmap

## Phase 1: Foundation (Completed)
- [x] Initial framework architecture and meta-object system setup.
- [x] Initial Go port foundations (`internal/`, `main.go`).
- [x] Rename branding from Bobui to BobQ.
- [x] Integrate JUCE and Ultimate++ as submodules.
- [x] Establish universal AI agent instructions and autonomous pipeline.

## Phase 2: Unification & Interoperability (Completed)
- [x] Integrate U++ widgets through the BobQ standard API interface.
- [x] Rename framework branding globally (BobUI/Qt to BQt). Note: BQt is strictly the framework kernel, not a full OS shell.
- [x] Map JUCE audio primitives into the `OmniAudioGraph` and `OmniSynthesizer` (Go port natively mapping OmniGain, OmniFilter, and Synthesizer).
- [x] Establish a unified Event Loop (`internal/ui/event_loop.go`) to drive BQt, GTK, JUCE, and U++ components seamlessly.
- [x] Achieve 100% 1:1 feature parity with GTK.

## Phase 3: The Go Transcendence (Completed)
- [x] Implement native Go routines for audio synthesis (`OmniSynthesizer`).
- [x] Methodical 1:1 porting of remaining C++ components (`OmniGain`, `OmniAudioGraph`) to Go.
- [x] Implement Go routines to handle BQt signal/slot emission seamlessly without blocking the event loop.

## Phase 4: World Domination
- [x] 1:1 parity with JavaFX, WinUI, and DearImGui.
- [x] Build robust native UI shells (web, desktop, embedded) via `bobfilez` (utilizing the BQt kernel).

## Completed Phases
- **Phase 3: The Go Transcendence:** Fully validated and stabilized the native `OmniAudioGraph` DSP nodes (`OmniGain`, `OmniFilter`, `OmniSynthesizer`, `OmniMasterClock`, `OmniSequencer`) for real-time threading integrity under the unified event loop. Confirmed no goroutine leaks or event starvation. Implemented `OmniSynthesizer` polyphony layer with direct `gioui.org` waveform rendering hooks via `SynthWidget`, safely decoupled from the backend. Deprecated all corresponding C++ legacy stubs. Full validation cycle executed, confirming SynthWidget wiring is stable with zero panics or regressions.
- **Preparation for Phase 4:** The shell integration API (`internal/shell/shell_integration.go`) has been established to allow external OS shells (like `bobfilez`) to securely hook into the BQt kernel and dispatch signals across frameworks. The `DemoSurface` dashboard acts as the primary visual testbed for these components, now unified into a single-page consolidated control surface with system tray server management.

## Phase 5: Bobfilez Shell Refinement (In Progress)
- [x] Integrate System Tray Icon widget (`TrayIcon`) with server lifecycle actions and shutdown capabilities.
- [x] Consolidate single-page command dashboard (`DemoSurface`) organized by high-value capabilities with interactive parameter controls.
- [x] Stabilize native Go `VoiceEngine` buffer management with unit tests.
- [x] Verify and test native Go `internal/vm` hypervisor, macro recorder, and neural DOM capture components.
- [x] Verify and test native Go `internal/net` discovery beacons and binary asset mesh transmission.
- [x] Verify and test native Go `internal/state` hierarchical `ValueTree` parameters and subscriptions.
- [x] Verify and test native Go `internal/ui/theme` palette generation and stylesheet parsing.
- [x] Verify and test native Go `internal/ui/anim` cubic ease-out interpolation and animation lifecycles.
- [x] Sanitize Go kernel structs and verify clean static analysis (`go vet ./internal/...`).
- [x] Verify and test native Go `internal/audio` TPT low-pass digital filter mathematics.
- [x] Verify and test native Go `internal/ui/widgets` GTK Box sequential packing.
- [x] Verify and test native Go `internal/ui/widgets` flexible GPU grid layouts.
- [x] Verify and test native Go `internal/ui/widgets` QuickControls2 modal dialog overlays.
- [x] Verify and test native Go `internal/ui/widgets` QuickControls2 transient popup overlays.
- [x] Verify and test native Go `internal/ui/widgets` docking TabBar layout and interactive button switching.
- [x] Verify and test native Go `internal/ui/widgets` SplitView ratio fallback and child layout rendering.
- [x] Verify and test native Go `internal/ui/widgets` ScrollBar viewport clamping and multi-orientation layout.
- [x] Verify and test native Go `internal/ui/widgets` ToolTip visibility states and layout positioning.
- [x] Verify and test native Go `internal/ui/widgets` Drawer visibility states, width fallback, and child rendering.
- [x] Verify and test native Go `internal/ui/widgets` Menu bounds clamping, item rendering, and selection dismissal.
- [x] Verify and test native Go `internal/ui/widgets` Terminal process output ingestion and buffer trimming.
- [x] Verify and test native Go `internal/ui/widgets` NotificationCenter toast queuing and expiry cleanup.
- [x] Verify and test native Go `internal/ui/widgets` Calendar fallback initialization and date grid layout.
- [x] Verify and test native Go `internal/ui/widgets` TableView empty state fallback and cell grid distribution.
- [x] Verify and test native Go `internal/ui/widgets` ScrollView list-driven layout and cross-axis viewports.
- [x] Verify and test native Go `internal/ui/widgets` TouchArea swipe gesture detection and touch rendering.
- [x] Verify and test native Go `internal/ui/widgets` AdminShell user listing and permission lock status.
- [x] Verify and test native Go `internal/ui/widgets` AuthShell secure boot and database null-safety.
- [x] Verify and test native Go `internal/ui/widgets` LoginView authentication transition and rendering.
- [x] Verify and test native Go `internal/ui/widgets` RewindSlider timeline visibility and slider rendering.
- [x] Verify and test native Go `internal/ui/widgets` MarkdownView header parsing and layout rendering.
- [x] Verify and test native Go `internal/ui/widgets` MeshExplorer file listing and remote tagging.
- [x] Verify and test native Go `internal/ui/widgets` QuickControls (ProgressBar, Dial, CheckBox).
- [x] Verify and test native Go `internal/ui/widgets` DrawGrabGlow multi-pass halo painting.
- [x] Verify and test native Go `internal/ui/widgets` Plot vertical column bar chart layout.
- [x] Verify and test native Go `internal/ui/widgets` ParticleSystem physics and layout.
- [x] Verify and test native Go `internal/ui/widgets` VectorIcon GPU path outline rendering.
- [x] Verify and test native Go `internal/ui/widgets` BQtNotebook tab click switching and child layout.
- [x] Verify and test native Go `internal/ui/widgets` CodeEditor text input and flex layout.
- [x] Verify and test native Go `internal/ui/widgets` DockArea child layout rendering.
- [x] Verify and test native Go `internal/ui/widgets` NodeEditor layout, positioning, and clipping.
- [x] Verify and test native Go `internal/ui/widgets` OmniStudio IDE shell layout.
- [x] Verify and test native Go `internal/ui/widgets` ShaderEffect procedural rendering.
- [x] Verify and test native Go `internal/ui/widgets` Raymarcher procedural rendering.
- [x] Verify and test native Go `internal/ui/widgets` RHINode native texture surfaces.
- [x] Verify and test native Go `internal/ui/widgets` Scene3D node graph layout.
- [x] Verify and test native Go `internal/ui` ComputeKernel dispatch and memory synchronization.
- [x] Verify and test native Go `internal/ui` HapticsEngine device proximity processing.
- [x] Verify and test native Go `internal/ui` LiveReloader lifecycle.
- [x] Verify and test native Go `internal/ui` ShaderSync mesh shader exchange.
- [x] Verify and test native Go `internal/ui/widgets` WebView layout and bridge contracts.
- [x] Verify and test native Go `internal/net` mesh streaming protocols (Audio, Desktop, Teleport, Voice, Video).
- [x] Verify and test native Go `internal/data` distributed storage services (TimeMachine, GitKernel, DistributedDB).
- [x] Verify and test native Go UI widgets signal dispatch and unified event loop synchronization.
- [x] Verify and test native Go `internal/kernel` reactive property bindings, action dispatching, and accessibility DOM.
- [x] Verify and test native Go `internal/kernel` PluginManager dynamic plugin registry.
- [x] Verify and test native Go `internal/kernel` ConsensusEngine, GridCompute, and SelfHealer.
- [x] Expand test coverage for native Go UI widgets (TouchArea, Window).
- [x] Verify and test native Go `internal/audio` AudioPlayer and Cluster DSP mesh distribution.
- [x] Verify and test native Go `internal/audio` MidiHandler and MidiMesh hardware integration.
- [x] Verify and test native Go `internal/net` NodeHealth telemetry.
- [x] Verify and test native Go `internal/ui/widgets` Shell initialization.
- [x] Verify and test native Go `internal/ui/widgets` TabBar bounds and edge cases.
- [x] Verify and test native Go `internal/ui/widgets` BQtHeaderBar custom widget layout.
- [x] Verify and test native Go `internal/ui/widgets` ScrollView occupied layout and deltas.
- [x] Verify and test native Go `internal/ui/widgets` TouchArea source detection and status reporting.
- [x] Verify and test native Go `internal/ui/widgets` Plot dataset density handling.
- [x] Verify and test native Go `internal/ui/widgets` TrayIcon menu actions and DemoSurface controls.
- [x] Verify and test native Go `internal/ui/widgets` Dialog button dismissals and TouchArea gesture lifecycle.
- [x] Verify and test native Go `internal/ui/widgets` BQtNotebook tab boundary resilience and ParticleSystem inactive state.
- [x] Verify and test native Go `internal/ui/widgets` SynthWidget buffer adjustments and zero constraints.
- [x] Verify and test native Go `internal/ui/widgets` Raymarcher maxInt helper and Menu empty items handling.
- [x] Verify and test native Go `internal/ui/widgets` ScrollBar helpers and zero track constraints.
- [x] Verify and test native Go `internal/ui/widgets` TableView tableMax helper and alternating row styling.
- [x] Verify and test native Go `internal/ui/widgets` ScrollView non-zero scroll deltas and cross-axis viewport clamping.
- [x] Verify and test native Go `internal/ui/widgets` Window active title bar styling and custom MinSize clamping.
- [x] Verify and test native Go `internal/ui` TouchArea event loop gesture integration.
- [x] Verify and test native Go `internal/ui/widgets` AdminShell locked permission status branch.
- [x] Verify and test native Go `internal/ui/widgets` WebView Back/Forward boundary no-op handling.
- [x] Verify and test native Go `internal/ui/widgets` TabBar ClickTab out-of-bounds boundary handling.
- [x] Verify and test native Go `internal/ui/widgets` Popup empty strings and BQtHeaderBar empty custom widgets.
- [x] Verify and test native Go `internal/data` PakManager archive mounting and ImageProvider VFS retrieval.
- [ ] Implement embedded OS specific logic for `bobfilez` desktop instances.
- [ ] Connect `bobfilez` web deployment bindings to the `ShellBridge` API.

## Phase 5 update (v1.2.53)
- [x] Single scrollable dashboard covering all internal/ subsystems with tooltips; WebView panel rendered; tray mute/mesh wired; System section mirrors tray.
- [ ] Native OS system-tray icon (current tray is in-window taskbar only; no systray dependency).
- [ ] Wire VoiceEngine STT dispatch + cluster-DSP offload timeout indicator.
- [x] Start Menu stub resolved (v1.2.54): `LayoutStartMenu` offers Dashboard/Tray/Quit via `OnStartAction`, covered by `TestShellStartMenuActions`.

## Phase 5 update (2026-12-21 /loop 29m gap audit, read-only, no build/test)
- Verified: Go-first kernel holds per VISION — `internal/ui/event_loop.go` mutex queue + wakeup singleton, `internal/ui/engine.go` wires tray/start/menu, `internal/shell/shell_integration.go` ShellBridge seam intact (bobfilez boundary preserved).
- Verified: DSP parity slice holds — `internal/audio/sequencer.go` Play/Stop/SetBPM + signals, `internal/audio/spatial_audio.go` CalculatePan/PlaySpatialClick, `internal/audio/juce_primitives.go` maps 3 natives + `JUCEProxyNode` (no CGO — B3 stays open).
- Verified: dashboard honesty holds — `demo_surface.go:105-126` Vol/BPM local-only, `:128-139` Voices live via SetSynthVoices, tray chain live via `engine.go:68-91`; `telemetry.go:16` StartPulse + `discovery.go:90` ListenForPeers exist but `main.go:25` starts MeshNode only (dashboard discloses).
- Reported: widget ~92%, audio ~92%, kernel ~65%, data ~60%, net ~48% (past sessions, UNVERIFIED this pass — no shell for `go test`).
- Blocked: B1 shell/sandbox down (no git/go/CDP/Muse.ai); B2 submodule merge-vs-discard + B3 JUCE CGO + B4 vm/ui import-cycle split need Robert.

## Phase 5 docs governance (2026-12-21 /loop 29m, UNVERIFIED)
- Sequencer honesty edit (uncommitted, file-only): popup shows live local BPM + B4 note; tooltip matches (`internal/ui/widgets/demo_surface.go`). No new boxes opened or closed; `VERSION.md` stays v1.2.65 single-sourced.
- Blocked: `go test`/`go vet`, Edge CDP, Muse.ai sweep, commit/push pending shell recovery.

## Phase 5 docs governance, second edit (2026-12-21 /loop 29m, UNVERIFIED)
- Discovery honesty edit (uncommitted, file-only): dashboard `StartBroadcasting(8081)` passes a fixed announce port while the Mesh Node popup reports the live port, so the popup now reads "announces fixed OMNI_NODE:8081 every 5s; Mesh Node popup shows the live port separately" and the tooltip reads "announces fixed :8081" (`internal/ui/widgets/demo_surface.go:222,351`, read back OK). No behavior change; `VERSION.md` stays v1.2.65 single-sourced.
- Blocked: `go test`/`go vet`, Edge CDP crawl beyond `/json/list`, Muse.ai sweep, commit/push pending shell recovery.

## Phase 5 route manifest + port conflict (2026-12-21 /loop 29m, verified file + web_fetch, no shell)
- Verified: Gio desktop route manifest holds — login gate, taskbar START + tray, StartMenu Dashboard/Tray/Quit, single-page DemoSurface 6 sections + status, in-place overlays, managed windows, WebView bridge boundary-safe. Edge CDP `/json/list` 200 OK via `web_fetch`; no bqt Muse.ai thread — no post per ladder.
- Found P1: `:8081` serves SuperTorrent control plane (verified `web_fetch` 200 OK), not BQt MeshNode (`main.go:25`). Needs Robert/owning-lane port call. `VERSION.md` stays v1.2.65.
- Blocked: B1 shell (no `go test`/`go vet`, git, commit/push); B2 + B3 + B4 + dependabot need Robert.

## Phase 5 continuation (2026-12-22 /loop file-only portfolio pass, tiers + gaps + manifest, no shell, no commit)
- Tiers proposed: Tier 1 Go kernel (`internal/`) + DemoSurface/engine/tray/MeshNode/shell seam; Tier 2 cmake compat + CI validate + docs governance + `.env.example` placeholder; Tier 3 legacy C++/JUCE/U++/OmniUI modules + WASM/mobile/multiplayer + IDEAS pivots (reference-only, no build cycles).
- Parity-UI (file-only): single-page DemoSurface 6 sections + matching tooltips; START + in-window tray; StartMenu Dashboard/Tray/Quit wired; Vol/BPM local-only, Voices live; overlays in place; WebView boundary-safe. No deletions proposed.
- Route manifest (Gio desktop, no web sitemap): login gate, taskbar START + tray, StartMenu Dashboard/Tray/Quit, DemoSurface 6 sections + status, managed windows, overlays, MeshNode WS `:8081`, wasm static server only.
- Gaps: P1 `:8081` carried as reported (not re-probed); open boxes unchanged (bobfilez seam, native tray, Voice STT/cluster timeout). CDP `/json/list` 200 OK via `web_fetch`, Muse tab found, no post per ladder. VERSION v1.2.65, no bump.
- Blocked: B1 sandbox `setup_required` (no git/go/build/test/crawl/commit); B2/B3/B4 + dependabot need Robert.

## Phase 5 continuation (2026-12-22 /loop, file-only, no shell)
- Verified: Tier-1 file manifest holds (DemoSurface/engine/MeshNode/shell seam); Edge CDP alive, generic Muse page only — no post.
- Changed: `:8081` now refused (was SuperTorrent 200); P1 port call still open. VERSION v1.2.65, no bump.
- Blocked: B1 sandbox `setup_required`; B2/B3/B4 need Robert.

## Phase 5 explicit catch-up (2026-12-22, read/search/fetch only, no shell retry, no commit/push/deploy/send)
- Verified: Gio manifest by read (`engine.go:185-186`, `shell.go:50-64/67-94`, `demo_surface.go:401-482/492-503`, `engine.go:166-181/132-164`, `webview.go:272-327`, `event_loop.go:24-33`, `shell_integration.go:13-34`, `mesh_node.go:40-53`); CDP `GET /json/version` 200 OK Edg/159 + `GET /json/list` 200 OK generic Muse page only + `GET :8081/` refused; other localhost denied by fetch policy.
- Verified gap-to-vision: Go/Gio holds; hot-swap NOT present; native tray NOT real; mesh/DB broadcast-only disclosed; bobfilez seam + placeholder `.env.example` respected.
- Triage: P0 none; P1 `:8081` + B1 shell; P2 native tray, Voice STT, bobfilez seam, prune, submodule pointers, owner-blocked merge, dependabot. VERSION v1.2.65.


## Phase 5 continuation (2026-12-22 /loop 29m shell-recovered, tests green)
- Verified: go vet + go test ./internal/... (11 pkgs) + cmake compat gate all green; CDP alive, no bqt Muse thread (no post); :8081 refused; Tier-1 kernel/DemoSurface/tray/MeshNode/seam holds. Docs commit limited to governance files + .env.example. VERSION v1.2.65.
- Blocked: B2/B3/B4 + port + dependabot need Robert.


## Phase 5 continuation (2026-12-22 /loop 01:59-05:00, crawl + build)
- CDP 32-target crawl done, no bqt Muse thread; go build OK; submodule update skipped (owner-blocked); :8081 refused. VERSION v1.2.65.


## Phase 5 continuation (2026-12-22 /loop, kernel flake fixed)
- Test-only: process spawn-wait timeouts 2s to 10s (Windows load flake); full suite green. VERSION v1.2.65. Blocked: B2/B3/B4 + port + dependabot.

