# Architecture

magpie is one program, written in [Blood](https://blood-lang.org/). It looks at the names of the files in one folder, shows which subfolder each file would go into, moves the files after the user confirms, and can put them back.

## The parts

The repository is a Blood workspace with four packages. Only `core` and `app` are in the program.

| Package | What it does | What it may use |
| --- | --- | --- |
| `core` | Decides everything: which subfolder a file belongs in, what a run moves, what the log says, and how a run is undone. | Nothing of the machine by itself. `caps` in `core/package.blood` is empty. Its caller passes in the disk and the log. |
| `app` | The program. It reads the command line, draws the window, asks for a folder, and connects `core` to the disk and the log. | The environment, files, threads, the clock and the standard streams. It calls C for the window, the folder dialog and a few operations on files that Blood does not offer. |
| `fuzz` | Runs an undo on the inputs of a fuzzer, and stops at one that breaks a rule. `.clusterfuzzlite` builds it. | Not in the program. |
| `tools` | The commands of this repository, such as the release build and the check of the license texts. `blood run tools` lists them. | Not in the program. |

The compiler refuses a package that reaches for a part of the machine that its `caps` do not name. It does not limit the services that a caller passes in. A function that uses such a service names it after `needs`, so a review can see it.

### The two services

`core` needs a disk and a log. It describes both as services in `core/files.blood`, and `app` provides them.

| Service | Operations | Who provides it |
| --- | --- | --- |
| `core.Files` | List a folder, get the identity of a file, move a file to a name that is free, make a folder, remove an empty folder. | `app/disk.blood`, `app/disk_mac.blood` and `app/disk_windows.blood` from the system calls. The tests from memory. |
| `core.Log` | Read the log, start an empty one, add a line, delete it. | `app/log_file.blood` from a file. The tests from memory. |

`core.Files` has no operation that overwrites a file, deletes a file, or reads what is in it. So whatever mistake `core` has, it cannot ask for that.

An identity is the pair of volume and number by which the system knows a file. Two paths with the same identity are one file. This is how magpie notices that `PNG` and `png` are the same folder on a disk that ignores case.

## A preview

`core.plan` goes through the folder and returns a value, `Plan`. It lists each move and the counts for the window, and changes nothing.

- The subfolder is the text after the last dot of the name, in lower case. A name without a dot, or with a dot only at the start or the end, goes into `other`. So does a name whose extension could not name a folder on every system.
- Windows keeps some names for devices, such as `con`. An extension like that gets an underscore, `con_`, on every system.
- magpie does not follow a link, and does not go into a hidden folder, into a bundle of macOS, or onto another volume.

`core.guarded` decides whether a folder belongs to the operating system. It compares the path with a list for each system.

## A run

`core.sort` takes the `Plan` that the user saw, and does what it says and nothing else. For each file:

1. Look whether the file is still there and is still a plain file, and whether no folder on its way is a link.
2. Make the subfolder if it is missing. The log gets a line first.
3. Find the first free name: `a.pdf`, then `a (1).pdf`, and so on.
4. Write the move to the log.
5. Move the file with one system call that fails if anything has the new name.
6. If the call fails, write that to the log. If the name was taken in the meantime, go on with the next number.

Step 5 is `renamex_np` with `RENAME_EXCL` on macOS, `renameat2` with `RENAME_NOREPLACE` on Linux, and `MoveFileExW` without the flag to replace on Windows. All three work inside one volume and in one step. None of them copies data.

Some file systems, such as those of some network drives, do not know this call. On macOS and Linux, magpie then creates an empty file under the new name, which fails if anything has it, and renames the file over the empty one. `move_to_reserved` in `app/disk.blood` does this. Between the two calls, another program could replace the empty file with its own, and that file would be lost. This is the one place where magpie can overwrite something.

A file can have the name of a subfolder that magpie needs, such as a file `other` without an extension. That file goes first, so the name is free when the folder is made.

If the log cannot be written, the run stops before the move.

## The log

The log is a text file with one JSON value on each line, in plain ASCII. [README.md](../README.md#undo) says where it is.

| Line | Meaning |
| --- | --- |
| `run` | The first line: the version of the format, the folder and the time. |
| `make` | magpie is about to make a folder. |
| `move` | magpie is about to move a file. It has the old path, the new path, and the number of the file. |
| `failed` | The operation of the line before did not take place. |
| `done` | The run or the undo ended here. |
| `undo` | An undo starts here. It says whether the last operation before it took place. |
| `back` | magpie is about to put a file back. |

A line is written before its operation. So a line that has any line but `failed` after it says that the operation took place. Only the last line of a log without `done` is uncertain, because the program died between the line and the operation or just after it. The disk settles that, and the `undo` line writes down how.

`Log.Live` in `app/log_file.blood` keeps the file:

- A line reaches the system before `add` returns, so the log survives when magpie dies. To wait for the disk after every line would take longer than the moves, so magpie waits after each 32 KiB. A power cut can therefore lose up to that much of the end.
- Only one magpie writes the log. It holds a lock on a second file, `last-run.log.lock`, until it ends.
- The first line of a new run replaces the log of the run before. A run that moves nothing leaves the old log.

`read_log` in `core/log.blood` reads the log. It refuses a log that holds anything that magpie could not have written at that place: an unknown key, a wrong order, a path that leads out of the folder. The undo then does nothing, and the window says that the last run cannot be undone.

## An undo

`core.undo` reads the log and goes through the operations backwards.

- A file goes back under its old name. If that name is taken, it gets a number.
- A folder on the way to the old place that is gone is made again.
- A folder that magpie made is removed if it is empty.
- A file that is gone, or that cannot go back, is counted and stays in the log.

Each step back is in the log before it happens, so an undo that dies can be run again. When every file is back, magpie deletes the log.

## The program

The window is drawn by Blood's `ui` package: with Metal on macOS, Direct3D 12 on Windows, and Vulkan through wgpu-native on Linux. The state of the window is a value in `app/state.blood`, and `app/view.blood` turns it into what is on the screen. `app/words.blood` holds every text.

One thread draws the window. A second one does the work on the disk, one job after the other. A third one asks the desktop, so that the window never stands still. Only the folder dialog of macOS and Windows runs on the thread of the window, because those systems require it.

`app` asks the desktop for two things, the folder dialog and the light or dark look:

| System | Folder dialog | Look |
| --- | --- | --- |
| macOS | `NSOpenPanel` | `NSUserDefaults` |
| Windows | `IFileOpenDialog`, in `app/dialog_windows.c` | The registry |
| Linux | The file chooser of `xdg-desktop-portal`, over the session bus | The settings of the same portal |

`ui` itself also uses the session bus on Linux, to tell a screen reader what the window shows.

## Properties the design depends on

- **Every move is in the log before it happens.** `place` in `core/work.blood` is the only function that moves a file, and it writes the line first.
- **A plan is a value.** The run does what the user saw. A file that appears after the preview stays where it is.
- **Paths in a plan and in the log are relative to the folder.** They are values of the type `Below`, which cannot hold `..`, an empty part or a path that starts at the root. Only `full` in `core/tree.blood` turns one into a path for the disk.
- **Nothing depends on the order of a listing, on the clock or on a random number,** except the time in the first line of the log.

## How the design is tested

The disk in the tests of `core` is in memory, and knows what every file really is, whatever name it has now. The tests can stop it before any change, make it ignore case, make it forget identities, or let another program change it.

| Kind of test | What it does here |
| --- | --- |
| Crash tests | Stop a run or an undo before every single change it makes, start again, and require that an undo brings back the tree from before the run. |
| Model checks | Walk through every order of runs, undos, crashes and files that somebody else puts in the way, up to a small number of each. The steps are `sort` and `undo` themselves. |
| Property tests | Make random folders and events, and require that no file is lost and that no file of another program moves. |
| Fuzzing | Changes the bytes of the log and the files on the disk between a run and its undo. The undo must stay in the folder that the log names, and must do nothing if it cannot read the log. |
| Planted mistakes | `blood run tools -- mistakes` plants mistakes in the source of `core`, one at a time. Each names the test that must notice it, and that test must fail. |
| Tests of `app` | Run the system calls on a real disk, on every system, and compare what the window shows in every state. |

## Build and release

`blood run tools -- build` builds the program for one platform and fixes every setting that changes the bytes. Blood links programs for macOS and Windows only on those systems, so each platform has its own runner. It then looks at the finished program, and fails if the program calls a function that opens a network connection or starts another program, or if it needs a newer system than the README says. It cannot see what the libraries of the system do. On macOS, it makes `Magpie.app` and gives it an ad-hoc signature, which has no certificate.

`blood run tools -- pack` makes the four archives and `SHA256SUMS`, and gives the same bytes for the same programs. [binaries.yml](../.github/workflows/binaries.yml) then unpacks each archive on its own system, installs it on Linux, and draws a preview with it.

A release starts when the maintainer merges the release pull request. [release.yml](../.github/workflows/release.yml) tags the commit and calls [build.yml](../.github/workflows/build.yml), which runs `binaries.yml`, attests the provenance of the archives, and signs `SHA256SUMS` with Sigstore. The workflow then downloads the release and verifies it with `blood run tools -- verify` before it publishes.

[ASSURANCE.md](ASSURANCE.md) argues why this design meets the security requirements.
