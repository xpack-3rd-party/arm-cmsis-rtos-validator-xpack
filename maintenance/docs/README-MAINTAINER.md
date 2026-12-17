[![GitHub issues](https://img.shields.io/github/issues/xpack-3rd-party/arm-cmsis-rtos-validator-xpack.svg)](https://github.com/xpack-3rd-party/arm-cmsis-rtos-validator-xpack/issues/)
[![GitHub pulls](https://img.shields.io/github/issues-pr/xpack-3rd-party/arm-cmsis-rtos-validator-xpack.svg)](https://github.com/xpack-3rd-party/arm-cmsis-rtos-validator-xpack/pulls)

# Maintainer info

## Project repository

The project is hosted on GitHub:

- <https://github.com/xpack-3rd-party/arm-cmsis-rtos-validator-xpack.git>

To clone the stable branch (`xpack`), run the following commands in a
terminal (on Windows use the _Git Bash_ console):

```sh
rm -rf ~/Work/xpack-3rd-party/arm-cmsis-rtos-validator-xpack.git && \
mkdir -p ~/Work/xpack-3rd-party && \
git clone \
  https://github.com/xpack-3rd-party/arm-cmsis-rtos-validator-xpack.git \
  ~/Work/xpack-3rd-party/arm-cmsis-rtos-validator-xpack.git
```

For development purposes, clone the `xpack-development` branch:

```sh
rm -rf ~/Work/xpack-3rd-party/arm-cmsis-rtos-validator-xpack.git && \
mkdir -p ~/Work/xpack-3rd-party && \
git clone \
  --branch xpack-development \
  https://github.com/xpack-3rd-party/arm-cmsis-rtos-validator-xpack.git \
  ~/Work/xpack-3rd-party/arm-cmsis-rtos-validator-xpack.git
```

## Prerequisites

A recent [xpm](https://xpack.github.io/xpm/), which is a portable
[Node.js](https://nodejs.org/) command line application.

## How to make new releases

### Release schedule

There are no fixed releases, the project aims to follow the upstream releases.

### Check Git

In the `xpack-3rd-party/arm-cmsis-rtos-validator-xpack` Git repo:

- switch to the `xpack-development` branch
- if needed, merge the `xpack` branch

There is no need to add a tag here; it will be added when the release is created.

### Increase the version

Determine the upstream version (like `1.0.0`)

- <https://arm-software.github.io/CMSIS_5/RTOS/html/rtosValidation.html>

Update the `package.json` file; add an extra digit in the
pre-release field, and initially also add `.pre`,
for example `1.0.0-6.pre`.

### Fix possible open issues

Check GitHub issues and pull requests:

- <https://github.com/xpack-3rd-party/arm-cmsis-rtos-validator-xpack/issues/>

and fix them; assign them to a milestone (like `1.0.0-6`).

### Regenerate `CMakeLists.txt`

The top `CMakeLists.txt` is generated from `xcdl-package.jsonc`; do
not edit it. After changing the sources, the include folders, or the
definitions, run `xpm run xcdl-export` and commit the changes.

### Update `README-MAINTAINER.md`

Update the `README-MAINTAINER.md` file to reflect the changes
related to the new version.

### Update `CHANGELOG-XPACK.md`

- run `npm run update-changelog`, which adds to `CHANGELOG-XPACK.md`
  the commits more recent than the latest one already listed, as
  `- <hash> <subject>` items, under a `## <date>` heading
- open the `CHANGELOG-XPACK.md` file, and check if all previous fixed
  issues are in; edit the items if needed
- commit with a message like _prepare v1.0.0-6_

### Push changes

- commit and push

### Commit the new version

- select the `xpack-development` branch
- commit all changes
- run `npm run npm-pack` and check the listed content, which should
  include only `package.json`, `README.md`, `LICENSE.pdf`,
  `CHANGELOG-XPACK.md`, `ARM.CMSIS-RTOS_Validation.pdsc`,
  `CMakeLists.txt`, `xcdl-package.jsonc`, and the `cmsis-plus/`,
  `Include/`, and `Source/` folders; if other files are listed, adjust
  `.npmignore`
- `npm version 1.0.0-6`
- the `postversion` npm script should push the branches and the tags
  to GitHub

### Update the repo

When the package is considered stable:

- with a Git client (VS Code is fine)
- merge `xpack-development` into `xpack`
- push to GitHub
- select `xpack-development`
