# BX Native transport build request

This file intentionally triggers the existing `native-transport.yml` pull-request build for `feature/bx-diagnostics`.

The build must compile the current stream payload, embed it in `IV0000-BRPM00002_00-BXNATIVESTREAM01.pkg`, run OpenOrbis `pkg_validate`, and upload the resulting experimental package artifact. This is a CI build request only; it does not claim PS4 hardware validation or publish a release.
