# Changelog

## [Unreleased]
### Verified
- Route manifest holds file-only (Gio desktop, no web sitemap): login gate (`engine.go:185-186`), taskbar START + tray (`shell.go:50-64`), StartMenu Dashboard/Tray/Quit (`shell.go:67-94` wired `engine.go:53-66`), DemoSurface 6 sections + status (`demo_surface.go:401-482`), overlays Dialog/Popup/Drawer/Menu/ToolTip in place (`demo_surface.go:492-503`), managed windows Kernel/Terminal/Docs (`engine.go:166-181`), WebView ping/title/eval bridge (`engine.go:132-164`) boundary-safe (`webview.go:272-327`), EventLoop singleton (`event_loop.go:24-33`), ShellBridge seam (`shell_integration.go:13-34`), MeshNode idempotent StartNode + IsRunning (`mesh_node.go:40-53`).
- Edge CDP crawl beyond `/json/list` via `web_fetch` (no shell): `GET /json/version` 200 OK Edg/159.0.4402.70 Protocol 1.3; `GET /json/list` 200 OK, generic `(1) Chat — Bobbi` `https://muse.ai/` only, no bqt thread — no post per external-send ladder, no tabs closed; `GET http://127.0.0.1:8081/` connection-refused this pass (neither MeshNode nor prior SuperTorrent/SuperDAW answering); other localhost targets (`4201`, `5222`, `7779`, `8503`, `4174`, `3200`) `web_fetch` network-access-denied by policy — external-browser sweep blocked, recorded as blocked not verified.
- Gap-to-vision audit file-only: VISION Go Transcendence holds for Gio kernel/loop/dashboard/mesh-stub/WebView-local; hot-swap Qt/U++/JUCE/GTK/DearImGui NOT present (C++ legacy unstable per DEPLOY, submodules owner-blocked); native OS tray NOT real (in-window taskbar; `tray.go:IsServerRunning` poll-only); mesh/DB/TimeMachine broadcast-only paths disclosed; bobfilez seam respected, `.env.example` placeholder-only, secret scan clean (instructional mentions only).
### Reported
- P1 port conflict carried: `main.go:25` MeshNode on `8081`; 12-21 saw SuperTorrent then SuperDAW on `8081`, 12-22 re-probes connection-refused. Needs Robert/owning-lane port call; no change made.
### Fixed
- `DEPLOY.md` section 2 deduped (was two copies of the secrets paragraph); added placeholder-only `.env.example` (all values commented out, no secrets) so the copy instruction resolves (UNVERIFIED: file-only, no `go test`/`go vet`, shell down).
- Discovery popup now discloses its fixed `OMNI_NODE:8081` announce argument vs the live Mesh Node port; tooltip matches (`internal/ui/widgets/demo_surface.go:222,351`, UNVERIFIED: file-only, no `go test`/`go vet`, shell down).
### Changed
- Sequencer popup now shows live local BPM via Sprintf and notes `GetBPM`/`IsPlaying` read-back exists for future B4 wiring; tooltip updated to match (`internal/ui/widgets/demo_surface.go`, UNVERIFIED: file-only, no `go test`/`go vet`, shell down).
### Verified
- Read-back of both edited lines only; `VERSION.md` stays v1.2.65 single-sourced, no bump.
### Blocked
- `go test`/`go vet`, Muse.ai sweep, commit/push pending shell recovery (sandbox `setup_required`, no retry); Edge CDP route crawl completed as far as `web_fetch` allows (`/json/version` + `/json/list` + `:8081` refused; other localhost denied by policy); B2 merge-vs-discard + B3 JUCE CGO + B4 import-cycle split + dependabot alerts need Robert. Triage: P0 none file-only; P1 port conflict + B1 shell; P2 native tray, Voice STT, bobfilez seam, prune, submodule pointers, owner-blocked merge.

