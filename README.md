# magpie

<p align="center">
	<a href="https://github.com/heyitslks/magpie/actions/workflows/ci.yml?query=branch%3Amain"><img alt="Build" src="https://img.shields.io/github/actions/workflow/status/heyitslks/magpie/ci.yml?branch=main&label=Build"></a>
	<a href="LICENSE"><img alt="License" src="https://img.shields.io/github/license/heyitslks/magpie"></a>
</p>

magpie sorts a messy folder. You choose the folder, and magpie shows how many files will go into which subfolder. Each subfolder has the name of a file extension, such as `pdf` or `jpg`. Nothing moves until you confirm, and one click puts everything back.

magpie is a small desktop program for macOS, Windows and Linux. It does not use the network.

<p align="center">
	<picture>
		<source media="(prefers-color-scheme: dark)" srcset="docs/screenshot-dark.png">
		<img width="400" alt="The preview in magpie's window. Each new subfolder has a bar and the number of files that will go into it. Below are the buttons Undo and Sort." src="docs/screenshot.png">
	</picture>
</p>

## Sort a folder

1. Start magpie and choose a folder.
2. Read the preview. It lists the subfolders and how many files go into each. Nothing has moved yet.
3. Tick **Include subfolders** if files that are already in subfolders should move too. It is off when magpie starts.
4. Choose **Sort**.

You can also name the folder on the command line. magpie then opens with its preview:

```sh
magpie ~/Downloads
```

On macOS, the program for the command line is `/Applications/Magpie.app/Contents/MacOS/magpie`.

### What goes where

- A file goes into the subfolder with the name of its extension in lower case. `Holiday.JPG` goes into `jpg`, and `backup.tar.gz` goes into `gz`.
- A file without an extension goes into `other`.
- If the subfolder already has a file with the same name, the new one gets a number: `invoice (1).pdf`.
- With **Include subfolders**, the files of every subfolder go into the subfolders of the folder that you chose. The old subfolders stay, also when they are empty.

### What stays where it is

- Hidden files and system files.
- Links and other things that are not plain files.
- On macOS, apps and other bundles, which are folders that the Finder shows as one file.
- Files that are in the right subfolder already.

magpie refuses to sort a place that belongs to the operating system, such as `/usr`, `C:\Windows` or `/Applications`.

## Undo

Choose **Undo** to put the files of the last run back where they were. magpie offers this right after the run, and also the next time you start it. If magpie or the computer crashed in the middle of a run, start magpie again and choose **Undo**.

- magpie remembers one run. The next run that moves a file replaces it.
- If something else has the old name by now, the file that comes back gets a number.
- A file that you moved or deleted after the run cannot go back. magpie says how many files that were, and puts back the others.
- magpie removes the subfolders that it made if they are empty.

magpie writes each move to a log before it moves the file, and **Undo** works from that log. It holds the names of your files, and other users of the computer cannot read it:

| System | Log |
| --- | --- |
| macOS | `~/Library/Application Support/Magpie/last-run.log` |
| Windows | `%LOCALAPPDATA%\Magpie\last-run.log` |
| Linux | `~/.local/state/magpie/last-run.log`, or `magpie/last-run.log` in `$XDG_STATE_HOME` |

## What magpie never does

