# Third-party notices

Original AI Pathing Freeze Fix material in this release for which cashboxs has authority to license is licensed under GPL-3.0-only, with the applicable Section 7 additional terms described in [ADDITIONAL_TERMS.md](ADDITIONAL_TERMS.md). Third-party materials retain their own copyright notices, licenses and applicable additional permissions.

## CommonLibSSE-NG

- Version: 12.1.0
- Revision: `8ffc2b74af015f837de53cc02b0cb470a15678e4`
- Integration: static linking
- License: GPL-3.0-or-later with upstream additional permissions
- Source: https://github.com/alandtse/CommonLibSSE-NG/tree/8ffc2b74af015f837de53cc02b0cb470a15678e4

See [COPYING.txt](licenses/CommonLibSSE-NG/COPYING.txt), [EXCEPTIONS.md](licenses/CommonLibSSE-NG/EXCEPTIONS.md) and [SOURCE.md](licenses/CommonLibSSE-NG/SOURCE.md). The upstream license and exceptions are not changed by the license of the original project material.

## Runtime interoperability

Skyrim and SKSE are independent runtime components. Compatibility references do not imply endorsement. This plugin does not use SKSE Menu Framework.

## Build dependencies and corresponding source

The CMake configuration imports CommonLibSSE-NG and links spdlog and DirectXTK, with fmt resolved through the package configuration. The dependency manifest is [vcpkg.json](vcpkg.json). Exact linked components and resolved versions depend on the SDK used for the build.

Corresponding source for a distributed binary must include the applicable project and dependency source, required build and installation scripts, local modifications, and applicable license and copyright notices, in accordance with their respective terms and GPLv3. See [BUILD.md](BUILD.md) for the SDK configuration and current reproducibility limits. The exact resolved SDK dependency notices and complete bootstrap records are not included in this source tree.