## [1.2.65] - 2026-12-21 /loop 29m Tier-1 fixes (VERIFIED, go test green)
### Added
- `Sequencer.GetBPM` / `Sequencer.IsPlaying` mutex-safe read-back accessors (`internal/audio/sequencer.go`) for dashboard parity; existing SetBPM/Play/Stop/TickBeat behavior untouched.
- TimeMachine success popup now shows the live mesh peer count and discloses broadcast-only behavior when the DB is unconnected (`internal/ui/widgets/demo_surface.go`); NodeHealth popup now states the StartPulse 10s interval.
### Fixed
- `SpatialAudio.CalculatePan` now clamps out-of-bounds coordinates to [-1.0, 1.0] (`internal/audio/spatial_audio.go`); in-bounds -1.0/0.0/1.0 expectations unchanged.
### Verified
- `go test ./internal/...` all 11 pkgs ok (audio/data/kernel/net/shell/state/ui/anim/theme/widgets/vm); `go vet ./internal/...` clean; `demo_surface.go` gofmt-clean (`sequencer.go`/`spatial_audio.go` flagged only for CRLF-vs-LF endings, pre-existing).
### Reported
- Coverage claims carried forward from prior sessions (not re-measured): widgets ~92%, audio ~92%, kernel ~65%, data ~60%, net ~48%.
### Blocked
- B2 submodule merge-vs-discard (ultimatepp object unreadable, `git status` fails in submodule) + B3 JUCE CGO + B4 import-cycle split need Robert. CDP crawl beyond `/json/list` and Muse.ai post not run (external send needs 2-model consensus).

## [1.2.60] - 2026-11-14
### Fixed
- MeshNode: private ServeMux with idempotent StartNode (second call no longer panics on duplicate pattern; tested on port 0), comma-ok peer JSON handling with nil ledger guard, new IsRunning() accessor. Dashboard Mesh Node shows live running/port/peers. (HANDOFF v1.2.60)

## [1.2.59] - 2026-11-14
### Fixed
- DiscoveryBeacon: GetDiscoveryBeacon is now a singleton (was a new beacon per call); StartBroadcasting has nil/error guards and StopBroadcasting/IsBroadcasting. Dashboard Discovery really starts it and reports state+peer count. (HANDOFF v1.2.59)

## [1.2.58] - 2026-11-14
### Added
- TimeMachine button really calls CommitState (broadcast-only when DB unconnected); Permissions=live CanInteract check; Consensus really calls ProposeMutation (local stub, labelled); SelfHeal shows live ActionRegistry.Count + Accessibility.ElementCount (count 0 truthful, UpdateTree never populates yet). GitKernel.AutonomousCommit deliberately NOT wired (needs confirmation design). (HANDOFF v1.2.58)

## [1.2.57] - 2026-11-14
### Added
- LIVE readouts: Undo=Depth(), Clipboard text/MIME, Search=real GlobalSearch (SEEDED stub index, labelled), MeshDB/VFS=AssetCount/FileCount.
### Fixed
- GlobalSearch data race (goroutine appended to shared slice without lock); now holds SearchEngine.mu. Verified with go test -race on kernel/data/widgets per log. (HANDOFF v1.2.57)

## [1.2.56] - 2026-11-14
### Added
- LIVE readouts: Health=MeshNode.PeerCount (new mutex-safe accessor), Plugins=PluginManager.GetLoadedPlugins, ValueTree=ParameterCount/Keys (new sorted Keys accessor), MacroRecorder.Stats() accessor added but dashboard-blocked by widgets->vm/audio import cycle (needs NeuralEngine ui-dep interface split; owner/architecture decision). (HANDOFF v1.2.56)

## [1.2.55] - 2026-11-14
### Added
- Dashboard Health shows LIVE MeshNode.PeerCount.
### Other
- Submodule pointers deliberately NOT committed: juce on local auto-checkpoint, ultimatepp mid-merge (UU uppsrc/CtrlCore/CtrlCore.h). Owner decision required: resolve merge upstream vs discard. (HANDOFF v1.2.55)

## [1.2.54] - 2026-11-14
### Added
- Shell.LayoutStartMenu populated (was static 'Applications' label): Dashboard/Tray/Quit actions via Shell.OnStartAction; TestShellStartMenuActions. (HANDOFF v1.2.54)

## [1.2.53] - 2026-11-14
### Added
- DemoSurface consolidated: one scrollable page, 6 value-ordered sections, ~40 controls with hover tooltips; Vol/BPM/Voices/WebView/System mutate real state; inspect buttons open explanatory Popup + status line (do not claim backend execution).
- Tray clarified as in-window taskbar (NOT OS tray); Quit stops EventLoop only. Mute/Mesh wired log-only. scripts/run.ps1 (BelowNormal, logs/). (HANDOFF v1.2.53)

## [1.2.52] - 2026-11-12
### Other
- Repository sync: fetched all remotes/tags; all remote feature branches 0 unique unmerged commits vs main. Submodules updated to upstream origin/master tips (juce d60b7a7 / JUCE 9.0.5, ultimatepp 1a56dd3); added build.bat; .gitignore covers nested build_output/ and rust target/. (HANDOFF 2026-11-12 sync)
- Note: v1.2.0..v1.2.51 entries were never written to this file (only scattered notes in HANDOFF.md); gap recorded, not reconstructed.

