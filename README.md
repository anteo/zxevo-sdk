# zxevo-sdk

[![English](https://img.shields.io/badge/lang-en-blue.svg)](README.md)
[![Русский](https://img.shields.io/badge/lang-ru-green.svg)](README.ru.md)

| [BaseConf · Night Train](lib/baseconf/README.en.md)                                  | [TSConf · Moon Run](lib/tsconf/README.en.md)                                                              |
| ------------------------------------------------------------------------------------ | --------------------------------------------------------------------------------------------------------- |
| ![Night railway scene in ATM 320](lib/baseconf/examples/screenshots/night_train.png) | ![A hardware sprite flies over a tiled lunar landscape](lib/tsconf/examples/sdk/screenshots/moon_run.png) |

A C and Z80 assembly SDK for ZX Evolution applications on BaseConf and TSConf. It includes shared
APIs, BASIC 48 examples, and tests that run in ZEsarUX.

## Hardware and APIs

- **Both configurations** share console and graphics APIs, RAM page allocation and a banked heap,
  CPU clock and interrupt control, PT3 playback and Covox output, Kempston mouse, RTC and PS/2,
  UART, and low-level access to SD, Nemo IDE and Beta Disk.
  [Shared modules](lib/common/README.en.md)
- **BaseConf** supports the ZX, ZX Multicolor, Pentagon 16-color, ATM 320 and ATM 640 graphics
  modes, plus ATM and Evo 80×25 hardware text. Its hardware APIs cover the two memory maps, RAM and
  Flash mapping, palettes, NewIRQ, ERS ROM services and the floppy emulator overlay.
  [BaseConf modules](lib/baseconf/README.en.md)
- **TSConf** supports ZX graphics, 16- and 256-color packed graphics and hardware text. Its APIs
  cover hardware scrolling, tile layers and sprites, DMA, paging and cache control, raster
  interrupts, Kempston joystick, FDDVirt and TS-BIOS FAT services. Extension modules cover Copper,
  FDR, FT812, ZiFi and ZiFi32 on builds that provide the corresponding hardware.
  [TSConf modules](lib/tsconf/README.en.md)

## Quick start

Build both libraries with GNU Make, z88dk (SDCC and classic library), and
Python 3.10 or later for EXX.

```sh
export PATH="/path/to/z88dk/bin:$PATH"
export ZCCCFG="/path/to/z88dk/lib/config"
make
```

Make initializes the pinned EXX submodule in `upstream/exx`. The library build
translates `.exx` sources into z88dk assembly in the build directory and archives
the resulting objects with the C and ASM objects.
[EXX language guide](https://github.com/anteo/exx/blob/main/MANUAL.md)

Run `make examples` to build the BASIC 48 TAPs or `make test` to run the emulator suites. See the
[example launch instructions](lib/common/README.en.md#basic-48-startup-profile) and
[test setup](tools/test_runner/README.en.md#running-the-suites).

### Build ZEsarUX

`make emulator` initializes the pinned [upstream ZEsarUX](upstream/zesarux), applies the active
[patch series](zesarux/patches), and builds `zesarux/build/source/src/zesarux` with a native C
compiler and Python 3. The SDK runners prefer this build when available. Use
`ZESARUX=/path/to/zesarux` to select another executable.

The build uses the upstream ROMs by default. Set `ROM=/path/to/ZXEVO.ROM` to use one ROM for both
BaseConf and TSConf, `ZESARUX_BUILD_DIR` to select the build directory, and
`ZESARUX_CONFIGURE_FLAGS` to pass options to `configure`. The experimental patches are kept in
`zesarux/patches/experimental`.

`ZESARUX_EXTRA_PATCH_DIR` appends a patch series after the SDK patches. `ZESARUX_OVERLAY_DIR`
supplies files to copy over the prepared source tree before configuring the build.
[Upstream preparation tool](tools/upstream/prepare.py)

## Use the SDK in an application

Set `ZXEVO_SDK_PATH` to the absolute path to the SDK checkout. In the application Makefile, include
`$(ZXEVO_SDK_PATH)/lib/baseconf/baseconf.mk` or `$(ZXEVO_SDK_PATH)/lib/tsconf/tsconf.mk`. The
fragment supplies the target configuration, include paths, library path, and ABI flags.

Include `<zx/version.h>` to read the version macros at compile time or call `zx_sdk_version()` to
get the linked SDK's version string.

Before building an application, decide who prepares its environment, how it receives control and
what happens when it exits. When BASIC 48 calls a program, for example, startup saves the BASIC
stack pointer and registers needed for the return. On exit it restores them and hands control back
to the interpreter. This startup code (`crt0` in z88dk) also prepares the C runtime and calls
`main()`. The SDK's CRTs call `zx_init()` before `main()` and `zx_shutdown()` on exit by default.

- **Default Z80 CRT.** Both `BASECONF_APP_FLAGS` and `TSCONF_APP_FLAGS` select the shared
  `z80_crt0.asm`. Use it for a standalone program entered by your loader or firmware. Set the load
  address, stack and interrupts to match that environment. By default, the program stops when
  `main()` returns.
- **BASIC 48.** Use `BASECONF_BASIC48_FLAGS` or `TSCONF_BASIC48_FLAGS` to select `-subtype=basic48`.
  Add `-create-app` for a TAP you can launch with `LOAD ""`. The BASIC loader loads the code and
  calls it via `RANDOMIZE USR`. If the application changes memory mappings or interrupts, restore
  the BASIC environment before returning.
- **Custom CRT or no CRT.** Add `-crt0=path/to/crt0.asm` to the target's `*_APP_FLAGS` to select
  your own CRT. Use `--no-crt` to link with an entry point supplied by your application or loader.
  The startup code is then responsible for the stack, C runtime and any SDK setup the application
  needs.

For these TAP builds, `-create-app` runs appmake after linking. The standard BASIC 48 TAP uses one
flat image. Use the SDK's appmake targets to load sections into separate RAM pages.
[TAP packaging](tools/appmake/README.en.md)

[BaseConf guide](lib/baseconf/README.en.md) · [TSConf guide](lib/tsconf/README.en.md) ·
[Shared APIs and BASIC 48 startup](lib/common/README.en.md)

## CLion

Open the application's Makefile as a Makefile project. Under **Settings → Build, Execution,
Deployment → Toolchains → Custom Compiler**, enable **Use custom compiler config** and select
[tools/clion/z88dk-sdcc.yaml](tools/clion/z88dk-sdcc.yaml) from the SDK checkout. Select the z88dk
installation's `bin/zcc` as the C compiler, set `PATH` and `ZCCCFG` as in Quick start, and reload
the Makefile project.

BaseConf and TSConf projects can point to the same file. CLion locates the classic C headers
relative to `zcc`. The SDK's `BASECONF_APP_FLAGS` and `TSCONF_APP_FLAGS` supply the SDK include
paths and the target macro for each compile command. If you assemble your own flags, pass
`-D__BASECONF` or `-D__TSCONF` alongside the matching target's include paths so the editor can
resolve target-specific `#if` branches.

To edit the SDK's own examples, load the root `Makefile`. Set **Settings → Build, Execution,
Deployment → Makefile → Build target** to `examples-all`, then select **Tools → Makefile → Reload
Makefile Project**. This target includes the native BaseConf and TSConf examples, five EvoSDK demos,
and the XNX game. The ports use generated `resources.h` and `assets.h` headers. On a fresh checkout,
building `make examples-evosdk examples-xnx` once creates them.

## Program size

The linker pulls in the library objects that satisfy calls from your application, along with their
dependencies. The SDK separates many entry points into small objects so the linker can omit unused
code. Some objects share helpers or reference several video backends. Trim the backends when you
know which modes the program uses.
[BaseConf build options](lib/baseconf/README.en.md#selecting-video-backends) ·
[TSConf build options](lib/tsconf/README.en.md#selecting-video-backends)

- Both CRT profiles leave stdio off by default. For screen output, use `zx_console_puts()` or
  `zx_console_printf()`. For standard streams and `printf()`, add
  `-pragma-define:CRT_ENABLE_STDIO=1`. BASIC 48 uses the ROM's 8×8 glyphs by default.
- Use the SDK's `zx_draw_*` primitives when you can target its graphics API. The z88dk classic
  graphics entry points can bring in wrappers and other drawing helpers.
- Build with the zcc flag `-m` and run `python3 tools/profiling/memory.py program.map --sort size`
  to see which modules and functions occupy memory. The CPU sees four 16 KiB windows at a time. When
  planning that layout, include zero-initialized data (BSS), stack and any mapped screens along with
  code and initialized data. [Memory reports](tools/profiling/README.en.md#memory)

## Performance

The SDK uses Z80 assembly for graphics and font rendering paths. Horizontal lines and rectangle
fills write runs of pixels in the screen's native layout. Graphics groups retain the screen mapping
across a series of draw calls. TSConf can also move data with DMA and display hardware sprites and
scrolling tile layers.

- Use line and rectangle primitives for runs and areas. Batch draws to the same surface with
  `zx_graphics_begin()` and `zx_graphics_end()`. Draw static scenery once and update only the areas
  that change, or move hardware sprites and layers on TSConf.
  [Night Train](lib/baseconf/examples/night_train.c) ·
  [Moon Run](lib/tsconf/examples/sdk/moon_run.c)
- Use `cpu.py` to find expensive calls by measuring Z80 T-states in ZEsarUX. Compare builds with the
  same clock speed, video mode and scene. For animation, measure the whole update against the time
  available between frames, including other work such as sound and input.
  [CPU profiling](tools/profiling/README.en.md#cpu) ·
  [Font benchmarks](lib/baseconf/bench/README.en.md)

## Tools

- [Python tool environments](tools/python/README.en.md) prepare private dependencies automatically,
  without manual venv activation or interpreter overrides in Make.
- [Emulator screenshots](tools/screenshots/README.en.md) capture TSConf SPGs and BASIC 48 TAPs on
  TSConf, BaseConf or Spectrum 48K, with configurable execution time and keyboard input.
- [Asset tools](tools/assets/README.en.md) convert images and WAV audio, emit binary resources as
  C/ASM, and pack ZX0 blocks into banks for the z88dk decompressor.
  [evosdk TSConf ports](lib/tsconf/examples/evosdk/README.en.md)
- [Profiling](tools/profiling/README.en.md) covers `memory.py` for linker maps and `cpu.py` for
  measuring Z80 T-states in ZEsarUX.
- The [z88dk appmake extension](tools/appmake/README.en.md) packages banked TAPs for BaseConf and
  TSConf, and SPG files for TSConf. The separate [mhmt tool](tools/mhmt/README.en.md) compresses SPG
  pages in MegaLZ or Hrust.
- [ZXHost and the test harness](tools/test_runner/README.en.md) load programs and collect results
  from ZEsarUX.
- [Source formatting](tools/formatter/README.en.md) covers `make format` for C, ASM, and Markdown.
