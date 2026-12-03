# PS5 debug package import

This community fork can import readable PS5 debug **FIH** packages through the
external [Alembic CLI](https://github.com/fthdgn-gh/Alembic/releases), then launch
the extracted game using KytyPS5's existing dump support. The package remains on
disk. There is no direct PKG mount, so extraction requires space for the complete
uncompressed game as well as the original package.

## Downloads and verification

Get the Windows or Linux ZIP from the
[preview release](https://github.com/Sky420High559/KytyPS5/releases/tag/KytyPS5-2026-12-03-pkg-import-preview).
Use the accompanying `SHA256SUMS.txt` to verify your download. On Windows:

```powershell
Get-FileHash .\KytyPS5-2026-12-03-pkg-import-preview-Windows-x64.zip -Algorithm SHA256
```

Extract the whole ZIP into a new folder. Keep the libraries, plugins, assets and
tools together. Linux artifacts are distributed as ZIP files and need executable
permissions restored after extraction:

```sh
chmod +x kyty_launcher kyty_emulator kyty_updater
```

No macOS preview binary is provided because that CI job was canceled. The Windows
and Linux build/test jobs succeeded. The binaries come from the PR CI run for
feature commit `05d5b550`; the Windows executable embeds PR merge revision
`3ab7967`. Subsequent release commits merge that feature and update documentation
without changing the emulator/importer code.

## Windows setup

In the extracted release folder, run:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Setup-PkgExtractor.ps1
```

This downloads Alembic v0.7.2 from its official GitHub release and verifies the
Windows ZIP against pinned SHA-256
`456abfad4fcceca0366b87ba78013bec52abc0c9602d03756f4783ed31b81313`.
Its license and third-party notices remain with the installed extractor. The
installer refuses an existing installation instead of replacing it silently.

Open `kyty_launcher.exe`, choose **Import PS5 PKG...**, select the full base debug
package, enter its custom debug passcode if needed (blank uses the default), and
choose a library folder with enough free space. A successful import appears in
the game library. The launcher remembers a manually selected extractor path.

Alternatively, double-click **Open PS5 PKG.cmd**. It asks for the package and
library folder, extracts the game, and launches the emulator. If the emulator is
not beside the helper, select `kyty_emulator.exe` when prompted.

For command-line use, choose a destination that does not already exist:

```powershell
& .\tools\Import-Ps5Pkg.ps1 -Package 'D:\Games\game.pkg' -Destination 'D:\Games\ImportedGame' -Emulator '.\kyty_emulator.exe'
```

Omit `-Emulator` to extract only. `-Extractor` overrides the Alembic path;
`-Passcode` supplies a custom passcode. A command-line passcode may be visible in
shell history or process listings; the launcher provides a masked input prompt.

## Linux setup

Install an appropriate Alembic CLI build separately, then put `alembic` on PATH,
beside `kyty_launcher`, or select it when the importer asks. Make the extractor
executable. The PowerShell helpers and pinned Windows setup script are not needed.

## Supported formats and failure handling

| Input | Import behavior |
| --- | --- |
| Readable PS5 debug FIH base package | Extract with Alembic, validate required files, add to library |
| Debug package with known custom passcode | Supply the passcode; success depends on extractor support |
| LIH patch package | Reject with guidance to use a full base package; patch merging is unsupported |
| Encrypted retail PKG or PS4 package | Unsupported by this importer |
| Existing dump or ZArchive | Continue using existing launcher support |

The extension alone does not establish that a package is readable. The importer
checks its header and delegates package decoding to Alembic. Completed output must
contain `eboot.bin` and `sce_sys/param.json`.

Imports stage in `.kyty-pkg-*` directories on the chosen destination volume.
Completed imports are renamed into place, without overwriting an existing game
or making a second full game copy. The library scanner skips staging directories.
The launcher removes staging data after failure or cancellation. Failed CLI
imports retain staging data and report its location; do not add that directory to
the library. After the extractor stops, it can be removed to reclaim disk space.

If the final rename fails in the launcher, it reports where the extracted files
were retained. For an extraction failure, check free space, the package's base vs.
patch type, its passcode, and the extractor's reported error. A boot crash after a
successful import is a separate compatibility issue; include the emulator version
and full log in a bug report.

## What has actually been tested

Nine importer regression cases passed locally and in GitHub CI under Windows
PowerShell 5.1 and PowerShell 7. They cover invalid/truncated headers, LIH patches,
missing extractors, paths containing spaces/brackets, passcode argument handling,
successful publication, extraction/metadata failures, and overwrite races. The
installer download/checksum and Windows binary startup were also tested.

The Windows and Linux build/test jobs passed. macOS was canceled. A user-supplied
package identifying itself as PPSA38500 / Grand Theft Auto VI exposed readable
metadata, `eboot.bin`, and runtime modules. That metadata is not independent proof
of authenticity or compatibility. The limited boot test lacked game assets and
crashed. Full extraction was stopped because of slow throughput and its partial
output removed. **No completed full-game extraction or working gameplay is claimed.**

The changes were implemented, tested and reviewed by a Codex agent, with merge and
release authorization from the fork owner. Independent human code review and
human-verified gameplay have not been reported.
