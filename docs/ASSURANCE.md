# Security assurance case

This page states what you can and cannot expect from magpie in terms of security, and argues why magpie meets those requirements. [ARCHITECTURE.md](ARCHITECTURE.md) describes the parts that this page names.

magpie moves the user's own files. The worst thing it could do is lose one, so most of this page is about that.

## Security requirements

You can expect these five things.

1. **No file is lost.** A run and an undo never delete a file, never change what is in it, and never overwrite another one. There is one exception, on file systems that cannot refuse a move onto a taken name. See [The one way to overwrite](#the-one-way-to-overwrite).
2. **A run can be undone.** Every move is in the log before it happens. An undo puts the files of the last run back, also after magpie crashed at any point of the run or of an earlier undo.
3. **magpie stays in the folder that you chose.** No name, no link and no damaged log makes it move something outside of that folder. It refuses to sort a place that belongs to the operating system.
4. **No side effects.** magpie does not use the network, starts no program, and reads nothing but the names of files and what the system says about them. It writes only its log and the lock next to it.
5. **A release that verifies came from this repository.** An archive whose signature or provenance verifies as the README describes was built by the release workflow of `heyitslks/magpie` from the tagged commit.

You cannot expect these things. The README's [Limits](../README.md#limits) section states them for users.

- **Protection from a program that works against you with your own rights.** Such a program can change your files and the log of magpie directly. It needs no help from magpie.
- **A safe run in a folder where another user can write.** magpie checks that no folder on the way is a link, and moves the file after that. Somebody who can swap a folder for a link in between can lead one move to another place. Do not sort such a folder, for example `/tmp`.
- **A complete log after a power cut.** The end of the log can be missing, up to 32 KiB or about 200 moves. The files are then safe in their new places, but an undo does not know about them.
- **An undo of more than the last run.** A new run replaces the log of the one before.
- **Files that keep working together.** A file that finds another one by its path does not find it after a run. The undo repairs that.
- **Secrecy of names.** The log holds the names of your files. The system keeps other users of the computer from reading it, but not an administrator.

## What magpie trusts

Much of the program is code that Blood's compiler does not check. That code draws the window and never gets a file to open.

| Trusted part | What could go wrong | What magpie does about it |
| --- | --- | --- |
| The ownership checker of Blood | A use after free that the compiler accepts | CI runs the tests of `core` and `app` with the address and thread sanitizers of LLVM, and draws a preview with the whole program under the address sanitizer. Blood is young, and this has no proof. |
| The compiler and the runtime of Blood | A program that does something else than its source says | CI tries each packed archive on its own system. The tests of `core` and `app` run on every system too. |
| The window: `ui` of Blood in C and Objective-C, with the text and graphics libraries of the system | A name of a file that breaks the code which draws it | The names of the chosen folder and of the subfolders reach this code. What is in a file never does. CI runs the code with the address and undefined-behaviour sanitizers on Linux. |
| wgpu-native, on Linux | A mistake in its unsafe Rust code, or a harmful version of one of the 65 Rust libraries in it | The version and its SHA-256 are pinned. `blood run tools -- crates` compares the names in the finished library with the lock file of wgpu-native, and the SBOM lists each one with its checksum. The binary comes from the wgpu-native project and is not rebuilt here. |
| libdbus and the desktop, on Linux | An answer that names a wrong folder, or none | The user sees the folder and the preview before anything moves. |
| The operating system and the file system | A rename that is not one step, or that replaces a file although it must not | Nothing. magpie has no other way to know. |

Blood, wgpu-native and the window code have had no security audit that this project knows of.

## Threat model

| Who | What they can do | What they want |
| --- | --- | --- |
| The author of a file that you downloaded or unpacked | Choose its name, make links and deep trees of folders | Make magpie move a file out of the folder, overwrite another one, crash, or hang |
| Another program on the same computer that means no harm | Create, rename or delete files while magpie works | Nothing. It is in the way, and must lose nothing |
| Another user of the computer | Write into a folder that you share | Lead a move to another place, or read the names of your files in the log |
| An attacker on the network or on a mirror | Change an archive, `SHA256SUMS`, or a signature file on its way to the user | Get the user to run a changed program |
| An attacker in the supply chain | Publish a bad version of Blood, of wgpu-native or of a GitHub Action, or open a pull request | Get code into a signed release |

The user, the user's account and everything that runs in it are trusted.

## Trust boundaries

| Boundary | What crosses it | What guards it |
| --- | --- | --- |
| Folder to program | Names, kinds and numbers of files | `core/names.blood` accepts any name and turns only a safe extension into the name of a folder. A name that is not valid Unicode is counted and left alone. |
| Program to disk | Moves, new folders, removals of empty folders | `core.Files`, which has no operation that could overwrite or delete a file. `full` in `core/tree.blood` is the only place that makes a path for the disk. |
| Log to program | The text of the log | `read_log` in `core/log.blood` refuses the whole log if magpie could not have written it. |
| Command line and folder dialog to program | One path | `core.guarded` refuses the places of the operating system, and a path that does not start at a root or a drive. |
| Program to desktop, on Linux | The question for a folder and for the look, what the window shows for a screen reader, and the answers | The session bus, which only programs of the same user can reach. |
| Source to release | The tagged commit, Blood and its packages, wgpu-native, clang | Pinned actions, the checksums in `.github/actions/blood`, `package.lock`, the reproducible build, and the isolated signing job in `build.yml` |
| Release to user | The archives and their signature files | The verification steps in the README |

## Why each requirement holds

### No file is lost

- `core` decides every move, and reaches the disk only through `core.Files`. The compiler refuses any other way, because `core` has no capability. The service has no operation to overwrite, to delete a file, to copy, or to read.
- `move_new` is one system call that fails if anything has the new name: `renamex_np` with `RENAME_EXCL`, `renameat2` with `RENAME_NOREPLACE`, or `MoveFileExW` without the flag to replace. The system checks the name and moves the file in one step, so no other program can come in between. A move stays in one volume, so no data is copied and a crash leaves no half file.
- magpie removes a folder only with the call that fails for a folder with something in it. It does so only for a folder that the log says magpie made.
- Property tests make random folders, let another program take names, change and delete files during a run, an undo and between them, and require that every file is still there and that magpie moved none of the other program's files.
- The tests of `app` run the calls on a real disk on every system, and require that a taken name is refused and that the file there stays as it was.

#### The one way to overwrite

Some file systems do not know a rename that spares the target. Some network drives are examples. On macOS and Linux, magpie then creates an empty file under the new name with `O_EXCL`, which fails if anything has the name, and renames the user's file over it.

The file that this rename replaces is the empty one that magpie made a moment before. Only a program that deletes or replaces this empty file and puts its own under the same name, in the instant between the two calls, can lose its file. If magpie dies in that instant, an empty file stays under the new name, and the user's file still has its old one. An undo then finds both, and leaves the empty file.

### A run can be undone

- `place` in `core/work.blood` is the only function that moves a file. It writes the line to the log first, and stops if that fails.
- The log is written to the system before each move, so it survives when the program dies. It is written to the disk after each 32 KiB, so a power cut can lose the end of it.
- After a crash, only the last line is uncertain. The undo looks at the disk to find out whether that operation took place, and writes the answer to the log.
- Crash tests stop a run and an undo before every single change, on disks that ignore case and that forget the numbers of files. After each stop, an undo that starts afresh must bring back the tree from before the run.
- A model check walks through every order of runs, undos, crashes and files that others put in the way, up to a small number of each.
- On a disk that gives files new numbers, such as FAT and exFAT, the undo cannot tell in every case whether the last move before a crash took place. That one file can stay in its subfolder. It is not lost.

### magpie stays in the folder that you chose

- A path in a plan and in the log is a value of the type `Below`. The compiler and the runtime refuse one that holds `..`, an empty part, or a start at the root. On Windows, `is_inside` also refuses a path with `\` or `:`.
- An extension becomes the name of a folder only if every system allows it as one. It cannot hold `/`, `\`, `:` or a control character, and a name of a Windows device gets an underscore.
- magpie does not follow links. A preview does not go into one, and a run and an undo check that no folder on the way is one.
- `core.guarded` refuses the places of the operating system. Its lists are in `core/guarded.blood`. A place that is not in a list is not refused.
- ClusterFuzzLite changes the log and the disk between a run and an undo, for two minutes on every change and for ten minutes every week. The undo must use no path outside of the folder that the log names, and must change nothing if it cannot read the log.
- The log itself names the folder. Somebody who can write to the log can name another one, but that needs the rights of the user already.

### No side effects

- The compiler refuses a Blood package that reaches for a part of the machine that its `caps` do not name. `app` names neither the network nor other programs.
- `caps` do not limit C code, and the window has much of it. So the release build lists the functions that the finished program takes from the system, and fails if one of them opens a network connection or starts a program.
- That check has three gaps. It does not see what a library of the system does. On Linux, libdbus connects to the session bus, whose address comes from the environment of the user, and may start a bus with `dbus-launch` if the desktop has none. The libraries of Wayland and X11 connect to the screen in the same way. On Windows, the socket functions are in every program, because the runtime of Blood waits for events with them, so there only `caps` speak against a connection.
- `core.Files` cannot read what is in a file. `app` opens only the log and its lock.

### A release that verifies came from this repository

- Every GitHub Action is pinned to a commit. Dependabot proposes updates only after a version is 7 days old, and the dependency review workflow checks each update.
- The two actions of ClusterFuzzLite are pinned as well, but they start images by a tag that can move. They run in a job that can only read the repository, and no release uses what they build.
- Blood and wgpu-native are pinned to a version and a SHA-256 checksum. magpie uses no package from outside of Blood's own distribution. On Linux, clang and the headers of the window's libraries come from the packages of Ubuntu.
- The release build runs in a reusable workflow with no cache, apart from the job that signs. That job checks out nothing and runs no code from the repository. It signs only the files whose checksum the build handed over. The signature is a Sigstore signature bound to that workflow in this repository on `main`. No long-lived signing key exists.
- The builds are reproducible, so anyone with the same versions of Blood and clang can rebuild a tag and compare the programs.
- The release workflow verifies the uploaded files the way a user would, online and offline, before it publishes.
- magpie has no certificate from Apple or Microsoft, so macOS and Windows cannot tell the user who made it. The verification in the README takes that place, and only for a user who does it.

## Secure design principles

These are the principles of Saltzer and Schroeder.

| Principle | How magpie applies it |
| --- | --- |
| Economy of mechanism | One package decides, and it uses five operations on the disk and four on the log. There are no settings, no plugins and no rules that a user writes. |
| Fail-safe defaults | Nothing moves without a confirmation. Subfolders are left out unless the user asks for them. A log that holds anything unknown is refused as a whole. If the log cannot be written, the run stops. |
| Complete mediation | Every move goes through `place`, which writes the log, and through `move_new`, which cannot replace a file. |
| Open design | The rules and the format of the log are public. Nothing depends on a secret. |
| Separation of privilege | A run needs a preview and then a confirmation. A release needs the merge of the release pull request and the release workflow. The build job has no permission to sign, and the job that signs runs no code from the repository. |
| Least privilege | magpie runs with the rights of the user and asks for no more. Every workflow starts with no permissions, and each job gets only the permissions that it names. |
| Least common mechanism | Two open magpies share only the log, and a lock keeps the second one from writing it. |
| Psychological acceptability | The preview shows the result before anything happens, and one click undoes it. |

## Common weaknesses

| Weakness | Why it does not apply, or what counters it |
| --- | --- |
| Memory corruption (CWE-787, CWE-125, CWE-416, CWE-476) | Blood checks indexes, has no null, and tracks ownership, with known gaps. The C code of the window has no such protection. The sanitizers in CI look for what is wrong in both. |
| Path traversal and links (CWE-22, CWE-59) | Paths below the folder are a type that cannot leave it, and magpie follows no link. |
| Race condition and check before use (CWE-362, CWE-367) | The check for a taken name and the move are one system call. The check for links is not in the same step, which is why a folder where others can write is not safe. |
| Command, SQL or code injection (CWE-78, CWE-89, CWE-94) | magpie starts no process, has no database, and evaluates nothing. |
| Deserialisation of untrusted data (CWE-502) | The log is JSON that is read into one fixed type. Unknown keys and values are refused, and the fuzzer changes the log. |
| Uncontrolled resource consumption (CWE-400) | A preview keeps the name of each file in memory. It runs apart from the window, so the user can stop it. magpie does not go into links, so a tree has an end. |
| Integer overflow (CWE-190) | Counts have 64 bits. An overflow stops the program. |
| Files that others can read (CWE-276, CWE-532) | On macOS and Linux, magpie creates the log so that only the user can read it. On Windows, it lies in the user's own folder for such files. |
| Missing or broken authentication, authorisation, and secrets handling (CWE-287, CWE-862, CWE-798) | magpie has no users, no privileges and no secrets. |
| Weak cryptography (CWE-327, CWE-328) | The program uses none. Releases are signed with Sigstore. |
| Vulnerable or malicious dependency (CWE-1395) | Blood and wgpu-native are pinned by checksum, and the SBOM lists what is in them. No service reports vulnerabilities in Blood, so the maintainer follows its releases. |

## Evidence

| Check | Where it runs |
| --- | --- |
| Tests of `core`, `app` and `tools` on Linux x86-64, Linux ARM64, macOS and Windows | [ci.yml](../.github/workflows/ci.yml), job `test` |
| The tests of `core` and `app` with the address, thread and undefined-behaviour sanitizers, and a preview drawn by the whole program with two of them | [ci.yml](../.github/workflows/ci.yml), job `sanitizers` |
| Mistakes planted in the source of `core`, each with the test that must notice it | [ci.yml](../.github/workflows/ci.yml), job `mistakes` |
| Fuzzing of the undo with the address sanitizer | [fuzz.yml](../.github/workflows/fuzz.yml) |
| The functions that each finished program calls, and the oldest system that it runs on | [binaries.yml](../.github/workflows/binaries.yml), job `build` |
| Each packed archive on its own system: the version, a preview that moves nothing, the signature on macOS, and the installation on Linux | [binaries.yml](../.github/workflows/binaries.yml), job `try` |
| Types, ownership, effects and lints of Blood | [ci.yml](../.github/workflows/ci.yml), job `check` |
| Reproducible builds for every platform, each on two machines | [ci.yml](../.github/workflows/ci.yml), job `reproducible` |
| CodeQL for the workflows and the C code of this repository. It does not know Blood. | [codeql.yml](../.github/workflows/codeql.yml) |
| Workflow linting with actionlint and zizmor | [ci.yml](../.github/workflows/ci.yml), job `workflows` |
| OpenSSF Scorecard | [scorecard.yml](../.github/workflows/scorecard.yml) |
| Verification of every release before it is published | [release.yml](../.github/workflows/release.yml) |

No test clicks through the real window or the real folder dialog. A person has to try those.

## Security review

Nobody has reviewed the security of magpie as a whole yet.
