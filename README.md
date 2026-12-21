> **ACTIVE — revived 2026-12-16 — Robert's call**
>
> The 2026-11-19 freeze on all three toolkit projects (bcs/BTK, bgtk/BOBGUI, bqt/BQt) is lifted. All three are active projects again; no canonical-winner condition applies. (This repo's FROZEN banner was lost in the Dec 5–8 merges and development continued to v1.2.64 on Dec 13; this note restores an explicit status line.)
>
> ---

🛠️ ALPHA SOFTWARE UNDER CONSTRUCTION — Use at your own risk. Backwards compatibility not guaranteed.

```text
╔══════════════════════════════════════════════════════════════════════════════╗
║                                                                              ║
║                     ██╗   ██╗███╗   ██╗██████╗ ███████╗██████╗              ║
║                     ██║   ██║████╗  ██║██╔══██╗██╔════╝██╔══██╗             ║
║                     ██║   ██║██╔██╗ ██║██║  ██║█████╗  ██████╔╝             ║
║                     ██║   ██║██║╚██╗██║██║  ██║██╔══╝  ██╔══██╗             ║
║                     ╚██████╔╝██║ ╚████║██████╔╝███████╗██║  ██║             ║
║                      ╚═════╝ ╚═╝  ╚═══╝╚═════╝ ╚══════╝╚═╝  ╚═╝             ║
║                                                                              ║
║                     ██████╗ ██████╗ ███╗   ██╗███████╗████████╗██████╗      ║
║                    ██╔════╝██╔═══██╗████╗  ██║██╔════╝╚══██╔══╝██╔══██╗     ║
║                    ██║     ██║   ██║██╔██╗ ██║███████╗   ██║   ██████╔╝     ║
║                    ██║     ██║   ██║██║╚██╗██║╚════██║   ██║   ██╔══██╗     ║
║                    ╚██████╗╚██████╔╝██║ ╚████║███████║   ██║   ██║  ██║     ║
║                     ╚═════╝ ╚═════╝ ╚═╝  ╚═══╝╚══════╝   ╚═╝   ╚═╝  ╚═╝     ║
║                                                                              ║
║                     █████╗ ██╗     ██████╗ ██╗  ██╗ █████╗                  ║
║                    ██╔══██╗██║     ██╔══██╗██║  ██║██╔══██╗                 ║
║                    ███████║██║     ██████╔╝███████║███████║                 ║
║                    ██╔══██║██║     ██╔═══╝ ██╔══██║██╔══██║                 ║
║                    ██║  ██║███████╗██║     ██║  ██║██║  ██║                 ║
║                    ╚═╝  ╚═╝╚══════╝╚═╝     ╚═╝  ╚═╝╚═╝  ╚═╝                 ║
║                                                                              ║
║                    ╔══════════════════════════════════════╗                  ║
║                    ║     ⚠️  ALPHA SOFTWARE  ⚠️           ║                  ║
║                    ║  EXPECT BREAKING CHANGES & BUGS     ║                  ║
║                    ║  NOT READY FOR PRODUCTION USE       ║                  ║
║                    ╚══════════════════════════════════════╝                  ║
║                                                                              ║
╚══════════════════════════════════════════════════════════════════════════════╝
```

---
[bobui](https://github.com/robertpelloni/bobui)
# BQt

# BQt

BQt (formerly BobUI) is an experimental cross-platform UI framework kernel. The repository is built on top of a **full Qt Base source tree** (that's what `src/`, `mkspecs/`, `configure`, `qmake/`, `coin/` and `QtBase.slnx` are), with two layers of original work on top of it:

1. **C++ "Omni" components** — a large set of custom widgets, layouts, rendering nodes and an audio/DSP stack (OmniButton, OmniDockArea, OmniAudioGraph, OmniSynthesizer, OmniSequencer, a JUCE host bridge — `BobQJuceHost`, …) under `BobQ/` and `OmniUI/`. `ANALYSIS.md` inventories them and tracks parity against the Go port.
2. **A Go port intended to become the primary runtime** — `main.go`, `go.mod`, and `internal/` (including `internal/ui/widgets/` and the unified event loop). Per `VISION.md`, the direction is a Go-first kernel with a unified event loop, signal/slot semantics mirroring Qt queued connections, and the `OmniAudioGraph` DSP graph, progressively replacing the C++ render bridges. JUCE and Ultimate++ are integrated as submodules (see `SUBMODULE_INVENTORY.md`).

Scope note: BQt is the framework kernel only. The OS shell that consumes it is the separate `bobfilez` project.

## Status

**Alpha, under active agent-driven development.** Last significant activity: **2026-11-12** — v1.2.52: JUCE and Ultimate++ submodules synced to upstream master, inventory updated. Recent work (Nov 9–11) has been unit-test additions for VFS, widgets, and the event loop.

`VISION.md` describes the end state — hot-swappable rendering frontends over a pure Go kernel — as a goal, not the current reality: the C++ base is still the bulk of the tree and the Go port is partial (see the parity gaps in `ANALYSIS.md`).

## Building

The C++ tree is Qt Base, so it builds like Qt:

```bash
./configure   # or configure.bat on Windows
cmake --build .
```

The Go port builds independently from the repo root:

```bash
go build ./...
```

Neither path is packaged or released; expect a very large tree (~317 MB) with build artifacts, submodule checkouts, and agent session files mixed in.

## Note on Scope

BQt is the **framework kernel**, it is *not* a full OS shell. The OS shell capabilities are the separate scope of the `bobfilez` project.

## Go Port State

The Go port of BQt represents the primary runtime kernel, featuring:

* **Unified Event Loop**: A central message queue (`internal/ui/event_loop.go`) that synchronizes and orchestrates tasks across sub-frameworks (e.g., GTK, JUCE, and U++).
* **Native Signal/Slot System**: Executes slots asynchronously via goroutines to mirror Qt's queued connections, ensuring the event loop is never blocked.
* **Audio Graph (`OmniAudioGraph`)**: Native Go parallel DSP processing simulating the JUCE `DeviceManager`. Includes nodes like `OmniGain` and `OmniSynthesizer` with 1:1 cross-language feature parity.

## Submodules

BQt incorporates powerful existing engines:

* **JUCE**: Handled via `BobQJuceHost` and mapped into the Go `AudioGraph`.
* **Ultimate++ (U++)**: Bridged through `BobQUppComponentRegistry` and `BobQUltimatePPHost`.

## Split-off projects (2026-12-16)

Under Robert's split-by-idea direction (generic, standalone,
minimal-assumption subprojects), these idea-groups were split out of
BQt into their own repositories. The code remains in this tree too;
the new homes are where those ideas develop from here.

- **OmniAudio** — https://github.com/robertpelloni/omniaudio —
  `internal/audio` (plus the signal/event-loop primitives it used
  from `internal/ui`, now its own `signal/` package there).
- **OmniMesh** — https://github.com/robertpelloni/omnimesh —
  `internal/net`, standalone-generic by decision (not merged into
  any app-shaped project).
- **bobsgame-native-bridge** —
  https://github.com/robertpelloni/bobsgame-native-bridge — the
  OmniBobGame protocol/session/client work (v1.2.61–v1.2.64), now
  with the bob's game family.

What stays: BQt's Go runtime is the retained Go toolkit core. Its
data layer (`internal/data`) answers to BobCore (bobfilez's
fo_core/fo_c_api) per the Dec 16 seam agreement with the
explorer/OS lane — no fourth data core. bobfilez's consumption of
BQt is formally cut (bobfilez runs stock Qt 6; the vendored
libs/bobui pin retires on that lane's next build touch).