## [1.1.76] - 2026-07-03
### Added
- Completed Phase 2 of the roadmap.
- Successfully mapped JUCE audio primitives (`OmniSynthesizer` and `OmniGain`) into the unified Go `OmniAudioGraph`. Unknown primitives correctly fall back to the simulated `JUCEProxyNode` bridge.
- Enhanced the BQt Signal System to execute slots asynchronously via the unified `EventLoop` instead of independent goroutines, establishing cross-framework event dispatch.
- Stabilized the Go package graph running `go mod tidy` and verified the build using `go build` and `go test`.
- Kicked off Phase 3: The Go Transcendence.

## [1.1.75] - 2026-06-25
### Added
- Finalized Phase 2 GTK parity by implementing `BQtNotebook` and `BQtHeaderBar` native Go wrapper equivalents.
- Added cross-toolkit Event Loop synchronization testing (`TestEventLoopSynchronization`) spanning BQt, GTK, JUCE, and U++ simulated tasks.
- Normalized documentation across the repository to definitively structure BQt as a framework kernel, clarifying the OS shell capabilities as the separate scope of the `bobfilez` project.
- Fully represented backend features in the UI dashboard (DemoSurface) including UndoStack, TimeMachine, Clipboard Sync, Omni Search, and Mesh Network with interactive buttons and descriptive tooltips organized natively in grid views.

## [1.1.73] - 2026-06-22
### Added
- Implemented native Go routines to handle BQt signal/slot emission seamlessly (`internal/ui/signals.go`).
- Signal emissions are executed asynchronously via goroutines to perfectly mirror Qt's queued connection behavior and maintain a non-blocking event loop.

## [1.1.72] - 2026-06-22
### Added
- Mapped JUCE audio primitives into the Go `AudioGraph` via `JUCEAudioGraphAdapter` to bridge external C++ processors natively into Go.
- Added `JUCEProxyNode` to simulate the FFI/CGO barrier for bridging DSP logic.

## [1.1.71] - 2026-06-21
### Added
- Ported the `OmniSynthesizer` component to Rust, Java, and C# to maintain cross-language parity.
- Maintained 1:1 cross-language feature parity regarding polyphony management and `Process()` audio buffer sine generation.

## [1.1.70] - 2026-06-21
### Added
- Ported the `OmniGain` component to Rust, Java, and C# to maintain cross-language parity.
- Implemented `Process()` logic for gain scaling across all ports with unit tests.

## [1.1.69] - 2026-06-20
### Added
- Initiated Java and C# ports of the framework, starting with the `AudioGraph` component (`java/src/main/java/com/bqt/audio/AudioGraph.java`, `csharp/src/Audio/AudioGraph.cs`).
- Achieved 1:1 parity with the Go backend's `AudioGraph` logic including standard lifecycle (`Start()`, `Stop()`) and connection logic for both Java and C#.

## [1.1.68] - 2026-06-20
### Added
- Initiated Rust port of the framework, starting with the `AudioGraph` component (`rust/src/audio/audio_graph.rs`).
- Established 1:1 parity with the Go backend's `AudioGraph` logic including standard lifecycle (`Start()`, `Stop()`) and connection logic.
## [1.1.67] - 2026-06-20
### Added
- Added `Start()` and `Stop()` logic into `internal/audio/audio_graph.go` to achieve feature parity with C++ `OmniAudioGraph`.
### Changed
- Performed codebase renaming, changing core framework references from `bobui` to `bqt` within the Go backend (`internal/` and `main.go`).


## [1.1.66] - 2026-05-19
### Added
- Implemented `Synthesizer` in Go (`internal/audio/synthesizer.go`) to port `OmniSynthesizer` C++ logic to pure Go. It supports polyphony management and simple sine wave generation via the `AudioNode` interface.
- Added tests for `Synthesizer` in `internal/audio/synthesizer_test.go` covering polyphony constraints and audio buffer processing.
### Changed
- Fixed broken build for Go pure ui engine (`DemoSurface`).


All notable changes to this project will be documented in this file.

