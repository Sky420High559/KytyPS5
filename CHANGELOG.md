# Fork changelog

## 2026-12-03 — PS5 PKG import preview

Release: [KytyPS5-2026-12-03-pkg-import-preview](https://github.com/Sky420High559/KytyPS5/releases/tag/KytyPS5-2026-12-03-pkg-import-preview).

Added:

- **Import PS5 PKG...** in the launcher, using the external Alembic CLI to extract
  readable PS5 debug FIH packages and add completed games to the library.
- An optional custom debug passcode prompt and remembered extractor selection.
- Windows **Open PS5 PKG.cmd**, command-line import, and extractor setup helpers.
- A pinned Alembic v0.7.2 installer with SHA-256 verification. The extractor is
  installed separately; its binaries and game files are not shipped in this fork.
- Staging folders, destination overwrite protection, and exclusion of incomplete
  imports from game scans. The launcher cleans up failed/canceled extraction data;
  the command-line helper retains failed staging data for diagnosis.
- Clear rejection of standalone LIH patches and unsupported package headers.
- CLI guidance when a PKG is passed directly to `kyty_emulator --game`.
- Windows release deployment of the import/setup helpers.
- Nine regression cases and CI execution on PowerShell 5.1 and PowerShell 7.

Validation and limits:

- Windows and Linux build/test jobs passed in [the preview build](https://github.com/Sky420High559/KytyPS5/actions/runs/47172936004).
  macOS was canceled; the overall run is not an all-platform green result.
- Helper regression tests passed locally and on GitHub; the extractor installer
  was exercised against its pinned official release download.
- Boot-file decoding was tested on user-supplied PS5 package data. A limited boot
  test with executable/runtime modules crashed; a complete game and gameplay were
  not verified. This release does not establish GTA VI compatibility.
- Native PKG mounting, LIH patch merging, PS4 packages, and encrypted retail
  packages are not supported by this importer.

Development: [fork PR #1](https://github.com/Sky420High559/KytyPS5/pull/1), merged
with owner approval; [upstream draft PR #2660](https://github.com/KytyPS5/KytyPS5/pull/2660).
The implementation, tests and documentation were AI-assisted with Codex. Automated
testing and agent review do not substitute for independent human code review or
gameplay verification.
