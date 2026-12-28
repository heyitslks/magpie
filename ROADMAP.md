# Roadmap

This page says what magpie intends to do and not to do until the end of 2027. It is a statement of direction, not a promise of dates. To propose a change to it, open an issue.

## What magpie will keep doing

- Sort one folder by file extension, show the result before anything moves, and undo the last run with one click.
- Lose no file. Every change to a run, an undo or the log passes the tests in `core` that stop magpie before every single step and require that the undo still works.
- Build signed releases for macOS on Apple silicon, for Windows on x86-64, and for Linux on x86-64 and ARM64. Keep every build reproducible.
- Update dependencies each week, and release a fix for a confirmed vulnerability.

## What is planned

- **Reach 1.0.** Release 1.0 once the log format has stayed the same across several releases, and Blood, the language magpie is written in, has a stable release.
- **Smaller limits.** Work on the items in the README's [Limits](README.md#limits) section that people report as a problem in practice.
- **Windows without a caveat.** Windows support is experimental in Blood, so it is experimental here. Drop the word "experimental" once Blood does.
- **A second maintainer.** Find a person who can review changes and take over the project. [GOVERNANCE.md](GOVERNANCE.md) describes the role.
- **OpenSSF Best Practices.** Register the project, reach the Silver badge where one maintainer can, and meet every Gold criterion that one maintainer can meet.

## What magpie will not do

- **Overwrite or delete a file.** Not for duplicates, and not as an option.
- **Use the network.** Not for updates and not for telemetry. The program does not have the capability, so the compiler refuses Blood code that tries. On Linux, magpie talks to the session bus of the desktop, which is not the network.
- **Read what is in a file.** magpie sorts by name. It does not guess the type of a file, and it does not look for duplicates.
- **Move files to another drive.** Such a move is a copy and a delete, and a crash between the two can lose or double a file.
- **Run in the background.** magpie does nothing until the user asks for it. It does not watch a folder and does not start with the computer.
- **Sort by rules that the user writes.** For that, there are programs with a rule language.