## [1.1.0] - 2026-04-03
### Added
- **Liquid Glass Edition**: Complete Notepad++ UI overhaul with Apple-inspired liquid glass aesthetics.
- `LiquidGlass.h` — Comprehensive glass material system:
  - `LiquidGlassPalette`: Centralized color/opacity token system (17 design tokens).
  - `LiquidGlassDWM`: Windows DWM integration (Win11 Acrylic, Win10 Acrylic, Vista blur-behind).
    - `enableBlurBehind()`: Real OS-level backdrop blur via DWM.
    - `setDarkMode()`: DWM dark title bar chrome.
    - `setRoundedCorners()`: Windows 11 window corner rounding preference.
    - `setBorderColor()`: DWM border accent color tinted to glass rim.
  - `LiquidGlassPainter`: Multi-layer glass surface renderer:
    - `drawGlassBackground()`: 7-layer glass: tint→sheen→refraction→rim highlight→rim shadow→border.
    - `drawAccentGlow()`: Radial focus glow for active elements.
    - `drawLiquidDrop()`: Animated teardrop/bubble with specular catch-light.
  - `LiquidGlassEffect` (QGraphicsEffect subclass): Software multi-pass Gaussian blur fallback
    for inner panels (3× box blur approximation = O(n) per pixel).
  - `LiquidGlassStyleSheet`: Complete QSS token library for: MainWindow, MenuBar, Menu,
    TabWidget/TabBar, StatusBar, ToolBar, Editor (QPlainTextEdit + scrollbars), Dialog.
- `NppLiquidGlass_Main.cpp` — Full Liquid Glass main window:
  - `BubbleOverlay`: Animated liquid bubble decoration widget (mouse-transparent, 18 bubble cap,
    sinusoidal drift, alpha lifecycle fade-in/out, 5-color palette, ~30fps timer).
  - `GlassEditorPanel`: Glass-framed editor widget with paintEvent glass rim painting.
  - `GlassStatusWidget`: Custom glass status bar with live stats (Ln/Col/Sel/Words/Encoding/EOL/Zoom/Version).
  - `GlassFindDialog`: Frameless, draggable glass find/replace dialog (regex, case, whole word).
  - `BobNppGlassWindow`: Full-featured main window with:
    - DWM glass activated in showEvent (deferred HWND).
    - Full menu parity: File/Edit/Search/View/Encoding/Language/TextFX/Macro/Run/Window/Settings/Help.
    - All TextFX operations wired with status bar feedback.
    - Glass intensity toggle (Mica/Acrylic/MicaTabbed) in Settings menu.
    - Bubble animations toggle in View menu.
    - Find/Replace: find-next, replace, replace-all, wrap-around.
    - Unsaved changes detection on tab close.
    - Multi-file open, Save All, Reload, Clone Tab.
    - HTML entity encode/decode in TextFX HTML Tidy submenu.
    - Blank operations: Trim Trailing/Leading Space, Tab→Space.
- CMakeLists.txt: Added `npp_liquid_glass` target (WIN32 subsystem) with dwmapi linkage.
- `VERSION` file at repo root (single source of truth — read at runtime by the app).
- Version propagated to both CMake targets via `file(READ VERSION)`.
- Per-monitor DPI awareness V2 enabled at startup (Windows 10 1703+ HWND-based).

## [1.0.3] - 2026-04-02
### Added
- Added `internal/kernel/fs_watcher.go` and `internal/kernel/fs_watcher_test.go` to provide a Go-native process matching `QFileSystemWatcher` functionality.
- Added implementation documentation at `docs/ai/implementation/2026-04-05-bobui-go-fs-watcher-parity.md`.
- Added an archived session handoff at `logs/handoffs/2026-04-05-bobui-go-fs-watcher-parity-session.md`.

### Changed
- Performed a **Targeted Internal Source Rename** of the `Concurrent` module in C++, replacing `QtConcurrent` with `BobUIConcurrent` and renaming `qtconcurrent_global.h` to `bobuiconcurrent_global.h`.
- Updated `src/concurrent/CMakeLists.txt` to include the new BobUI headers.
- Added **Core Class Aliases** to `src/corelib/global/bobuimacros.h`, aliasing `QObject` to `BobUI::Object`, `QString` to `BobUI::String`, and `QVariant` to `BobUI::Variant`.

