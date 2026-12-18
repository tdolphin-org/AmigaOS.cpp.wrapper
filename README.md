# AmigaOS.cpp.wrapper

AmigaOS/MorphOS/AROS OS Related (Libraries, Devices, Resources, etc.) C++ Wrapper Classes is a C++17-based set of wrappers designed to simplify interaction with various core and external components of AmigaOS, MorphOS, and AROS. This collection of classes provides object-oriented interfaces for OS elements such as devices, system libraries, and other essential resources. By encapsulating these components in modern C++ abstractions, the wrappers improve code clarity, maintainability, and type safety, allowing developers to work more seamlessly with OS-level functionalities while leveraging the expressive power of C++.

___
## What this project builds

This project builds **exactly one artifact**: the `libamiga_std_light.a` static
library (`wrappers/src/amiga_std_light/*.cpp`).

The other sources of this repo (`wrappers/src/AOS/`, `wrappers/src/Core/`,
`wrappers/src/std/`, `mui.hpp`) are **not** compiled here. Downstream projects
compile them from their own Makefiles, pulling the sources in by path. For
example `AmigaOS.MUI.cpp.wrapper` compiles the sibling `AOS` and `Core` modules
directly:

```makefile
AOSCPP_PATH = ../../AmigaOS.cpp.wrapper
AOS_WRAPPER_MODULES = Core AOS
# then $(wildcard …/src/<module>/*.cpp) compiled with the project's own CPPC/AR
```

The platform-independent PCI vendor lookup is in `wrappers/src/PCI/`; downstream
projects using it should also compile that module's source.

So this repo's `wrappers/Makefile` only needs the two tools that build
`amiga_std_light` (`$(CPPC)` and `$(AR)`); all other requirements are owned by
the consuming project.

___
## Requirements for build

### MorphOS compilation (native, on MorphOS)
- MorphOS SDK 3.18+ (native `g++`/`ar`)
- Build: `make morphos_ppc`

### Linux cross compilation for AmigaOS
- [bebbo/amiga-gcc](https://codeberg.org/bebbo/amiga-gcc) toolchain
  (`m68k-amigaos-g++` / `m68k-amigaos-ar`)
- Build: `make cross_amigaos_m68k`

### Linux cross compilation for MorphOS

- MorphOS cross SDK setup (see
  [Morph zone thread](https://morph.zone/modules/newbb_plus/viewtopic.php?topic_id=13308&forum=12)),
  providing `ppc-morphos-g++` / `ppc-morphos-ar`
- Build: `make cross_morphos_ppc`

### Linux cross compilation for AROS

Build the AROS cross-compiler + hosted AROS first. For x86_64 use the stable
**ABIv11** tree. The 32-bit `linux-i386` target is built separately:

- [AROS stable sources](https://github.com/deadwood2/AROS) + `scripts/rebuild.sh` - see [AROS Getting Started](https://elwis.github.io/aros-getting-started/docs/01-build-environment.html)
- System dependencies: `sudo apt install gcc g++ make git flex bison gawk python3 python3-mako libx11-dev libpng-dev genisoimage cmake curl nasm autoconf automake libxext-dev liblzo2-dev libxxf86vm-dev libsdl1.2-dev byacc yasm xorriso mtools`

AROS does **not** ship with a fixed install location and its cross-compilers have
no built-in `--sysroot` (otherwise they pick up host Linux headers). To make the
environment machine-independent, map each AROS build onto a conventional
architecture-specific location (symlinks + `--sysroot`-baking compiler wrappers),
in the same spirit as `/opt/amiga` (m68k) and the MorphOS SDK:

```sh
sudo /bin/sh tools/install-aros-cross.sh --arch x86 \
  --toolchain /path/to/aros-toolchain-i386 \
  --sysroot /path/to/aros-linux-i386/bin/linux-i386/AROS/Development \
  /path/to/your/arosbuilds
sudo /bin/sh tools/install-aros-cross.sh --arch x86_64 /path/to/your/x86_64-arosbuilds
echo 'export PATH=/opt/aros/bin:/opt/aros64/bin:$PATH' >> ~/.bashrc && source ~/.bashrc
```

For `linux-i386`, use `AROS/scripts/gimmearos-ext.sh`: select i386 in the
toolchain configure/build steps, then select and build `linux-i386` in the AROS
configure/build steps. That script installs the compiler separately (by default
under `~/aros-toolchain-i386`) and produces the sysroot under
`aros-linux-i386/bin/linux-i386/AROS/Development`, so pass both paths to the
installer as shown above. The compiler prefix is `i386-aros`.

Run the installer once for each available architecture (not before every
`make`); re-run it only if the corresponding toolchain or sysroot moves. The
x86 sysroot defaults to `/opt/aros/Development`, and x86_64 defaults to
`/opt/aros64/Development`. They can be overridden per build:

```sh
make cross_aros_x86                                # AROS_SYSROOT=/opt/aros/Development
make cross_aros_x86 AROS_SYSROOT=/custom/path
make cross_aros_x86_64                             # AROS_64_SYSROOT=/opt/aros64/Development
make cross_aros_x86_64 AROS_64_SYSROOT=/custom/path
```
