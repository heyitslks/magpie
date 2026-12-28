#!/bin/sh
# Copyright the magpie contributors.
# SPDX-License-Identifier: Apache-2.0

# Install magpie for the user who runs this, or remove it with `./install.sh remove`.
set -eu
umask 022
CDPATH='' cd -- "$(dirname -- "$0")"

data=${XDG_DATA_HOME:-$HOME/.local/share}
program=$HOME/.local/bin/magpie
entry=$data/applications/magpie.desktop
icon=$data/icons/hicolor/512x512/apps/magpie.png

case "${1-}" in
"")
	mkdir -p "$(dirname "$program")" "$(dirname "$entry")" "$(dirname "$icon")"
	install -m 755 magpie "$program"
	install -m 644 magpie.png "$icon"
	# A menu does not know the folders that a shell has in its PATH.
	awk -v program="$program" '/^Exec=/ { print "Exec=\"" program "\""; next } { print }' magpie.desktop >"$entry"
	echo "installed $program, and Magpie in the menu"
	;;
remove)
	rm -f "$program" "$entry" "$icon"
	echo "removed magpie"
	;;
*)
	echo "Usage: ./install.sh [remove]" >&2
	exit 1
	;;
esac