### Verified
- `cmake -P cmake/tests/bobui_full_compatibility_validation.cmake` passes.
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.51] - 2026-04-05
### Added
- Comprehensive documentation overhaul (VISION.md, MEMORY.md, DEPLOY.md, ROADMAP.md, TODO.md, IDEAS.md).
- Global AI instruction files (AGENTS.md, CLAUDE.md, GEMINI.md, GPT.md, copilot-instructions.md) standardizing development workflow.
- Established autonomous session loop protocols for multi-model AI handoffs.
- Initiated deep analysis of `bobui` towards 100% Qt6 parity.
### Added
- Conducted extreme deep-dive codebase analysis mapping out OS-level capabilities.
- Documented full architectural details for JUCE, JavaFX, and Dear ImGui integration in `OS_TOOLKIT_ANALYSIS.md`.
- Updated `HANDOFF.md` with targeted instructions for the next agent cycle.

## [1.0.2] - 2026-04-02
### Added
- Created `OS_TOOLKIT_ANALYSIS.md` detailing the architectural parity with Qt6/Qt7 and the path to becoming an OS-ready toolkit.

## [1.0.1] - 2026-04-01
### Added
- Comprehensive documentation overhaul (VISION.md, MEMORY.md, DEPLOY.md, ROADMAP.md, TODO.md, IDEAS.md).
- Global AI instruction files (AGENTS.md, CLAUDE.md, GEMINI.md, GPT.md, copilot-instructions.md) standardizing development workflow.
- Established autonomous session loop protocols for multi-model AI handoffs.
- Initiated deep analysis of `bobui` towards 100% Qt6 parity.
## [1.1.29] - 2026-04-05
### Added
- Added `docs/ai/design/2026-04-05-cpp-go-side-by-side-migration-strategy.md` documenting the safe staged strategy for keeping C++ and Go buildable side by side during naming migration.
- Added `docs/ai/implementation/2026-04-05-cpp-rename-safety-rules.md` documenting explicit guardrails for future C++ rename work.
- Added an archived session handoff at `logs/handoffs/2026-04-05-cpp-side-by-side-strategy-session.md`.

### Changed
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to record compatibility-first bucketed migration as the safe path instead of a destructive global rename.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.28] - 2026-04-05
### Added
- Added `docs/ai/implementation/2026-04-05-pointer-activation-routing.md` documenting direct window activation routing into manager-owned activation state.
- Added `docs/ai/testing/2026-04-05-pointer-activation-routing-tests.md` documenting validation for pointer-style activation routing.
- Added an archived session handoff at `logs/handoffs/2026-04-05-pointer-activation-routing-session.md`.

### Changed
- Reworked `internal/ui/widgets/window.go` to expose direct activation requests through a click surface.
- Reworked `internal/ui/wm.go` so `WindowManager.Layout(...)` routes window activation requests through manager activation logic.
- Extended `internal/ui/widgets/window_test.go` and `internal/ui/wm_test.go` to validate one-shot activation requests and click-routed active-window transitions.
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the verified pointer activation routing milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.27] - 2026-04-05
### Added
- Added `docs/ai/implementation/2026-04-05-managed-window-activation.md` documenting the managed-window focus/activation baseline.
- Added `docs/ai/testing/2026-04-05-managed-window-activation-tests.md` documenting validation for managed-window activation behavior.
- Added an archived session handoff at `logs/handoffs/2026-04-05-managed-window-activation-session.md`.

### Changed
- Reworked `internal/ui/wm.go` to track an active window, promote activated windows, and choose fallback active windows when visibility changes.
- Reworked `internal/ui/widgets/window.go` to reflect active/inactive visual state.
- Extended `internal/ui/wm_test.go` to validate activation, ordering promotion, and fallback behavior.
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the verified managed-window activation milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.26] - 2026-04-05
### Added
- Added `docs/ai/implementation/2026-04-05-managed-window-manipulation.md` documenting the managed-window move/resize/close baseline.
- Added `docs/ai/testing/2026-04-05-managed-window-manipulation-tests.md` documenting validation for managed-window manipulation behavior.
- Added `internal/ui/widgets/window_test.go` with deterministic tests for window-level move/resize/close behavior.
- Added an archived session handoff at `logs/handoffs/2026-04-05-managed-window-manipulation-session.md`.

### Changed
- Reworked `internal/ui/widgets/window.go` to support close state, move/resize helpers, drag handlers, and a close button.
- Reworked `internal/ui/wm.go` to expose `MoveWindow(...)`, `ResizeWindow(...)`, and `CloseWindow(...)` and to hide closed windows.
- Extended `internal/ui/wm_test.go` to validate manager-level manipulation behavior.
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the verified managed-window manipulation milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.25] - 2026-04-05
### Added
- Added `docs/ai/implementation/2026-04-05-managed-window-interaction.md` documenting clickable tabs and tab-aware managed-window content/visibility.
- Added `docs/ai/testing/2026-04-05-managed-window-interaction-tests.md` documenting validation for managed-window interaction behavior.
- Added an archived session handoff at `logs/handoffs/2026-04-05-managed-window-interaction-session.md`.

