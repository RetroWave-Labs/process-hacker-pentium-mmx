# Manual builds and releases

Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>.
SPDX-License-Identifier: GPL-3.0-or-later

The [release workflow](https://github.com/sherpya/process-hacker-pentium-mmx/blob/v2.39-pentium-mmx/.github/workflows/release.yml) runs only through
`workflow_dispatch`. Pushing commits or tags does not start a build or publish
a release. The workflow file must be present on the repository's default branch
before GitHub offers **Run workflow**.

## Build environment

The build job uses a digest-pinned Debian Bookworm container on an Ubuntu runner.
It installs Bookworm's MinGW GCC 12 toolchain, CMake, Ninja, Python, GNU make,
Wine with 32-bit support, innoextract, ZIP and Node.js for JavaScript actions under
`act`. Debian's Bookworm package repositories
provide package updates; installed package versions are recorded in `build-info.txt`.
This fixes the toolchain family rather than promising byte-identical rebuilds.

Inno Setup 5.6.1 Unicode is downloaded from the official site and checked against
its SHA-256 before extraction. Wine runs `ISCC.exe` and the tests without
`DISPLAY` or Xvfb. The build uses the same CMake preset as a local cross build,
including its pinned MinGW-w64 CRT sources.

The workflow checks the executable's PE versions and Pentium MMX instruction
baseline, runs both test suites under Wine, and compares the installer payload
with the staged application and documentation. XP reference DLLs are not bundled
in CI; the optional export audit is available locally with `PH_XP_DLL_DIR`.

## Download a build

1. Open **Actions → Build Pentium MMX release → Run workflow**.
2. Select the branch containing the intended source commit.
3. Leave **Create a draft release** unchecked. The tag input is ignored in this mode.
4. Start the run and wait for it to succeed.
5. Download `processhacker-2.39-pentium-mmx` from the run's **Artifacts** section.

The artifact contains the setup, binary ZIP, `SHA256SUMS` and `build-info.txt`.
Actions artifacts require a GitHub login to download and expire according to the
repository's retention settings (90 days by default).

## Create a public release

1. Run the workflow with **Create a draft release** checked.
2. Enter an unused tag such as `v2.39-pentium-mmx-r1`; increment the revision for
   subsequent builds. The release script refuses to reuse an existing tag.
3. After the build succeeds, the release job downloads that exact artifact,
   checks its hashes and source commit, and creates a draft with the four files.
4. Open **Releases**, review the draft and its files, edit the notes if needed,
   and click **Publish release**.

The release targets the commit selected when the workflow started, even if the
branch advances during the build. The packaging revision is part of the release
tag; the application version remains 2.39. The workflow never overwrites an
existing release or uploads new files to it.

Published release assets are the normal public binary downloads. GitHub also
provides **Source code** ZIP/tar archives; those contain the tagged source tree,
not compiled executables. Assets can be downloaded independently of the temporary
Actions artifact.

No personal access token is needed on GitHub: only the release job receives
`contents: write` through the automatic `GITHUB_TOKEN`. The build job has read-only
repository permissions. See GitHub's documentation on
[releases](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases),
[workflow artifacts](https://docs.github.com/en/actions/how-tos/manage-workflow-runs/download-workflow-artifacts)
and [manual workflows](https://docs.github.com/en/actions/reference/workflows-and-actions/workflow-syntax#onworkflow_dispatch).

## Test locally with act

With Docker and `act` installed, run from the repository root:

```sh
act workflow_dispatch -W .github/workflows/release.yml -j build \
  --input create_release=false \
  --artifact-server-path "$PWD/build/cmake-act-artifacts"
```

`act` uses the workflow's Bookworm job container. Enable its local artifact server
as shown to exercise the real upload step and retain the downloadable files.
The command selects only the build job; it does not create remote releases and
does not require a GitHub token for this public repository. See the
[act artifact documentation](https://nektosact.com/usage/index.html#action-artifacts).

To run the same build script directly in a Bookworm environment with the listed
dependencies installed:

```sh
bash build/ci/build-pentium-mmx.sh
```

Output files are in `build/cmake-mingw/dist/`. The script also accepts
`PH_BUILD_JOBS`, `WINEPREFIX` and the optional `PH_XP_DLL_DIR`.
