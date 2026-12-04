# AI Pathing Freeze Fix

An SKSE plugin that prevents a specific AI pathing hard freeze by replacing non-finite stale direction output after a failed native calculation. Normal results and the original return value are preserved.

## Requirements and compatibility

- Matching SKSE and Address Library for SKSE Plugins.
- Skyrim SE/AE (x64); GOG and untested runtimes are experimental. VR is not supported.
- Install `TMS_AIPathingFreezeFix.dll` in `Data/SKSE/Plugins/`.

Runtime machine-code validation is required before installing the hook. This is not a universal freeze fix.

## Source and license

Build 2.0.2. See [BUILD.md](BUILD.md) for build configuration and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for dependency sources and licenses.

Original project material: GPL-3.0-only. See [LICENSE](LICENSE), [COPYRIGHT.md](COPYRIGHT.md) and [ADDITIONAL_TERMS.md](ADDITIONAL_TERMS.md).

Provided as is, without any commitment to maintenance, updates or technical support.

Credits: [Worker Spin Lock Fix](https://www.nexusmods.com/skyrimspecialedition/mods/180884) (diagnostic tools) and SkyTEST Realistic Animals Lite ESL (test workload).