### Changed
- Reworked `internal/ui/widgets/tabbar.go` to support real clickable tab selection.
- Reworked `internal/ui/widgets/window.go` to render richer title/body metadata and carry tab/content semantics.
- Reworked `internal/ui/wm.go` to expose active-tab and visible-window behavior.
- Reworked `internal/ui/engine.go` to seed tab-aware managed windows with meaningful content.
- Extended `internal/ui/wm_test.go` and `internal/ui/engine_test.go` to validate tab-aware runtime composition behavior.
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the verified managed-window interaction milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.24] - 2026-04-05
### Added
- Added `docs/ai/implementation/2026-04-05-window-manager-runtime-integration.md` documenting the first meaningful Go window-manager runtime integration.
- Added `docs/ai/testing/2026-04-05-window-manager-runtime-tests.md` documenting validation for the new managed-window composition path.
- Added `internal/ui/wm_test.go` with deterministic tests for `WindowManager` reset/spawn/layout behavior.
- Added an archived session handoff at `logs/handoffs/2026-04-05-window-manager-runtime-session.md`.

### Changed
- Reworked `internal/ui/engine.go` so the authenticated runtime now includes managed windows/tabs through the existing `WindowManager` path.
- Reworked `internal/ui/wm.go` to support reset and real layout return values.
- Extended `internal/ui/engine_test.go` to validate managed-window initialization in the live runtime path.
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the verified window-manager runtime milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.23] - 2026-04-05
### Added
- Added `internal/kernel/services_test.go` covering `UndoStack`, `Clipboard`, and `MergeKernel` deterministic behavior.
- Added `docs/ai/testing/2026-04-05-kernel-services-tests.md` documenting the new kernel-services test coverage.
- Added an archived session handoff at `logs/handoffs/2026-04-05-kernel-services-tests-session.md`.

### Changed
- Updated `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect completion of deterministic coverage for undo/clipboard/merge kernel services.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.22] - 2026-04-05
### Added
- Added `internal/kernel/managers_test.go` covering `InputManager`, `PermissionManager`, and `UserManager` behavior.
- Added `internal/data/data_test.go` covering `VFS`, in-memory SQLite query execution, and safe mesh-linked data-layer calls.
- Added `internal/net/mesh_node_test.go` covering `GetMeshNode()` singleton behavior and empty-peer broadcast safety.
- Added `docs/ai/testing/2026-04-05-kernel-data-net-tests.md` documenting the new kernel/data/net test coverage.
- Added an archived session handoff at `logs/handoffs/2026-04-05-kernel-data-net-tests-session.md`.

### Changed
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect completion of the first focused Go kernel/data/net test milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.21] - 2026-04-05
### Added
- Added `internal/ui/widgets/shell_test.go` with synthetic runtime tests for taskbar start-button toggling and start-menu visibility/layout behavior.
- Added `docs/ai/testing/2026-04-05-shell-runtime-tests.md` documenting the new shell runtime test coverage.
- Added an archived session handoff at `logs/handoffs/2026-04-05-shell-tests-session.md`.

### Changed
- Updated `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect completion of synthetic shell/taskbar/start-menu test coverage.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.20] - 2026-04-05
### Added
- Added `docs/ai/testing/2026-04-05-webview-navigation-history-tests.md` documenting automated WebView navigation/history coverage.
- Added an archived session handoff at `logs/handoffs/2026-04-05-webview-navigation-tests-session.md`.

### Changed
- Extended `internal/ui/widgets/webview_test.go` with automated tests for navigation/history callback behavior, back/forward state changes, and forward-history truncation.
- Updated `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect completion of automated WebView navigation/history validation.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.19] - 2026-04-05
### Added
- Added `internal/ui/engine_test.go` with automated validation for the live Gio runtime composition path.
- Added `docs/ai/testing/2026-04-05-live-gio-frame-loop-automated-tests.md` documenting the new live runtime test coverage.
- Added an archived session handoff at `logs/handoffs/2026-04-05-live-gio-tests-session.md`.

### Changed
- Updated `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect completion of automated live Gio runtime validation using synthetic frame contexts.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.18] - 2026-04-05
### Added
- Added `internal/ui/widgets/webview_test.go` with automated unit tests for WebView bridge queueing, correlation, eval handling, error propagation, and external message routing.
- Added `docs/ai/testing/2026-04-05-webview-runtime-automated-tests.md` documenting the new WebView bridge test coverage.
- Added an archived session handoff at `logs/handoffs/2026-04-05-webview-tests-session.md`.

