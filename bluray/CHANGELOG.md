# Fork changes

[Русский](CHANGELOG.ru.md) · [Versioning and releases](docs/RELEASING.md)

This is the history of MPC-HC Blu-ray additions to the official player.
For changes in the base player, see the [official MPC-HC 2.8.2 notes](https://github.com/clsid2/mpc-hc/releases/tag/2.8.2).
Entries become dated version sections when a release is published.

## Unreleased · 2.8.2-bluray.2

- When Windows temporarily returns error 87 while checking a Blu-ray disc after
  an ISO switch, MPC-HC reopens the index and checks the disc identity again.
  A confirmed removal or replacement still ends playback.

- Fixed a failure to return to the menu on UHD BD-J discs whose application
  queries the video dimensions while stopping the film.

- With madVR and active D3D11 Native decoding, Blu-ray menus can switch
  playlists in the existing graph. If the connected tracks or the first new
  video frame are incompatible, the player reopens the target playlist at
  its authored position and keeps the selected decoder setting.

- HEVC Blu-ray playlists can open faster. For a progressive single-layer
  Main or Main 10 stream that starts with a single-slice IDR picture, LAV can
  read the format from the headers and skip reconstructing that picture on
  the CPU during stream detection. Playback uses the selected video decoder.

- Blu-ray playlists open faster when subtitle graphics appear late or the final
  access point is expensive to seek to. LAV uses the authored playlist duration
  and can start as soon as the required stream headers are available.

- Selecting madVR in Output settings now preserves an existing LAV D3D11 Native
  selection, including when VSFilter is selected.

## 2.8.2-bluray.1 — 2026-09-29

[First prerelease](https://github.com/ttonych/mpc-hc_bluray/releases/tag/2.8.2-bluray.1), based on MPC-HC 2.8.2.
The exact archive and checks are in [Validation](docs/VALIDATION.md).

### Added

- Mandatory portable settings and EN/RU first-run registry/INI import, with
  HLSL subfolder copying and unchanged sources. History/playlists and BD-J saves
  are excluded; a write failure never selects the installed player profile.
- Offline EN/RU HTML guides in the ZIP, with embedded styles and checked links.

- Experimental HDMV/BD-J navigation, keyboard and authored mouse input, madVR
  menu graphics and a separate menu audio graph.
- Standard top/popup menu commands (Alt+T/Alt+R), disc captions and chapter
  markers that hide in menus and return during film playback.
- Normal disc/folder opening with a main-movie/menu preference. The first-run wizard
  selects Disc menu; the temporary separate menu-opening command was removed.
- Read-only Windows ISO opening, including drag-and-drop. Player-owned mounts
  survive graph changes and release on close; external mounts are preserved
  and mounting errors are reported.
- Native English/Russian Blu-ray settings for region/languages, Java and
  separate BD-J save/cache paths, with validated Apply and safe Cancel.
- Compatibility settings with 14 libbluray preferences, descriptions, presets
  and draft-only defaults.
- Disc-data catalogue with search, aliases, folder access and per-disc reset
  that retains previous saves/cache.
- JVM architecture validation and bounded, cancellable Java startup diagnostics
  in a separate process.

- Fork version in About, EXE ProductVersion and the empty window caption, from
  one header shared with packaging. About also identifies the source revision.
- Update checks for this fork's published GitHub releases, including prereleases,
  with numeric comparison, a normal empty-release result and release-page links.

### Fixed

- HDMV menu colours on HDR/BT.2020 clips now use the appropriate palette matrix
  and the existing PQ-to-sRGB madVR OSD conversion. Regional palette changes,
  alpha and static graphics survive HDR/SDR clip transitions.

- Blu-ray read failures in LAV: retry a transient error once at the same byte
  position; report persistent failure instead of successful movie completion.
  MPC-HC closes the failed Blu-ray graph with an EN/RU message. Tests check
  exact packet content/timestamps at a clip boundary and explicit restart.
- Upstream revision calculation ignores fork and unrelated tags; package checks
  reject stale EXE/ProductVersion and mismatched Russian resource versions.
- Standard Blu-ray menu command availability and routing, respecting disc restrictions.
- LAV navigation timestamps preserve authored sparse-frame gaps; isolated MPEG-2
  still repetition and sequence-end handling fix the observed black startup warning.
  Ordinary playback retains its prior discontinuity policy.
- Native fullscreen controls remain reachable when Blu-ray handles mouse movement.
- Explicit 32-bit compatibility masks, including 0xFFFFFFFF, survive restart and
  remain distinct from automatic values across translations.
- The inactive process-query hook body updates only the PEB debug byte, validates
  results/buffers and handles the full debug-port value. Hook installation remains
  disabled by `#if 0`; this is defensive source maintenance, not a demonstrated
  runtime crash fix.
- Corrupted Russian navigation text in the English README; fast checks now reject
  invalid UTF-8 and missing/corrupted paired-language links.

### Components, build and documentation

- Preserve official MPC-HC 2.8.2 history and LAV pins.
- Integrate libbluray 1.5.0 native/Java patches for menu mouse pages, seek marks
  and HAVi toggle behavior; record source hashes, provenance and component tests.
- Maintain the LAV PID/PlayItem/timestamp/still adapter separately from LAV's
  internal libbluray. Pin Temurin 21.0.12.1+1 x64 for current build/runtime checks.
- Add x64/EN/RU build scripts, actual-JAR and native regressions, publication/
  history/author checks, fast PR checks and manual cloud candidate builds.
- Package an explicit runtime/license/document file list with a clean portable INI.
  Java and madVR stay external; D3D11 fullscreen windowed is the primary madVR mode.
- Expand paired setup, Java, saves, troubleshooting, contribution and release
  guides; document the upstream-base/fork-release numbering scheme.

### Known limitations

- This remains experimental. The current cloud candidate has bounded HDMV/BD-J
  checks; wider disc, Java/saves and mouse-capable-menu coverage are incomplete.
- The MSVC LAV configuration differs from the standard GCC build; full codec/audio
  parity, HDR accuracy, MVC/stereo and DVD ISO support are unqualified.
- See [Validation](docs/VALIDATION.md) for the distinction between component
  tests, local playback, user reports and checks of the exact cloud ZIP.
