# Current experimental PKG build

This document tracks the package build for the `feature/bx-diagnostics` pull request.

The `native-transport.yml` workflow is the authoritative build: it compiles the stream payload, embeds the current stream v16 ELF in the standalone BRPM00002 installer, runs OpenOrbis `pkg_validate`, and uploads `bx-native-remoteplay-transport-untested`.

A successful CI build is not a substitute for testing installation and streaming on physical PS4 hardware.
