# LSFG native integration notices

This directory contains source code from these independently licensed
projects:

- `third_party/framegen`: lsfg-vk Android frame-generation backend, pinned
  from commit `3e89e5439a98f55d5acb003d20039426ab24e69c`, MIT license. See
  `third_party/framegen/LICENSE.md`.
- `third_party/volk.c` and `third_party/volk.h`: volk, MIT license. See
  `third_party/LICENSE.md`.
- `third_party/pe-parse`: pe-parse, MIT license. See
  `third_party/pe-parse/LICENSE`.

Lossless Scaling, `Lossless.dll`, and its shader bytecode are proprietary and
are not included in this repository or its APK. At the user's request, the app
can read a DLL from the user's purchased installation, extract the required
precompiled shaders into private app storage, and delete its temporary DLL
copy immediately.
