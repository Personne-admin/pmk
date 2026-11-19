#!/usr/bin/env bash
set -euo pipefail

SUPPORTED_BROWSERS=(librewolf firefox chromium)

BROWSER=""
for bin in "${SUPPORTED_BROWSERS[@]}"; do
	if command -v "$bin" >/dev/null 2>&1; then
		BROWSER="$bin"
		break
	fi
done

if [[ -z "$BROWSER" ]]; then
	echo "No supported browser for asset generation found!" >&2
	echo "Please install one of the following; librewolf, firefox, chromium" >&2
	exit 1
fi

PROFILE_LIGHT=$(mktemp -d)
PROFILE_DARK=$(mktemp -d)
trap 'rm -rf "$PROFILE_LIGHT" "$PROFILE_DARK"' EXIT

generate() {
	local profile_dir="$1"
	local output_file="$2"
	local target_url="$3"

	case "$BROWSER" in
	librewolf | firefox)
		"$BROWSER" --headless --no-remote \
			--profile "$profile_dir" \
			--screenshot "$output_file" \
			--window-size=2000,640 \
			"$target_url"
		;;
	chromium)
		"$BROWSER" --headless \
			--user-data-dir="$profile_dir" \
			--screenshot="$output_file" \
			--window-size=2000,640 \
			--hide-scrollbars \
			"$target_url"
		;;
	esac
}

generate "$PROFILE_LIGHT" "$PWD/model-bars.png" "file://$PWD/model-bars.html"
generate "$PROFILE_DARK" "$PWD/model-bars-dark.png" "file://$PWD/model-bars.html?theme=dark"