- **Overwrite a file.** If a name is taken, magpie uses another one. The system checks this in the same step as the move. Some network drives cannot do that, and [Limits](#limits) says what happens there.
- **Delete a file.** magpie deletes only empty folders that it made itself, and its own log.
- **Copy a file to another drive.** A move only gives the file a new name on the same drive, so a crash cannot leave half a file.
- **Read what is in a file.** magpie looks at names only.
- **Use the network.** It has no updates, no telemetry and no account. On Linux, magpie talks to your desktop through the session bus, a connection inside the computer. It asks there for the folder dialog and for the light or dark look, and tells a screen reader what the window shows.

[docs/ASSURANCE.md](docs/ASSURANCE.md) says why you can expect this, and where the limits are.

## Install

Download the archive for your system from the [releases page](https://github.com/heyitslks/magpie/releases). If that page is still empty, [build magpie](#build) from the source.

| System | Archive | Needs |
| --- | --- | --- |
| macOS, Apple silicon | `magpie_<version>_darwin_arm64.zip` | macOS 15 or later |
| Windows, x86-64 (experimental) | `magpie_<version>_windows_amd64.zip` | Windows 10 or later, and the [Microsoft Visual C++ Redistributable](https://learn.microsoft.com/en-us/cpp/windows/latest-supported-vc-redist) |
| Linux, x86-64 | `magpie_<version>_linux_amd64.tar.gz` | glibc 2.38 or later and a [Vulkan driver](#linux) |
| Linux, ARM64 | `magpie_<version>_linux_arm64.tar.gz` | glibc 2.38 or later and a [Vulkan driver](#linux) |

magpie has no certificate from Apple or Microsoft, because both cost money every year. macOS and Windows therefore warn you when you open it for the first time. The warning says that they do not know who made the program. It does not say that they found something bad.

So [verify the download](#verify-a-download) first. That check proves that GitHub built the archive from the source code in this repository.

### macOS

1. Double-click the zip archive, and move `Magpie.app` into your Applications folder.
2. Open Magpie. macOS says that it was not opened, because Apple could not check it for malware. Choose **Done**.
3. Open **System Settings**, then **Privacy & Security**. Scroll down to the message about Magpie and choose **Open Anyway**.

macOS asks this once for each version that you download with a browser. If you download with `gh`, as [below](#verify-a-download), macOS does not ask.

macOS may also ask whether Magpie may access a folder such as Downloads. magpie can sort that folder only if you allow it.

### Windows

1. Right-click the zip archive, choose **Extract All**, and put the folder where you want to keep it.
2. Open `magpie.exe`. Windows may say **Windows protected your PC**. Choose **More info**, then **Run anyway**.

If Smart App Control is on, Windows 11 blocks magpie, and you cannot make an exception for one program.

Windows support is experimental, because it is experimental in [Blood](https://blood-lang.org/), the language that magpie is written in. The automatic tests run on Windows Server 2025 only.

### Linux

Unpack the archive, and install magpie for your user:

```sh
tar -xzf magpie_0.1.0_linux_amd64.tar.gz
magpie_0.1.0_linux_amd64/install.sh
```

This puts the program into `~/.local/bin` and Magpie into the menu of your desktop. You can also run `magpie` from the unpacked folder without installing it.

Ubuntu 24.04, Debian 13 and Fedora 39 are the oldest releases that have glibc 2.38 or later. magpie runs on Wayland and X11. A normal desktop already has the libraries that it needs. If one is missing:

```sh
sudo apt install libwayland-client0 libxkbcommon0 libxcb1 libxcb-randr0 libfreetype6 \
	libharfbuzz0b libfontconfig1 libdbus-1-3 mesa-vulkan-drivers          # Ubuntu, Debian
sudo dnf install libwayland-client libxkbcommon libxcb freetype harfbuzz \
	fontconfig dbus-libs mesa-vulkan-drivers                              # Fedora
```

The folder dialog comes from your desktop, through `xdg-desktop-portal`. GNOME and KDE have it. Without it, name the folder on the command line.

### Remove magpie

- On macOS, delete `Magpie.app` and `~/Library/Application Support/Magpie`.
- On Windows, delete the folder with `magpie.exe` and `%LOCALAPPDATA%\Magpie`.
- On Linux, run `install.sh remove` from the unpacked archive, and delete `~/.local/state/magpie`.

After you delete the log, magpie can no longer undo the last run.

## Verify a download

GitHub Actions builds every release from its tag, in [build.yml](.github/workflows/build.yml), and signs what it builds with [Sigstore](https://www.sigstore.dev/). A signature names the workflow that made it and is recorded in Sigstore's public transparency log. There is no signing key that could leak.

The examples use version 0.1.0 for Linux on x86-64. Change the file name for your version and system.

With the [GitHub CLI](https://cli.github.com/), logged in with `gh auth login`, download the archive and check it:

```sh
gh release download v0.1.0 --repo heyitslks/magpie --pattern '*linux_amd64*'
gh attestation verify magpie_0.1.0_linux_amd64.tar.gz \
	--repo heyitslks/magpie \
	--signer-workflow heyitslks/magpie/.github/workflows/build.yml \
	--source-ref refs/heads/main \
	--deny-self-hosted-runners
```

It prints `Verification succeeded!` and exits 0 only if GitHub holds a provenance attestation for exactly this file, signed by that workflow. Do not open an archive that fails this check, and [report it](SECURITY.md).

The check proves which workflow built the archive, not which version it is. An older release, renamed to the file name of a newer one, passes. `magpie --version` prints the version, such as `magpie 0.1.0`. On macOS, select `Magpie.app` in the Finder and press Command-I. On Windows, open the properties of `magpie.exe`, then **Details**.

A valid signature says nothing about mistakes in the code.

### More checks

Each release has these files next to the archives:

| File | What it is |
| --- | --- |
| `SHA256SUMS` | The SHA-256 of every archive. |
| `SHA256SUMS.sigstore.json` | A cosign signature of `SHA256SUMS`. |
| `magpie_<version>_provenance.sigstore.json` | [SLSA](https://slsa.dev/) build provenance for every archive, `SHA256SUMS` and the SBOM. It records the repository, the commit, the workflow and the runner. |
| `magpie_<version>_sbom.spdx.json` | The SBOM: the code from other projects in the programs, in SPDX. |
| `magpie_<version>_sbom.sigstore.json` | An attestation that the SBOM describes every archive. |

The build runs in a reusable workflow, apart from the workflow that starts it and from the job that signs. GitHub documents this setup as meeting [SLSA v1.0 Build Level 3](https://docs.github.com/en/actions/concepts/security/artifact-attestations).

[cosign](https://github.com/sigstore/cosign) v3 checks the signature of `SHA256SUMS`, and `SHA256SUMS` then checks the archive:

```sh
cosign verify-blob SHA256SUMS \
	--bundle SHA256SUMS.sigstore.json \
	--certificate-identity https://github.com/heyitslks/magpie/.github/workflows/build.yml@refs/heads/main \
	--certificate-oidc-issuer https://token.actions.githubusercontent.com
grep -qxF "$(sha256sum magpie_0.1.0_linux_amd64.tar.gz)" SHA256SUMS && echo OK
```

The last command prints `OK` only if `SHA256SUMS` lists the archive under its file name with its checksum. On macOS, use `shasum -a 256` for `sha256sum`. On Windows, compare the output of `Get-FileHash` in PowerShell with the line in `SHA256SUMS`.

Both ways know the repository by its name. To rule out a later repository with the same name, check its numeric ID too. This prints `1515269193`:

```sh
gh attestation verify magpie_0.1.0_linux_amd64.tar.gz \
	--repo heyitslks/magpie \
	--signer-workflow heyitslks/magpie/.github/workflows/build.yml \
	--format json --jq '.[].verificationResult.signature.certificate.sourceRepositoryIdentifier'
```

In a checkout of this repository, one command runs all of these checks on a folder that holds a whole release. It needs Blood, `gh` and cosign. The release workflow runs it on the uploaded files before it publishes a release:

```sh
blood run tools -- verify 0.1.0 ~/Downloads/magpie-0.1.0
```

To check without a network, get the current keys of Sigstore with `gh attestation trusted-root > trusted_root.jsonl` on a machine that you trust, and add that file as the last argument.

### Rebuild a release

The programs are reproducible. The same tag, built with the same Blood and the same compiler, gives the same bytes. CI builds each of them twice on every change, on two machines, and compares them. To rebuild the program for Linux on x86-64, use Ubuntu 24.04 with the [packages in CONTRIBUTING.md](CONTRIBUTING.md#set-up-your-machine):

```sh
git clone https://github.com/heyitslks/magpie
cd magpie
git checkout v0.1.0
blood run tools -- build linux_amd64 dist/linux_amd64
cmp dist/linux_amd64/magpie ~/Downloads/magpie_0.1.0_linux_amd64/magpie
```

## Build

[CONTRIBUTING.md](CONTRIBUTING.md#set-up-your-machine) says what your machine needs. Then:

```sh
blood build app --release -o magpie
./magpie
```

This program is for machines like yours. `blood run tools -- build <platform> <folder>` builds with the settings of a release. The platforms are `darwin_arm64`, `windows_amd64`, `linux_amd64` and `linux_arm64`, and each one builds only on a machine of its own kind. On macOS, it makes `Magpie.app`.

## Limits

- magpie looks only at the name of a file. A picture with the name `notes.txt` goes into `txt`.
- `backup.tar.gz` goes into `gz` and not into `tar.gz`. An extension that has a space in it, or a character that Windows does not allow in names, does not count as one.
- A file that belongs to a project, such as a web page with its pictures, can stop working when its parts go into different folders. magpie does not know which files belong together. **Undo** repairs this.
- Programs that remember the old place of a file, such as a list of recent documents, do not find it after a run.
- If another program changes the folder during a run, some files may stay where they are. magpie says how many. It overwrites none of them.
- After a power cut, the last part of the log can be missing, up to about 200 moves. The files are safe in their new places, but **Undo** does not know about them.
- "Never overwrites" has one exception. Some network drives cannot refuse a move onto a name that is taken. There, magpie first takes the new name with an empty file of its own and then moves the file over it. If another program puts its own file under exactly this name in the moment between the two steps, that file is lost. A crash in that moment can leave the empty file behind.
- On FAT, exFAT and some network drives, the number by which the system knows a file can change. magpie uses that number after a crash, to find out whether the last move took place. If it has changed, that one file can stay in its subfolder after an undo.
- A subfolder that magpie made stays after an undo if something is in it. That can be a file that you put there, or `.DS_Store`, which the Finder writes.
- Only one open magpie can sort or undo at a time. A second one can show a preview, and says that another magpie is open.
- Files whose names are not valid Unicode stay where they are.
- The window is in English.

## Project

| Document | What it says |
| --- | --- |
| [CONTRIBUTING.md](CONTRIBUTING.md) | How to report a bug, build magpie and send a change. |
| [SECURITY.md](SECURITY.md) | How to report a security problem. |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | The parts of magpie, and how a run and an undo work. |
| [docs/ASSURANCE.md](docs/ASSURANCE.md) | What you can expect in terms of security, and why. |
| [ROADMAP.md](ROADMAP.md) | What magpie will and will not do. |
| [GOVERNANCE.md](GOVERNANCE.md) | Who decides, and what happens if the maintainer stops. |
| [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) | How people in the project treat each other. |

## License

magpie is licensed under the Apache License 2.0. See [LICENSE](LICENSE).

The programs also contain code from other projects, under their own licenses. These are parts of Blood's standard library, runtime and window packages, and on Linux also wgpu-native with the Rust libraries that it uses. [THIRD_PARTY_NOTICES](THIRD_PARTY_NOTICES) holds their copyright notices and license texts, and every release archive holds that file.