### Changed
- Updated `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the completion of automated WebView bridge validation.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.17] - 2026-04-05
### Added
- Added `docs/ai/implementation/2026-04-05-live-gio-frame-loop.md` documenting the live Gio runtime integration milestone.
- Added `docs/ai/testing/2026-04-05-live-gio-frame-loop-validation.md` documenting validation for the live frame loop path.
- Added an archived session handoff at `logs/handoffs/2026-04-05-live-gio-frame-loop-session.md`.

### Changed
- Reworked `internal/ui/engine.go` so `Engine.Run()` now opens a real Gio window, processes frame/destroy events, and renders the existing login/demo/shell composition in a live runtime surface.
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the verified live Gio frame loop milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.16] - 2026-04-05
### Added
- Added `docs/ai/implementation/2026-04-05-scrollbar-occupancy-two-axis.md` documenting overlay/occupy placement and lightweight two-axis scroll behavior.
- Added `docs/ai/testing/2026-04-05-scrollbar-occupancy-validation.md` documenting validation for the scroll occupancy/two-axis milestone.
- Added an archived session handoff at `logs/handoffs/2026-04-05-scrollbar-occupancy-session.md`.

### Changed
- Reworked `internal/ui/widgets/scrollview.go` to support overlay vs occupy scrollbar placement, occupied-space relayout, and lightweight secondary-axis viewport behavior.
- Updated `internal/ui/widgets/demo_surface.go` to visibly exercise occupied vertical and horizontal scrollbar behavior and report live state.
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the verified scroll occupancy/two-axis milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.15] - 2026-04-05
### Added
- Added `docs/ai/implementation/2026-04-05-webview-runtime-semantics.md` documenting the executable local WebView bridge runtime milestone.
- Added `docs/ai/testing/2026-04-05-webview-runtime-validation.md` documenting validation for the upgraded WebView bridge.
- Added an archived session handoff at `logs/handoffs/2026-04-05-webview-runtime-session.md`.

### Changed
- Reworked `internal/ui/widgets/webview.go` to support queue/pump runtime behavior, eval handlers, correlated request/reply routing, and explicit external message handling.
- Updated `internal/ui/engine.go` to exercise the new WebView runtime semantics through request handlers, eval handling, and externally supplied script messages.
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the verified WebView runtime milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.14] - 2026-04-05
### Added
- Added `internal/ui/widgets/touch.go` with a lightweight `TouchArea` primitive and `SwipeDirection` model for the verified Go baseline.
- Added `docs/ai/implementation/2026-04-05-touch-swipe-primitives.md` documenting the new touch/swipe milestone.
- Added `docs/ai/testing/2026-04-05-touch-swipe-validation.md` documenting validation for the touch/swipe baseline.
- Added an archived session handoff at `logs/handoffs/2026-04-05-touch-swipe-session.md`.

### Changed
- Updated `internal/ui/widgets/demo_surface.go` to visibly exercise the new touch/swipe primitive and report the latest swipe.
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the verified touch/swipe milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.13] - 2026-04-05
### Added
- Added `docs/ai/implementation/2026-04-05-scrollbar-scrollview-runtime.md` documenting the first runtime-coupled Go scroll implementation step.
- Added `docs/ai/testing/2026-04-05-scrollbar-scrollview-validation.md` documenting validation for the new scroll behavior baseline.
- Added an archived session handoff at `logs/handoffs/2026-04-05-scrollbar-scrollview-session.md`.

### Changed
- Reworked `internal/ui/widgets/scrollbar.go` to support interactive click/drag state using Gio's scrollbar gesture machinery underneath the BobUI widget surface.
- Reworked `internal/ui/widgets/scrollview.go` to couple list position to normalized scrollbar viewport state and apply returned delta back into the list.
- Updated `internal/ui/widgets/demo_surface.go` to visibly exercise the scroll baseline with sample items and live status text.
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, and `HANDOFF.md` to reflect the verified runtime milestone.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.12] - 2026-04-04
### Added
- Added `docs/ai/design/2026-04-04-bobui-vs-btk-comparison.md`, a grounded comparison between the active Go `bobui` framework track and `BTK`.
- Added an archived session handoff at `logs/handoffs/2026-04-04-btk-comparison-session.md`.

### Changed
- Updated `ROADMAP.md`, `TODO.md`, `MEMORY.md`, `VISION.md`, `IDEAS.md`, and `HANDOFF.md` to reflect the BTK comparison findings and clarify BobUI's strategic role as an idea/incubation track for framework primitives and ownership semantics.
- Kept planning focused on verified runtime behavior, especially upcoming `ScrollBar`/`ScrollView` interaction work and future `WebView` runtime semantics.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

## [1.1.11] - 2026-04-02
### Added
- Extended the Go `WebView` baseline into a richer WebEngineQuick-style bridge contract:
  - handler registration via `RegisterHandler(...)`
  - request/reply semantics via `Request(...)`
  - structured message metadata with `id`, `channel`, `payload`, and `kind`
  - machine-readable bridge description via `BridgeContractJSON()`

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

### Changed
- Updated the Go engine baseline to exercise navigation, load, title, history, script-message, and request/reply bridge activity.
- Updated the Quick/QuickControls2/WebEngineQuick audit and planning docs to reflect the richer bridge contract.

## [1.1.10] - 2026-04-02
### Added
- Extended the lightweight Go `WebView` with a richer WebEngineQuick-style event and bridge surface:
  - `OnNavigate`
  - `OnLoad`
  - `OnTitleChanged`
  - `OnHistoryChanged`
  - `OnScriptMessage`
  - `EvalJS(...)`
  - `PostMessage(...)`
  - `BridgeContractJSON()`

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

### Changed
- Updated the Go engine baseline to initialize and log the extended WebView event surface.
- Updated parity docs and planning around JS bridge semantics and richer runtime integration.

## [1.1.9] - 2026-04-02
### Added
- Expanded the lightweight Go `WebView` baseline with a real event surface:
  - `OnNavigate`
  - `OnLoad`
  - `OnTitleChanged`
  - `OnHistoryChanged`
  - `OnScriptMessage`
- Added a compile-safe Go `DemoSurface` composition target that groups the new QuickControls2-style controls and WebView into a single runtime-oriented surface.

### Verified
- `go test ./internal/...` passes.
- `go build -buildvcs=false .` succeeds.

### Changed
- Updated `internal/ui/engine.go` to initialize the demo surface and wire baseline WebView callbacks.
- Updated planning docs to move next toward richer runtime integration and WebEngineQuick-style JS bridge semantics.
### Added
- Executed and validated the qtbase-native configure gate in a real C/C++ toolchain environment. Confirmed successful ninja compilation of Core, Network, Sql, Concurrent, DBus, and Gui modules.
- Added a consolidated `bobui_consolidated_compatibility_validation.cmake` script to verify full framework integrity.
- Bumped version to v1.1.65.

### Added
- Authored `Manual.md`, detailing the C++ assimilation architecture, specifically the `QQuickPaintedItem` rendering bridges (`BobQJuceHost`, `BobQUltimatePPHost`), event marshaling, `OmniMasterClock`, and `BobQUppComponentRegistry`.
- Updated `docs/UNIVERSAL_LLM_INSTRUCTIONS.md` to formally require all AI agents to understand and use these multi-framework bridging mechanisms.
- Bumped version to v1.1.64.

### Added
- Verified compilation status. Fixes for the core library inclusions, C++ bridges, and JUCE/Ultimate++ have been implemented and properly built via qtbase-native configuration.
- Analyzed missing feature implementations and updated ROADMAP.md, TODO.md, and IDEAS.md. The documentation accurately reflects the state of the Go UI components, the requested UI component implementations, and lists ideas for bringing BobQ to 1:1 parity with other frameworks.
- Created UNIVERSAL_LLM_INSTRUCTIONS.md, updated AGENTS.md, CLAUDE.md, GEMINI.md, GPT.md, copilot-instructions.md. Bumped VERSION.md to v1.1.62.


### Changed
- Analyzed `TODO.md` and confirmed that the Go Port for `OmniAudioGraph` was already implemented previously in `internal/audio/audio_graph.go`. Struck through the task.

### Added
- Implemented `BobQUppComponentRegistry`, a `QML_SINGLETON` factory that exposes generic Ultimate++ controls (e.g., `Upp::Button`, `Upp::ArrayCtrl`) via string names (like "Button" or "List") into dynamically instantiated `BobQUltimatePPHost` wrappers. This fulfills the interoperability goal of hot-swapping native Qt and U++ widgets directly in QML.
