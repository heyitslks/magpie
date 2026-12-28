# Security

## Report a vulnerability

Report it privately through GitHub: on the [Security tab](https://github.com/heyitslks/magpie/security) of this repository, choose **Report a vulnerability**. Only the maintainers see the report. Please do not open a public issue.

Say what an attacker can do, and include the magpie version, your system, and the steps or the folder that show the problem. The [log of the last run](README.md#undo) helps if files moved wrongly. It holds the names of your files, so remove what others must not see.

## What happens to a report

1. The maintainer answers in the private advisory within 14 days, and says whether the report is confirmed.
2. The maintainer and the reporter work on the fix in the private advisory. A fix comes with a test that fails without it.
3. The fix is released as a new version. The release notes name the fix.
4. The maintainer publishes the advisory after the release. The advisory credits the reporter by name, unless the reporter asks to stay anonymous.

If a report is not a vulnerability under the scope below, the maintainer says why, and the reporter can open a public issue.

## Supported versions

Only the latest release gets fixes. magpie has no settings, so upgrading means replacing the program. A new version can undo the last run of the version before it. If a release cannot, its notes say so.

## Scope

[The security assurance case](docs/ASSURANCE.md) states what you can and cannot expect from magpie, the threat model, and why magpie meets its requirements.

These count as vulnerabilities:

- A run or an undo overwrites or deletes a file, or loses it in another way. The one known exception, on some network drives, is under [Limits](README.md#limits).
- magpie moves a file before the move is in the log, so that an undo does not know about it.
- The name of a file or a folder, a link, or a damaged log makes magpie move something outside of the folder that the user chose, or crash or hang.
- magpie sorts a place that belongs to the operating system.
- magpie uses the network, starts another program, or reads what is in a file of the user. The session bus and the screen of the desktop, which magpie talks to on Linux, do not count as the network.
- A release archive whose signature or provenance verifies, as the README describes, but that was not built by this repository's release workflow.

These do not, because the README's [Limits](README.md#limits) section or the assurance case states them:

- Another program that runs with the rights of the user changes the folder or the log while magpie works.
- A power cut loses the last part of the log.
- A project stops working because its files are in other folders now.
