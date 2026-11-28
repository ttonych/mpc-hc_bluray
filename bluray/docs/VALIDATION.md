# Validation record

[Русский](VALIDATION.ru.md) · [Roadmap](ROADMAP.md)

## ISO media monitor candidate for 2.8.2-bluray.2 (2026-11-28)

The x64 ZIP from the draft matched the Actions artifact and its manifest.
Source commit `f79195b7fbfa`, ZIP SHA-256 `3bbed4ee93ed948c721b18868842e3d7fb1db89259cf3d6cb7cc4bcffb7a1d17`.
[Build](https://github.com/ttonych/mpc-hc_bluray/actions/runs/46132107852)

- Baby Boom → Casino Royale on the same drive letter passed four times in one player process and four times with a new process for the second disc. In the full playback test the HDMV and BD-J menus and feature films opened. MPC-HC reported D3D11 Native during both films with madVR 210.
- On the candidate ZIP, an independent Windows reader sampled the disc index during 5 transitions and observed no error 87. During a separate local-build rehearsal the reader saw three consecutive error-87 samples, then read the index and both BDJO copies successfully while playback continued. The component regression exercises the monitor itself, including temporary and persistent error 87, disc replacement, explicit removal and other errors.
- One Night Only completed three menu → film → menu cycles. The ten-clip format test, an ordinary H.264 MKV, clean EN/RU setup, settings import, HEVC and late-PGS probes, and tests on the packaged BD-J JAR passed.

One additional run stopped before the disc switch when the decoder tooltip lost focus. The full case passed on rerun. The recovery applies to the player’s disc identity check. The original first-read failure of the Casino Royale BDJO file remains a separate observation on the preceding candidate.

## Release candidate 2.8.2-bluray.2 (2026-11-28)

The ZIP downloaded from the GitHub draft matched the Actions artifact byte for
byte. Verification covered all 106 files listed in the manifest, a clean portable
profile, and the EXE product version. The source commit is `46fda2e0d5e2`.
ZIP SHA-256 is `76cec7866908504913d0c490be3d4ef997b5f8b193f328456175f24132a99148`.
[Candidate build](https://github.com/ttonych/mpc-hc_bluray/actions/runs/46127839498)

| Check on the downloaded package | Observed result |
|---|---|
| One Night Only, UHD BD-J | Three menu → film → menu cycles. Each return rebuilt the graph, restored the selection highlight and accepted navigation. MPC-HC reported D3D11 Native in the film and menu. In three runs, the menu title and buttons appeared 2.26, 2.19 and 2.30 s after the Top Menu command. |
| One Night Only, audio and portable storage | The menu produced a nonzero signal in the player’s audio session. After reopening the same portable profile, the BD-J application found its saved disc data. The player’s track list confirmed selection of Spanish E-AC3 and English PGS in the film. |
| Baby Boom, HDMV | A mouse click opened scene selection and another started the selected chapter. Next chapter, popup and return to the menu worked. The player released its ISO mount on close. |
| Format and track changes | All ten clips in the authored test sequence showed their expected colors. Five compatible changes delivered a native frame in the existing graph. Changing the number of connected audio streams and trying unsupported AVC High 10 exercised the rebuild path. The following supported clip played. |
| Output settings | Switching from EVR Custom Presenter to madVR preserved the selected D3D11 decoder and native adapter setting with both the internal subtitle renderer and VSFilter selected. |
| Components from the ZIP | The HEVC probe skipped pixel reconstruction on the single-slice SDR and HDR10 samples. Multi-slice playback and the regular decoding results matched the controls. With PGS delayed by eight seconds, opening read 131,072 bytes versus 1,835,008 with the subtitle size probe enabled. The packaged JAR passed the UHD size and HAVi tests. |
| Portable and ordinary playback | Clean first run, English and Russian setup, isolated settings import and restart passed. An ordinary H.264 MKV showed successive video frames through madVR. |

Casino Royale encountered a read error on `65535.bdjo` on the first direct
ISO open. Reopening the same ISO in a fresh portable test session displayed
its authored MPEG-2 startup notice. The cause of the first read failure was
undetermined. Playback checks used madVR 210 on an RTX 4060 and external
Temurin 21.0.12.1+1 for BD-J. Timings measure the visible menu on this system.

## UHD BD-J video size and menu return

The JAR from the x64 ZIP built at `8844c486d77f` returned 3840×2160
for video format 0x08, 1920×1080 for 0x04 and null for an unknown format.
The previous JAR failed the UHD assertion. The HAVi regression also passed
against the packaged JAR. ZIP SHA-256 was
`5a9520d6716c4210aa6f23772d765f63a036a448da3f8a433970cc2aba84dc8b`.
[Cloud build](https://github.com/ttonych/mpc-hc_bluray/actions/runs/44243663676)

On one UHD BD-J disc, a clean portable copy from that ZIP completed three
menu → film → menu cycles with madVR 210. The menu responded to an arrow key
after each return, including after a change of audio language and chapter.
The graph reopened on all three returns. MPC-HC reported D3D11 Native in
the film and in the restored menu. The median time from the menu command to
visible menu title and buttons was 2.20 seconds across the three runs.

## HEVC header probing on a UHD menu

On one HDMV disc the first HEVC menu packet was 1,633,861 bytes. The parser
had identified 3840×2160 10-bit 4:2:0, while the temporary software decoder
still had an unspecified pixel format. Processing that packet took a median
of 202.4 ms in four baseline runs and 1.5 ms in five header-only runs.

In four player sessions (baseline, candidate, candidate, baseline), each build
completed eight direct menu → film → menu cycles with madVR 210 and D3D11
Native. The first selection in each session went through an additional disc
clip and was excluded. Median source creation and loading fell from 235 to
23 ms for the menu and from 35 to 8 ms for the film. From the end of graph
close to the first positive madVR drawn-frame count, the pooled menu median
fell from 1,379 to 1,139 ms. This counter is sampled. The film's end-to-end
timing varied between sessions. The portable player also played an ordinary
H.264 file and returned from the feature to the disc menu.

The first decoded menu and film pictures, stream formats, chapter marks and
sampled audio and subtitle packets matched the baseline. The
[HEVC regression](../tools/test-lav-hevc-probe.py) compares generated SDR and
HDR10 inputs, including cropped size, sample aspect ratio, colour parameters,
decoded pixels and HDR metadata. A two-slice picture exercises full decoding
during probe. The test requires x64 MSVC, the built LAV FFmpeg and an ffmpeg
executable with libx265.

## Local LAV playlist opening checks

Five HDMV menu → film → top menu cycles on a UHD disc used madVR 210 and
reported D3D11 Native in both builds. Across the four direct replays, median
source creation and loading took 215 and 32 ms for the film, and 280 and
226 ms for the menu. The initial Play included an additional authored clip.
Stream formats, duration and all 17 chapter positions matched. The first 12
packets of each audio track and PGS matched in payload and timestamp after
seeking to 600 seconds. Ordinary H.264 MKV playback was also checked.

The [PGS regression](../tools/test-lav-pgs-probe.py) generates M2TS inputs
with early and delayed PGS and checks initial read volume, packet delivery,
timestamps and payloads against the built DLLs. It requires x64 MSVC, a built
LAV FFmpeg and an ffmpeg executable for fixture generation.

## First prerelease: 2.8.2-bluray.1

[Published on 2026-09-29](https://github.com/ttonych/mpc-hc_bluray/releases/tag/2.8.2-bluray.1).
[Cloud build 36602619838](https://github.com/ttonych/mpc-hc_bluray/actions/runs/36602619838)
built commit `b8695cf132ee649219c337e81582332c9614365a` after
[PR #11](https://github.com/ttonych/mpc-hc_bluray/pull/11), including the HDMV HDR fix.
Player, RU resources, component tests and tests of the built Java JAR passed.

ZIP: `mpc-hc_bluray-2.8.2-bluray.1-b8695cf132ee-x64.zip`.
SHA-256: `553bcb7148b220d72d1180c25ae033836ab4038068b8b333a601757753d2c0b4`.
All **101 payload hashes**, CRC/membership, clean profile seed, **20 HTML pages**,
local links and the LAV v4 manifest passed. Product version is `2.8.2-bluray.1`;
file version is `2.8.2.26 (b8695cf13) (main)`.

The following observations use a separate portable copy of this exact ZIP in
a local desktop session on 2026-09-29. They are agent checks, not new user reports.

| Exact-ZIP check | Result |
| --- | --- |
| Portable setup/import | Actual packaged seed, EN/RU cancellation/defaults/restart and native synthetic INI/shader import pass. Source bytes and installed HC registry remain unchanged; write and association guards pass. |
| HDR HDMV | Streets of Fire UHD: bright white/yellow menu graphics, selection highlights, chapter page, film, Alt+R popup and Alt+T return observed. This checks bitmap menu conversion, not HDR video accuracy. |
| SDR HDMV | Baby Boom: direct ISO opening, menu, film, top return, mouse selection of scenes and chapter activation pass. Chapter markers appear in film and disappear in the menu. |
| Initial still and BD-J | Casino Royale: the MPEG-2 startup notice is visible at sampled seconds 1, 4 and 6. BD-J menu, film, popup and top return pass. |
| UHD BD-J | A Knight's Tale: version selection, main menu, film, popup and top return pass using an externally mounted drive. TrueHD to DTS-HD changes the checked stream and native status; English PGS subtitles are visible. Chapter commands move to authored positions, including approximately 06:19 and 14:25. |
| BD-J restart | Restart in English shows the authored Resume Playback prompt; Yes resumes visible film from about 24:17 using only newly created private disc data. |
| Renderer and modules | Navigation/LAV module hashes match the ZIP. External madVR matches beta 210 below; external Temurin 21.0.12.1+1 x64 JVM is loaded. OSD confirms D3D11 fullscreen windowed for HDR HDMV and BD-J; shared renderer configuration is unchanged. |
| Read failures/recovery | All six injected LAV cases pass; transient retry and same-graph recovery match 576 baseline samples/timestamps, permanent errors produce bounded EC_ERRORABORT. HC displays the localized error in EN/RU; unlocking and reopening restores visible MPEG-2 video. |
| Multi-part reads | Both packaged libbluray DLLs pass four synthetic 12,288-byte clips, 13 request sizes and 49,993 calls each, with exact bytes/EOF and intact guards. The donor's original crash disc was not replayed on HC. |
| Ordinary files | Packaged filters decode H.264, HEVC Main10, AV1 and MPEG-2 to EOS through Null Renderer. H.264 is also visibly rendered through madVR after disc playback. |

All own test windows and owned mounts were closed; the pre-existing user mount
was preserved. ZIP, pristine extraction and packaged payload files remained
unchanged. The release publishes those same bytes; anonymous ZIP/checksum
downloads match and the release tag resolves to the built commit above.

Positive mouse-capable BD-J coverage, broader Java/saves/disc compatibility,
long OS/network timeouts, BD-Live/PiP, full MVC/stereo and HDR video accuracy
remain unqualified. The storage-specific native ISO attachment result is
excluded from player defects. Earlier Sony-intro observations below belong to
their own candidates; that intro was not sampled in this run.

## Earlier local checks

This historical section records local development results from 2026-09-22. Earlier cloud
candidates are covered below. Dependency revisions are in [sources.json](../sources.json).
Compilation, automated checks, agent observations and user reports are distinct.

| Scope | Evidence | Result |
| --- | --- | --- |
| ISO lifecycle | Native ownership/routing tests; agent runtime | Baby Boom to Casino Royale in one instance updates the caption and detaches the first image; ISO to an ordinary file releases the mount. Close/reopen passes. |
| ISO drag and drop | User report | Menu opens after the ISO routing fix. |
| ISO main-movie preference | Isolated INI and live native control state | Direct opening loads the 1:50:18 movie, chapter 1 of 25; this run has no usable video capture. The menu path was visually checked separately. |
| Exact renderer | Loaded module hash versus official archive | madVR 210 x64 confirmed; the PE version alone still reads 0.92.17.0. |
| Primary fullscreen mode | Agent observation | D3D11 fullscreen windowed; native controls appear at the bottom edge and chapters follow menu/film/return state. |
| Additional exclusive-mode check | Agent observation | D3D11 exclusive menu, film, renderer seek bar, seek to about 26 minutes and Alt+T return pass. The temporary setting was restored. This is not the recommended or default mode. |
| Ordinary files with custom LAV | Agent video observation and Null Renderer EOS test | Synthetic H.264, HEVC Main10, AV1 and MPEG-2 MKV fixtures render; software decode completes for all four. This is not exhaustive codec, audio or HDR validation. |
| Startup still | Agent observation and LAV regressions | Casino Royale Warning is visible after isolated MPEG-2 still handling was adapted. |
| BD-J | Earlier bounded agent checks | One disc: menu/film/return, copied-data reset/reopen, audio/subtitles and chapters. Full matrix remains open. |
| HDMV input | User report | Keyboard and mouse on White Sun of the Desert are provisionally accepted. |
| Sony intro | User report outside RDP | No current problem; an earlier intermittent black image has no established cause or dedicated fix. |

The authored A Knight's Tale menu tested here does not support mouse input,
according to the user. It cannot establish positive BD-J mouse compatibility.
The renderer's own exclusive seek bar does not establish chapter-marker drawing
in MPC-HC's native/OSD bars; those are separate paths.

Renderer reference: [official beta 210 archive](https://madshi.net/madVRhdrMeasure210.zip).
Archive SHA-256:
`2d714db856b8012a6676d809c59689f2f8752d2c2afeb7cb3f42137cf818276a`.
Loaded `madVR64.ax` and archive member SHA-256:
`c4093c6dfc2f549fab5f08bc940587c6fcb35195f8a589b1130d58bf5e4460e4`.
Neither renderer binaries nor screenshots/disc content are included in this repo.

Before release, repeat HDMV/BD-J, clean portable profile, EN/RU, menu/film/return,
tracks, chapters, warnings/stills and ordinary files using the exact cloud ZIP.
Record its source commit and SHA-256. Broader BD-J mouse/lifecycle coverage,
DVD ISO playback, HDR accuracy and MVC/stereo output remain unqualified.

## Earlier cloud candidate: LAV v4

[Manual build 35828150183](https://github.com/ttonych/mpc-hc_bluray/actions/runs/35828150183)
passed on 2026-09-23 from commit `c4d242333bed24cc48a23ab46650b597690f5637`
after [PR #8](https://github.com/ttonych/mpc-hc_bluray/pull/8). The cloud runner
built the player, LAV v4, native/Java runtime and RU resources; component and
built-JAR checks, including patch application and the HC error handler, passed.

ZIP: `mpc-hc_bluray-2.8.2-bluray.1-c4d242333bed-x64.zip`.
SHA-256: `7706ad819ed43e8d73b15b8b7efb6a5539d642b4acd48d48399c00f7b677cf95`.
All **101 payload hashes**, CRC, exact membership, the clean profile seed,
**20 HTML pages**, local links and the LAV v4 build/patch manifest passed.
The EXE reports `2.8.2-bluray.1`, file version `2.8.2.20 (c4d242333) (main)`.

| Exact-ZIP check | Result |
| --- | --- |
| Actual packaged LAV, injected read failures | All six cases pass: baseline, one failure within a clip, one at the boundary, persistent failure at both positions, standalone M2TS. Transient retry and same-graph recovery match all 576 baseline samples. Persistent errors produce EC_ERRORABORT with bounded attempts. |
| Ordinary decoding | Packaged LAV decodes synthetic H.264, HEVC Main10, AV1 and MPEG-2 to EOS through Null Renderer. |
| Portable first start | Packaged seed, EN/RU wizard, cancellation, defaults and restart pass; installed HC registry unchanged. |
| HC read error EN/RU | Locking the second synthetic clip closes the graph and shows the localized error. After unlocking, reopening restores visible MPEG-2 video through madVR in both languages. Native control state, the earlier GDI message checks and local-desktop video captures were inspected. |
| Loaded binaries | Loaded navigation and LAV DLLs match the ZIP. External madVR matches the beta 210 hash above; the external JVM is loaded for BD-J. |
| Manual import and guards | The native file picker selects a synthetic INI; settings and a shader are copied, source bytes and the installed HC registry remain unchanged. Read-only profile and association-write guards pass. |
| HDMV | Baby Boom: menu, Enter to film, Alt+T return, mouse selection of the scene menu and a chapter. Chapter marks are visible in film and absent in the menu. |
| Casino Royale | The initial MPEG-2 player-update notice is visible throughout sampled frames. Menu, film, Alt+R popup and Alt+T return are visible. This checks that notice, not every authored still. |
| BD-J | A Knight's Tale UHD: Sony intro, version selection, main menu, film, Alt+R popup and Alt+T return. Playback uses an externally mounted drive. |
| BD-J tracks and chapters | TrueHD to DTS-HD selection changes the checked stream and native status; English subtitles are visible. Next/previous chapter commands move between about 06:19 and 14:26. Chapter marks follow film/menu state. |
| BD-J restart | After closing/restarting the player in English, the authored Resume Playback prompt appears; Yes resumes visible film at about 06:50 using only newly created private disc data. |
| Fullscreen | The madVR OSD shows D3D11 fullscreen windowed for both HDMV film and the UHD BD-J menu. Shared renderer settings were not changed. |
| Ordinary video | The synthetic H.264 file renders through madVR after disc playback. Software decode of all four codecs is recorded above. |

The initial RDP session deferred video checks. They were completed later on
2026-09-23 in a confirmed local desktop session, using a separate portable copy
of this same ZIP. The observations above belong to this candidate; the earlier
candidate's results remain separate. ZIP, pristine extraction and packaged
payload files are unchanged; only private profile/test data were added or updated.
All test players are closed, native image mounts are gone and the test-owned
external mount was released. The storage-specific ISO issue was not investigated.

The deferred desktop checks are complete within the stated scope. Positive BD-J
mouse coverage, broader Java/saves/disc coverage and long OS/network timeouts
remain open. This candidate was not published; the first release above supersedes it.

## Earlier portable cloud candidate

The read-error fix described in the final section was added after this candidate;
this candidate still contains LAV adapter v3.

[Manual build 35797167081](https://github.com/ttonych/mpc-hc_bluray/actions/runs/35797167081)
passed on 2026-09-22 UTC from commit
`19dfdc8b307fbc04768ce60d14e1b13b3afee9e8` after
[PR #5](https://github.com/ttonych/mpc-hc_bluray/pull/5). Player, custom LAV, RU
resources, component and actual-JAR HAVi checks passed on the cloud runner.
Runtime checks completed on 2026-09-23 UTC using a separate copy of this ZIP.

Artifact: `mpc-hc-bluray-candidate-x64`.
ZIP: `mpc-hc_bluray-2.8.2-bluray.1-19dfdc8b307f-x64.zip`.
SHA-256: `9dc27852b30f95c4245b656b0d392b9036ca7395864853bd85762a49031adbef`.
CRC, exact membership, all **100 payload hashes**, the clean profile seed and
local Markdown/HTML links and anchors passed. The package contains **20 HTML
pages**. The ZIP and all original extracted files were unchanged after testing.

| Cloud ZIP check | Agent result |
| --- | --- |
| First launch EN/RU | Actual packaged seed, both wizard languages, cancellation, defaults and restart passed. Installed MPC-HC registry was unchanged. |
| Manual import and guards | Synthetic INI was selected through the native file dialog; settings and a shader were imported, source bytes preserved. Read-only profile and association-write guards passed. |
| Runtime identity | Loaded LAV/navigation DLLs matched the packaged files. External madVR matched beta 210 above; external Temurin 21.0.12.1+1 x64 loaded for BD-J. |
| Fullscreen | madVR OSD showed D3D11 fullscreen windowed. The shared exclusive setting remained disabled. |
| BD-J | A Knight's Tale UHD: version selection, main menu, film, Alt+R popup and Alt+T return were visible. |
| BD-J tracks and chapters | TrueHD to DTS-HD selection changed native stream status; selected English subtitles were visible. Next/previous chapter commands changed position. Chapter marks appeared for film and were absent in the top menu. |
| BD-J close/reopen | The authored Resume Playback prompt appeared and resumed the film from newly created private disc data. No original saves were used. |
| HDMV | Baby Boom native ISO: menu, Enter to visible film and Alt+T return. Chapter marks followed film/menu state. |
| Startup still | Casino Royale's initial player-update notice was visible, including while paused. This does not qualify every warning or still. |
| ISO lifecycle | Captions changed on replacement; player-owned native mounts were released on replacement/file opening. The external BD-J mount was retained until explicitly released after testing. |
| Ordinary files | H.264 video was visible through madVR; H.264, HEVC Main10, AV1 and MPEG-2 decoded to EOS through the packaged LAV and Null Renderer. |

In this test, native Windows attachment of the A Knight's Tale ISO returned
error **2**. On 2026-09-23 the user identified this as a property of the ISO's
storage setup and asked to exclude it from player defect investigation. It is
not an open MPC-HC defect or release blocker. Existing WinCDEmu attached it; the checks above
opened the mounted drive's `BDMV/index.bdmv`. They validate BD-J playback from
that drive, not direct native ISO attachment or automatic third-party mounting.
See the [opening guide](USAGE.md#opening-a-disc-or-iso).

The earlier user-confirmed ISO drag gesture was not repeated for this exact ZIP.
A mouse-capable BD-J menu, broader discs/Java/saves lifecycle, decoder/audio
coverage, DVD ISO, HDR accuracy and MVC/stereo remain unqualified. This is an
experimental candidate that was not published. Test players and owned mounts
were closed; shared renderer settings and original profiles were not changed.
Later documentation updates leave this candidate's source commit and bytes fixed.

## First cloud candidate (historical)

[Manual build 35781918063](https://github.com/ttonych/mpc-hc_bluray/actions/runs/35781918063)
passed on 2026-09-22 UTC, from commit
`8183fe6579c113bebe1ab4b2818807c41400de16`. Player, custom LAV, RU resources,
component checks and actual-JAR HAVi checks passed on the cloud runner.

Artifact: `mpc-hc-bluray-candidate-x64`.
ZIP: `mpc-hc_bluray-2.8.2-bluray.1-8183fe6579c1-x64.zip`.
SHA-256: `dee5f9188d227b4dacfe2b20ae09a2f7ccf5ef29e211fe67b1c6f8ca5ee7eefc`.
The downloaded ZIP passed CRC, exact membership, all 76 payload hashes and clean
profile checks. The ZIP and original extraction were preserved; runtime used a
separate copy, a fresh portable profile and external madVR/Java.

| Cloud ZIP check | Agent result |
| --- | --- |
| Loaded components | LAV and navigation DLLs came from the cloud package; loaded madVR matched the beta 210 hash above. |
| HDMV | Baby Boom menu, Enter to film and Alt+T return were visible. |
| Fullscreen | madVR OSD confirmed D3D11 fullscreen windowed. Exclusive remained disabled. |
| Main-movie preference | Baby Boom opened directly into the 1:50:18 film; video and chapter markers were visible in the English player. |
| ISO replacement and close | Caption changed on replacement; owned mounts were released on replacement/close. |
| Startup still | Casino Royale's initial player-update notice was visible. This observation is limited to that notice. |
| Ordinary files | H.264 video was visible with madVR; H.264, HEVC Main10, AV1 and MPEG-2 decoded to EOS through the packaged LAV and Null Renderer. |
| EN/RU | Both Blu-ray settings pages were visually checked. |
| BD-J | Not completed: the current A Knight's Tale ISO was readable, but both the player and Windows Mount-DiskImage failed to attach it with Windows error 2. No BD-J runtime pass is claimed for this ZIP. |

A local test helper initially introduced malformed line endings while changing
the test INI. That caused a startup exception in the subtitle-dialog settings
parser. Correcting the helper/profile and repeating startup/main-movie playback
passed; the cloud archive was unchanged.

That candidate was not published as a Release. Its BD-J check remained incomplete;
subsequent checks above apply to the newer ZIP, not retrospectively to this one.

## Local read-failure checks, 2026-09-23

LAV adapter **hc-menu-bridge-v4** and HC's graph-event handler pass locally.
The earlier `19dfdc8b307f` cloud ZIP remains unchanged and contains v3.
The current v4 cloud candidate is recorded separately above.

- A generated 24-second MPLS has two distinct MPEG-2 clips with different source
  timestamps. Actual LAV DLLs feed a memory sink. Process-local ReadFile injection
  compares sizes, payload hashes and timestamps for all 576 compressed samples.
- One CRC failure inside clip 1 or at the start of clip 2 retries at the same
  position and matches every baseline sample. v3 negative controls lose/truncate
  samples or shift time. The failure-free baseline is unchanged.
- Persistent failure produces EC_ERRORABORT instead of EC_COMPLETE. Each logical
  read retries once; two buffered calls produce four failed OS reads here. Stop
  returns promptly. Removing the fault and seeking to zero in the same graph
  restores all 576 baseline samples. Standalone M2TS delivers 288 samples.
- Separate actual-LAV software decode to Null Renderer completes for synthetic
  H.264, HEVC Main10, AV1 and MPEG-2 MKV.
- Native HC EN/RU checks lock the second synthetic clip with LockFileEx. HC
  closes the graph and displays its localized error. Unlocking/reopening restores
  visible playback with madVR 210, verified by its loaded module hash. These are
  agent observations. x64/RU builds and existing LAV timing/still tests pass.
- Tests cover the actual HC error-handler branch (including a failing old-code
  control), clean patch application, v3 upgrade, idempotence and edited-input refusal.

The compressed-sample probe does not itself decode video or qualify disc menus.
Injected failures return immediately: bounded retry is not a timeout on a blocked
Windows call. Network reconnection, invalid handles and damaged sectors are
outside these checks. These local results do not qualify the separate cloud ZIP.
User discs, mounts, profiles and global
renderer settings were unchanged. The storage-specific ISO issue stays excluded.

## Retaining madVR during playlist changes

A local Release x64 build was exercised on an HDMV UHD disc with madVR 210,
an RTX 4060 and a portable D3D11 Native profile. Three menu → feature → menu
cycles showed the feature after seeking and the authored menu background and
buttons after returning. A trailer with a different pin layout went through
the normal file-open path. Compatible transitions confirmed delivery of a new
native sample. The saved decoder setting was still D3D11 after exit.

A separate authored test sequence played ten clips. Screenshots matched their
expected colours across AVC/HEVC, 720p/1080p, SDR/HDR and the addition/removal
of audio. An unsupported AVC High 10 stream triggered a late rebuild and
played through the normal graph. The subsequent supported clip played too.
Component tests exercise a flush during D3D11 surface starvation, including
a concurrent surface release, and reject software delivery when native output
is required. Ordinary MKV software decode reaches EOS in the Null Renderer.
