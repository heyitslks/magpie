# Contribute to magpie

Everyone who takes part follows the [code of conduct](CODE_OF_CONDUCT.md). [GOVERNANCE.md](GOVERNANCE.md) says who decides, and [ROADMAP.md](ROADMAP.md) says what magpie will and will not do.

## Report a bug or ask for a feature

Open an issue in the [issue tracker](https://github.com/heyitslks/magpie/issues). Write in English.

For a bug, include these facts:

- The magpie version and your system. On Linux, also the desktop, and whether it runs on Wayland or X11.
- What you did, what magpie did, and what you expected.
- The lines of the [log](README.md#undo) about the files in question. The log holds the names of your files, so remove what others must not see.

If files are missing, copy the log before you do anything else. The next run replaces it.

Do not report a security problem in a public issue. Follow [SECURITY.md](SECURITY.md).

## Find a first task

Issues with the label [good first issue](https://github.com/heyitslks/magpie/issues?q=is%3Aissue+is%3Aopen+label%3A%22good+first+issue%22) are small and need no knowledge of the log or the undo. Comment on the issue before you start, so that two people do not do the same work.

## Send a change

Every change reaches `main` through a pull request on GitHub. For a change larger than a small fix, open an issue first, so that you know the change fits before you write it.

1. Fork the repository and create a branch from `main`.
2. Make the change, with its tests.
3. Run the checks.
4. Open a pull request. Say why the change is needed and how you verified it.

### Requirements for a change

A pull request is merged only when it meets all of these requirements:

- **Tests.** A new feature comes with tests of that feature. A bug fix comes with a test that fails without the fix. The tests go in the `_tests.blood` file next to the code. [How to test a change](#how-to-test-a-change) says which kind of test fits.
- **Types and lint.** `blood check` accepts the code, and `blood lint` gives no warning. Its advices are suggestions.
- **No new capability.** `core` has no capability, and its code needs no service but `core.Files` and `core.Log`. `app` never gets `.Net` or `.Process`, because magpie does not use the network and starts no program. The session bus on Linux is the one connection that it needs, through libdbus.
- **No way to lose a file.** `core.Files` has no operation that overwrites or deletes a file, and never gets one.
- **Current texts.** `blood run tools -- texts --check` passes. If you change a license text, or update Blood or wgpu-native, run `blood run tools -- texts` and commit what it writes.
- **Copyright and license lines.** Every `.blood` file with code and every `.yml`, `.sh`, `.c`, `.h` and `.m` file starts with the lines `Copyright the magpie contributors.` and `SPDX-License-Identifier: Apache-2.0`. `blood run tools -- headers --fix` adds them to a new file.
- **Pull request title.** The title is a [conventional commit](https://www.conventionalcommits.org/), such as `fix(core): keep a file whose folder is gone`. See [Pull request titles](#pull-request-titles).
- **Sign-off.** Every commit ends with the line `Signed-off-by: Your Name <your@email>`, with the name and email of the commit's author. With that line you certify the [Developer Certificate of Origin](https://developercertificate.org/), which says that you have the right to send the change under the project's license. `git commit -s` adds the line, and `git rebase --signoff main` adds it to commits you already made. CI checks it.
- **Signed commits.** See GitHub's guide to [commit signature verification](https://docs.github.com/en/authentication/managing-commit-signature-verification).
- **Green CI.** Every job of the CI workflow and the CodeQL scan pass.

### Coding standards

Blood code follows the [Blood style guide](https://github.com/anomalyco/blood/blob/v0.0.25/docs/style.md). These rules are for this repository:

- Code that decides something belongs in `core`. `app` only connects `core` to the machine and draws the window.
- A function says what it needs and how it fails in its signature. Do not catch a failure to hide it.
- Name what a function is for. A comment says why, and only where the code cannot.
- C and Objective-C code is the exception, because the compiler does not check it. Use it only for something that Blood cannot call.

New commands for the repository go in `tools`, in Blood. The steps in the workflows and in `.github/actions`, `.clusterfuzzlite/build.sh` and `assets/linux/install.sh` are the only shell code. Workflows pass actionlint and zizmor, and pin every action to a commit.

Documentation is written for a reader who is new to the project. Use short sentences, one name for each thing, and commands that can be copied.

### How a change is reviewed

The maintainer reviews every pull request, and the maintainer's own changes go through the same checks.

The review checks these points:

- The change fits the [roadmap](ROADMAP.md) and does one thing.
- The change meets every requirement in the list above.
- The tests fail without the change and describe what a user sees, not how the code is built.
- A change to a run, an undo or the log keeps the order that [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md#a-run) describes. Each move is in the log before it happens.
- A change to the format of the log can still read the logs of the last release, or the release notes say that it cannot.
- A new dependency is needed, is maintained, has a license that Apache 2.0 can include, and gets no capability that it does not need.
- A change to a workflow keeps every action pinned and adds no permission that the job does not need.
- The documentation is still true.

The maintainer answers with comments on the pull request. A pull request is merged when every comment is resolved and CI is green. A pull request that the maintainer declines gets the reason in a comment.

magpie has one maintainer, so the maintainer's own changes get no review by a second person. [GOVERNANCE.md](GOVERNANCE.md) describes how that can change.

### Set up your machine

You need [Blood](https://blood-lang.org/) 0.0.25 on every system.

On macOS, you also need the Xcode Command Line Tools.

On Windows, you also need LLVM 16 or later, the Visual Studio Build Tools with the C++ workload, and Git Bash to run the commands in.

On Linux, you also need clang 19 or later, lld, the libraries of the window, and [wgpu-native](https://github.com/gfx-rs/wgpu-native). On Ubuntu 24.04:

```sh
sudo apt install clang-19 lld-19 unzip libwayland-dev libxkbcommon-dev libxkbcommon-x11-dev \
	libxcb1-dev libxcb-randr0-dev libfreetype-dev libharfbuzz-dev libfontconfig-dev \
	libdbus-1-dev mesa-vulkan-drivers
curl -fLO https://github.com/gfx-rs/wgpu-native/releases/download/v29.0.1.1/wgpu-linux-$(uname -m)-release.zip
unzip wgpu-linux-$(uname -m)-release.zip -d wgpu
sudo cp -R wgpu/include/webgpu /usr/local/include/
sudo cp wgpu/lib/libwgpu_native.a /usr/local/lib/
```

Blood builds a window that draws nothing unless clang gets an option. Put clang into a small script, and tell Blood to use it:

```sh
mkdir -p ~/.local/bin
printf '#!/bin/sh\nexec clang-19 -DUI_LINUX_HAS_WGPU=1 "$@"\n' > ~/.local/bin/blood-clang
chmod +x ~/.local/bin/blood-clang
export BLOOD_CC=$HOME/.local/bin/blood-clang
```

[.github/actions/blood/action.yml](.github/actions/blood/action.yml) does the same for CI, and holds the checksums of the downloads.

### Run the checks

Run Blood's commands one after the other. Two at once in the same folder cancel each other.

```sh
blood check                             # types, ownership, effects and capabilities
blood lint                              # must give no warning
blood test core --timeout 120           # everything that decides what moves
blood test app                          # the disk, the log and the window
blood test tools                        # the commands of this repository
blood run tools -- texts --check        # the license texts are current
blood run tools -- headers              # every file has the copyright and license lines
```

To see your change, build magpie and give it a folder with files that you can lose. This also writes a picture of the window without opening one, as CI does:

```sh
blood build app -o magpie
./magpie ~/some-test-folder
./magpie --headless-render picture.png --frames 60 ~/some-test-folder
```

CI runs these too. They take longer:

```sh
blood run tools -- mistakes             # plants mistakes in core, and each must fail a test
blood test core --asan --timeout 300    # also with --tsan and --ubsan, and for app
```

CI also fuzzes the undo with [ClusterFuzzLite](https://google.github.io/clusterfuzzlite/). To run the same target for a minute, you need Docker:

```sh
docker build --platform linux/amd64 -t magpie-fuzz -f .clusterfuzzlite/Dockerfile .
docker run --rm --platform linux/amd64 -e FUZZING_LANGUAGE=c++ -v "$PWD/dist/fuzz:/out" magpie-fuzz \
	sh -c 'compile && cd /out && ./undo -max_total_time=60'
```

If the target finds a mistake, it stops and writes the input to a file in `dist/fuzz`.

### How to test a change

`core` reaches the disk and the log only through two services, so its tests run on a disk in memory. That disk can stop at any point, fail, or change while magpie works. Prefer a test that covers every such case over a single example.

| What you change | Where the tests are | Kind of test |
| --- | --- | --- |
| Which file goes where | `core/plan_tests.blood` | Examples of folders and the plan for them. |
| A run or an undo | `core/run_tests.blood`, `core/crash_tests.blood`, `core/property_tests.blood` | Runs that stop before every single change, and random folders and events. An undo must bring back every file. |
| The log | `core/log_tests.blood`, `core/protocol_tests.blood`, `fuzz/undo.blood` | Every order of lines, and damaged logs. |
| The places that magpie refuses | `core/guarded_tests.blood` | Paths of every system. |
| The system calls | `app/disk_tests.blood`, `app/log_file_tests.blood` | The real disk, in a temporary folder, on every system. |
| The window | `app/view_tests.blood`, `app/state_tests.blood` | What the window shows and does in every state. |

A test with a parameter of the type `std.Tape` gets the line `@tag("tape")`. The sanitizers cannot run such a test, and CI leaves it out there by this name.

After you change `core`, add a mistake to `tools/mistakes.blood` and name your new test there. `blood run tools -- mistakes` plants the mistake and requires that this test fails.

### Update Blood or wgpu-native

Dependabot knows neither of them, so a person updates them. Blood changes a lot between versions before 1.0.

1. Read the notes of the new release. For Blood, look whether it settles an issue with the label [`waiting for Blood`](https://github.com/heyitslks/magpie/labels/waiting%20for%20Blood), and which version of wgpu-native `pkg/ui/README.md` asks for.
2. For Blood, change the version in `workspace.blood`, and the version and the five checksums in `.github/actions/blood/action.yml`. Those of the four archives are in the `SHA256SUMS.txt` of the Blood release. The fifth is that of the Windows installer, `tools/install/install.ps1` at the tag of the release. Read what changed in it, and compute its checksum with `shasum -a 256`.
3. For wgpu-native, change `WGPU_VERSION` and the two checksums in `.github/actions/blood/action.yml`. GitHub shows the checksum of each file on the release page. Then run `blood run tools -- crates`, which writes down which Rust libraries the new version holds. It needs cargo and a network.
4. Run `blood pkg lock` and `blood run tools -- texts`.
5. Run all checks above, and commit the changed files with the update.
6. Change the version in this file, and read in [docs/ASSURANCE.md](docs/ASSURANCE.md) what magpie trusts Blood and wgpu-native for.

### Pull request titles

A pull request is squashed into one commit, and its title becomes the commit message. release-please reads the type of that commit to choose the next version and to write the changelog.

| Type | Use it for | Release |
| --- | --- | --- |
| `feat` | A new feature that a user can see. | Minor |
| `fix` | A bug fix that a user can see. | Patch |
| `deps` | An update of Blood, of a package or of wgpu-native in the program. | Patch |
| `docs`, `test`, `ci`, `build`, `refactor`, `chore` | Everything else. | None |

Write the subject as what the change does for the user, because the subject of a `feat` or a `fix` is the line in the release notes.

## License

magpie is licensed under the [Apache License 2.0](LICENSE). Under section 5 of that license, you submit your contribution under the same license.
