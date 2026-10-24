# Building Liberty's Shadows 2.1.0

Use Windows with an x86 MSVC Native Tools command prompt, a C++23-capable
Visual Studio toolchain, CMake 3.24+, Ninja, Python 3 and d3dcompiler_47.dll.
Run Build.cmd from this extracted package. No original workspace is required.
The script permits local shader generation through LS_BACKGROUND_LOCAL278=1.

Outputs are build/OnyxOak.ExtraNightShadows.asi and
build/release-shaders/deferred_lighting.fxc. Install them with the matching
player-package INI and unchanged caster shaders from shader-source/casters.
The intermediate build/proxy278/deferred_lighting.fxc is the base for the
final receiver append step; use the release-shaders output for this version.

To build all regression executables: cmake --build build --parallel 2.
Run python -B RunTests.py --build build for independent test working folders.
Binary-contract checks require user-supplied fixtures via CMake cache paths:
COMPAT199_GAME, COMPAT199_FUSION (5.1.1), COMPAT199_VOLUME (2.00),
COMPAT218_FUSION (5.1.2), COMPAT213_FUSION510 and COMPAT213_FUSION501.
Pass -DNAME=path arguments to Build.cmd or configure manually. Fixtures are
not distributed. Some device tests require a suitable Direct3D environment.

shader contains the supplemental fallback generator and retained assembly inputs.
shader-source/headlight-filter contains the isolated additional receiver assembly
and append recipe. shader-source/world-local contains the original world-material
sources/assembly and tools; scenery-fade and vehicle-fallback retain the base
receiver source chain. Upstream attribution and dependency licenses are retained.
