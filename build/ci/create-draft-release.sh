#!/usr/bin/env bash
# Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
# SPDX-License-Identifier: GPL-3.0-or-later

set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/../.."

: "${GH_REPO:?Set GH_REPO to the owner/repository name}"
: "${GITHUB_SHA:?Set GITHUB_SHA to the built source commit}"
: "${RELEASE_TAG:?Set RELEASE_TAG to a new release tag}"
if [[ ! "$RELEASE_TAG" =~ ^v2\.39-pentium-mmx-r[1-9][0-9]*$ ]]; then
    echo 'Use a new tag such as v2.39-pentium-mmx-r1.' >&2
    exit 1
fi

dist_dir="$PWD/build/cmake-mingw/dist"
(
    cd "$dist_dir"
    sha256sum --check SHA256SUMS
)
source_commit_line="$(head -n 1 "$dist_dir/build-info.txt")"
source_commit="${source_commit_line#Source commit: }"
if [[ "$source_commit_line" != 'Source commit: '* || -z "$source_commit" ]]; then
    echo 'build-info.txt has no source commit; rebuild the artifact before releasing it.' >&2
    exit 1
fi
if [[ "$source_commit" != "$GITHUB_SHA" ]]; then
    printf 'The downloaded binaries were built from %s; the selected source commit is %s.\n' \
        "$source_commit" "$GITHUB_SHA" >&2
    exit 1
fi

# Refuse to reuse tags, so a release cannot accidentally describe other sources.
existing_ref="$(gh api "repos/$GH_REPO/git/matching-refs/tags/$RELEASE_TAG" \
    --jq ".[] | select(.ref == \"refs/tags/$RELEASE_TAG\") | .ref")"
if [[ -n "$existing_ref" ]]; then
    echo "The tag $RELEASE_TAG already exists; choose a new revision." >&2
    exit 1
fi

notes="$(mktemp)"
trap 'rm -f "$notes"' EXIT
cat > "$notes" <<'EOF'
Process Hacker 2.39 for Windows XP x86 and Pentium MMX processors.

- `processhacker-2.39-pentium-mmx-setup.exe`: Inno Setup installer.
- `processhacker-2.39-pentium-mmx-bin.zip`: application and documentation.
- `SHA256SUMS`: checksums for the downloads.
- `build-info.txt`: source commit and toolchain versions.

Built on Debian Bookworm with MinGW GCC 12 and Inno Setup 5.6.1 Unicode.
The build passes the Pentium MMX instruction check and both test suites under
Wine without a display. CI does not include proprietary Windows XP reference DLLs.
EOF
printf '\nSource commit: https://github.com/%s/commit/%s\n' \
    "$GH_REPO" "$GITHUB_SHA" >> "$notes"
gh release create "$RELEASE_TAG" \
    "$dist_dir/processhacker-2.39-pentium-mmx-setup.exe" \
    "$dist_dir/processhacker-2.39-pentium-mmx-bin.zip" \
    "$dist_dir/SHA256SUMS" "$dist_dir/build-info.txt" \
    --repo "$GH_REPO" --target "$GITHUB_SHA" --draft \
    --title "Process Hacker 2.39 Pentium MMX ($RELEASE_TAG)" \
    --notes-file "$notes"
