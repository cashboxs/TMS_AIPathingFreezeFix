# Changelog

## 2.0 (DLL build 2.0.1)

- Migrated to CommonLibSSE-NG 12.1.0 with a single SE/AE x64 build.
- Added Skyrim AE 1.7.104 support.
- Enabled experimental GOG AE 1.6.1179 support using the existing AE scanner.
- Retained SE 1.5.97 and AE 1.6.1170 support.
- Switched to CommonLibSSE-NG logging and trampoline initialization; retained startup validation and repair diagnostics.
- Preserved the original repair condition, machine-code matching and hook safety checks.

See [README.md](README.md#compatibility) for validation status and requirements.
