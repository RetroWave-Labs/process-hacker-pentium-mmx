#!/usr/bin/env bash
# Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
# SPDX-License-Identifier: GPL-3.0-or-later

set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/../.."

# Container checkouts may belong to the host runner's UID. Trust only this
# checkout for this command, and fail before compiling if Git cannot read HEAD.
source_commit="$(git -c "safe.directory=$PWD" rev-parse --verify 'HEAD^{commit}')"
if [[ -n "${GITHUB_SHA:-}" && "$source_commit" != "$GITHUB_SHA" ]]; then
    printf 'Source checkout commit %s does not match GITHUB_SHA %s.\n' \
        "$source_commit" "$GITHUB_SHA" >&2
    exit 1
fi

# ISCC and the console tests work without an X server, including on a fresh prefix.
unset DISPLAY WAYLAND_DISPLAY
export WINEDEBUG=-all
export WINEDLLOVERRIDES='mscoree,mshtml='
export WINEPREFIX="${WINEPREFIX:-$PWD/build/cmake-mingw/wine-prefix}"
mkdir -p "$WINEPREFIX"

case "$(i686-w64-mingw32-gcc -dumpversion)" in
    12*) ;;
    *) echo 'This release build requires the Bookworm MinGW GCC 12 toolchain.' >&2; exit 1 ;;
esac

build_dir="$PWD/build/cmake-mingw"
tools_dir="$build_dir/tools"
inno_installer="$PWD/third_party/innosetup/innosetup-5.6.1-unicode.exe"
inno_dir="$tools_dir/inno-5.6.1"
dist_dir="$build_dir/dist"
package_name=processhacker-2.39-pentium-mmx
mkdir -p "$tools_dir" "$dist_dir"

# Use the vendored, unmodified installer rather than downloading it during CI.
printf '%s  %s\n' \
    27d49e9bc769e9d1b214c153011978db90dc01c2acd1ddcd9ed7b3fe3b96b538 \
    "$inno_installer" | sha256sum --check
innoextract --silent --output-dir "$inno_dir" "$inno_installer"

cmake --fresh --preset mingw-pentium-mmx \
    -DCMAKE_CROSSCOMPILING_EMULATOR=wine \
    -DPH_ISCC="$inno_dir/app/ISCC.exe" \
    -DPH_XP_DLL_DIR="${PH_XP_DLL_DIR:-}"
cmake --build --preset mingw-pentium-mmx -j"${PH_BUILD_JOBS:-2}"
cmake --build "$build_dir" --target check-pentium-mmx
ctest --test-dir "$build_dir" --output-on-failure --timeout 120
cmake --build "$build_dir" --target installer

package_dir="$(mktemp -d "$build_dir/package.XXXXXX")"
trap 'rm -rf "$package_dir"' EXIT
cmake --install "$build_dir" --prefix "$package_dir/stage"
cp "$build_dir/installer/$package_name-setup.exe" "$dist_dir/"
(
    cd "$package_dir/stage"
    zip -9 "$package_dir/$package_name-bin.zip" ./*
)
mv "$package_dir/$package_name-bin.zip" "$dist_dir/"

# Check what will actually be distributed, rather than only the build tree.
innoextract --silent --output-dir "$package_dir/extracted" \
    "$dist_dir/$package_name-setup.exe"
for file in "$package_dir/stage/"*; do
    cmp "$file" "$package_dir/extracted/app/$(basename "$file")"
done

{
    printf 'Source commit: %s\n' "$source_commit"
    printf 'Target: Windows XP x86 / Pentium MMX / x87 / no SSE or SSE2\n'
    printf 'Installer compiler: Inno Setup 5.6.1 Unicode\n\n'
    cat /etc/os-release
    printf '\n'
    i686-w64-mingw32-gcc --version
    printf '\n'
    dpkg-query -W gcc-mingw-w64-i686 mingw-w64-i686-dev binutils-mingw-w64-i686
    printf '\n'
    cmake --version
    wine --version
} > "$dist_dir/build-info.txt"
(
    cd "$dist_dir"
    sha256sum "$package_name-setup.exe" "$package_name-bin.zip" build-info.txt > SHA256SUMS
)
printf '\nRelease files: %s\n' "$dist_dir"
