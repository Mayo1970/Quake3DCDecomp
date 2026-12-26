<div align="center">
  <h1>quake iii arena</h1>
  <p align="center">
    Matching decompilation of <em>Quake III Arena</em> for the Sega Dreamcast
    <br />
    <a href="#contributing-and-guides"><strong>Explore the docs »</strong></a>
    <br />
    <br />
    Game, engine and SDK
    ·
    <a href="#matching-build">Matching build</a>
    ·
    <a href="#gcc-port">GCC port</a>
  </p>
  <p align="center">
    <a href="#progress"><img src="https://img.shields.io/badge/known%20functions%20matching-100%25-brightgreen" alt="Known functions matching: 100%"></a>
    <img src="https://img.shields.io/badge/C-89-informational" alt="C89">
    <img src="https://img.shields.io/badge/ISA-SH--4-informational" alt="ISA: SH-4">
    <img src="https://img.shields.io/badge/platform-Dreamcast-orange" alt="Platform: Dreamcast">
  </p>
</div>

All 4,123 known functions in the main executable of *Quake III Arena* for the Dreamcast (US release, MK-51061 V0.800) build to the same bytes as on the disc, including the Katana SDK libraries linked into it. So does nearly all of the intro player.

There are two builds, and both need your own US disc:

- The [matching build](#matching-build) rebuilds `Q3_USA.BIN` and `INTRO.BIN` with Hitachi's SHC compiler and compares them with your disc. It doesn't make a disc image.
- The [GCC port](#gcc-port) compiles the game's source with GCC and makes a disc image to run. An earlier build ran on a Dreamcast, but crashed after it connected to the network. The current code has a fix for that crash and new math code, and hasn't run in an emulator or on a console yet.

The repository contains no game files, compilers or SDK files.

## Build

### Matching build

This runs directly on x86-64 Linux or in Docker. It needs files from two Katana SDKs, and your disc.

**1. Copy the SDK files.**

| File | From | Where to put it |
|---|---|---|
| SHC 5.1 R11 | Katana R11b SDK: `shc*` in `UtlDevHitachi` | `local/r11/` |
| `asmsh.exe`, for three units with `inline_asm` | Katana R11b SDK | `local/katana/sdk/UtlDevHitachi/`, or set `ASMSH` to its path |
| SHC 5.0 R27 | Katana R4 SDK: the `utl/Dev/Hitachi` folder | Anywhere; set `SHC_R27` to the folder |

The third compiler, SHC 5.1 R13, is downloaded in step 3, together with wibo, which runs these Windows programs on Linux.

**2. Add your disc.** Put it in [`input/`](input) as a CHD, a GDI with its tracks, or an extracted `Q3_USA.BIN`. Use only one of these: `start` stops if it finds more. With `Q3_USA.BIN` alone, `match` skips the intro player.

CHD input also needs [chdman](https://docs.mamedev.org/tools/chdman.html) from MAME and at least 1.5 GB of free space. On Debian or Ubuntu, install `mame-tools`. The Docker image doesn't include chdman, so use GDI or BIN input there.

**3. Build on Linux.** You need Python 3.10 or later, an SH-4 GNU assembler and the 32-bit libraries for wibo; the [Dockerfile](Dockerfile) has the Debian package names. There are no pip dependencies.

```sh
export SHC_R27="/path/to/R4/utl/Dev/Hitachi"
python3 q3.py compiler --fetch    # install SHC 5.1 R13 and wibo in local/, then check every unit's recorded hash
python3 q3.py start               # verify the disc, index it and run the first match
python3 q3.py match               # run the match again after a change
```

To leave the disc where it is, use `python3 q3.py start "/path/to/game.chd"`. To see which tools are missing, run `python3 q3.py doctor`. It changes nothing, and it doesn't check for `asmsh.exe`.

**Or build in Docker.** The container sees only this checkout and the R27 folder, so put the disc in `input/` and `asmsh.exe` in `local/katana/sdk/UtlDevHitachi/`.

```sh
docker build -t q3dc .
docker run --rm -v "$PWD:/work" -v "/path/to/R4/utl/Dev/Hitachi:/r27:ro" -e SHC_R27=/r27 q3dc compiler --fetch
```

Then run the `docker run` line again with `start` in place of `compiler --fetch`. After a change, use `match`. Any other `q3.py` command works the same way, but any path you give it must be relative to this checkout and stay inside it.

**The result** is `build/Q3_USA.BIN`, with a report in `build/match.json`. **Any compiled byte that differs from the disc fails the build.** For the game, a good `match` prints an `OK` line for each unit, then:

```text
5838 symbols, 1,276,092 bytes from C, 5,906 bytes from assembly, 34,166 bytes copied from disc.
Hinted functions fully in source: 4,123 of 4,123 (100.00%), 758,600 of 758,600 function bytes (100.00%).
Hybrid image verified. See build/match.json.
```

It then does the same for the intro player, and writes `build/INTRO.BIN` and `build/match-intro.json`. If a unit differs, see [When the bytes differ](docs/recovery.md#when-the-bytes-differ).

<details>
<summary>Using a Kodachi checkout in place of the R13 download</summary>

Kodachi, whose source directory is `shcdecomp`, builds SHC 5.1 R13 as a native program, so R13 doesn't need wibo. Building it needs Linux or macOS with GNU make, a C compiler and Python 3.11 or later. Run `python3 q3.py compiler --kodachi ../shcdecomp` to build it into `local/kodachi/` and then test every unit. You still need the R11, R27 and `asmsh.exe` files above, and wibo to run them. This command doesn't install wibo, so set `WIBO` to the path of its executable first.

</details>

### GCC port

You need your disc as a GDI, and Linux with `cc`, `g++`, `make`, `xz` and Python 3.11 or later. The port uses neither SHC nor the SDK files. Its compiler and object files go in `/opt/q3`, so your user must be able to write there. So far, the toolchain has only been built in one local Docker container.

From ftp.gnu.org, download the five source archives that [`port/tools/toolchain.sha256`](port/tools/toolchain.sha256) names, and put them in `build/port/archives/`. Then run:

```sh
git submodule update --init port/sh4zam             # get the math library
sh port/tools/toolchain.sh                          # check the archives and build GCC, once
python3 q3.py start "/path/to/game.gdi"             # verify the disc and import its files, once; works without SHC
python3 port/tools/build.py compile                 # compile the units; later runs compile only what changed
python3 port/tools/build.py link                    # write build/port/Q3_USA.BIN
python3 port/tools/check.py                         # check the linked file without a console
python3 port/tools/disc.py c "/path/to/game.gdi"    # make the disc image
```

The disc image is in `build/port/disc-c/`. Open its `.gdi` file in an emulator; earlier builds ran in Flycast. Only `Q3_USA.BIN` is replaced, and your own disc files are never changed.

If a unit doesn't compile, see `build/port/compile.log`. After a crash, or 30 seconds without a new picture, the game shows a screen with the addresses involved. A long load can trigger it by mistake. [Crash screen](docs/port.md#crash-screen) says how to find the source line. [docs/port.md](docs/port.md) has the test results and how the port works.

### Without a disc

```sh
python3 q3.py check               # run the offline tests, no SHC needed; skips the C tests if there is no cc
python3 q3.py match --hash-only   # compile the units and check their recorded hashes; needs the matching build's compilers and assemblers
```

## Progress

**All 4,123 known functions of `Q3_USA.BIN` build from source, byte for byte.**

The full image is 1,316,164 bytes. Source accounts for 97.4% of it, including literal pools and data. The other 34,166 bytes are copied from your disc, and no known function lies in them.

| `Q3_USA.BIN` | Function bytes | C | Assembly |
|---|---:|---:|---:|
| Game, bots, cgame and menus | 299,470 | 100.0% | 0% |
| Engine | 164,694 | 100.0% | 0% |
| Dreamcast layer | 21,866 | 95.4% | 4.6% |
| SDK and runtime | 272,570 | 99.0% | 1.0% |
| **All** | **758,600** | **99.5%** | **0.5%** |

*The function count and sizes come from a heuristic [Ghidra analysis](config/function-hints.tsv). Two SDK modules counted as C use [`#pragma inline_asm`](docs/recovery.md#approved-exceptions-2026-12-22).*

`INTRO.BIN` plays the opening videos and starts the game. It is 354,724 bytes.

| `INTRO.BIN` | Bytes | Share |
|---|---:|---:|
| C | 344,965 | 97.2% |
| Assembly | 9,312 | 2.6% |
| Copied from your disc | 447 | 0.1% |

*The copied bytes are markers, small gaps and one 8-byte data object, `__mp_SemaphoreAddress`. See [the intro notes](docs/history.md#introbin-2026-12-24).*

The launcher, transfer and reset programs on the disc aren't decompiled.

Matching bytes don't prove the original source text. Many names and types are inferred, and names such as `fn_8c0531d8` give only an address. Some units keep [inferred dead code](docs/history.md#status-2026-12-22-1606) that SHC needs to produce the same bytes. [What the verifier does](docs/recovery.md#what-the-verifier-does) explains the comparison.

## Contributing and guides

Run `python3 q3.py check` and `python3 q3.py match` after each change. For a change to the port, also compile and link it again, then run `port/tools/check.py` and the tests in `port/tests/`.

[`config/units.json`](config/units.json) places each source at its offset in `Q3_USA.BIN`, and `config/intro-units.json` does the same for `INTRO.BIN`. [Record it](docs/recovery.md#record-it) explains the keys of an entry.

- [AGENTS.md](AGENTS.md) — workflow and rules for people and coding agents.
- [docs/recovery.md](docs/recovery.md) — matching method, verifier, approved exceptions and original bugs.
- [docs/port.md](docs/port.md) — GCC port: toolchain, compiler differences, disc tool, crash screen and test results.
- [docs/history.md](docs/history.md) — notes for each unit and dated logs.
- [docs/disc.md](docs/disc.md) — disc contents, memory layout and evidence for the Katana SDK.
- [docs/wibo.md](docs/wibo.md) — optional compiler debugging under wibo.

### Layout

```text
src/
  game/      game rules and bot AI
  botlib/    bot library
  cgame/     client game
  ui/        menus
  client/    client, input and sound
  server/    server
  qcommon/   shared engine code, collision and files
  renderer/  renderer
  dc/        Dreamcast system layer
  misc/      small unplaced functions
  sdk/       Shinobi, Kamui2, Audio64, NexGen, modem, C runtime, and the intro's Sofdec and middleware
config/      unit manifests, disc hashes, function boundaries and source hints
port/        GCC port: build and disc tools, linker script, crash screen, math and tests
docs/        disc report, recovery guide and history, port notes and wibo notes
tools/       disc reader, compiler driver, matcher and analysis scripts
tests/       host tests for the tools and the recovered C
```

`input/`, `orig/`, `local/`, `build/` and `dist/` hold local files and stay out of Git.

## Acknowledgements

- [id Software](https://github.com/id-Software/Quake-III-Arena) for the published *Quake III Arena* source, used as a reference.
- [reshaped](https://github.com/reshaped) for the matching decompilations of [Jet Set Radio](https://github.com/reshaped/jet-set-radio), [Sonic Adventure](https://github.com/reshaped/sonic-adventure) and [Sonic Adventure 2](https://github.com/reshaped/sonic-adventure-2), used as references for the SDK code. The port's disc tool, division wrapper, SH-4 test interpreter, GCC configure options and crash screen are based on code from these projects.
- [sh4zam](https://github.com/gyrovorbis/sh4zam) for the port's float math.
- [wibo](https://github.com/decompals/wibo), by decompals, for running Hitachi's Windows compilers on Linux.
- [decomp.me](https://decomp.me) for the [compiler archive](https://github.com/decompme/compilers) that holds SHC 5.1 R13.

## License

This repository has no license of its own. These parts of the port are under the MIT license: the disc tool in `port/gdi/`, the SH-4 interpreter in `port/tests/sh4/`, the sh4zam submodule, and the code covered by [`port/LICENSE.sonic-adventure`](port/LICENSE.sonic-adventure).

This project isn't affiliated with or endorsed by id Software or SEGA.
