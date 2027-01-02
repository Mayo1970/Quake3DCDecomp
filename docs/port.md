# GCC port

A second build of the game: the same `src/`, compiled with GCC, linked normally and put on a playable GDI made from your own disc. The matching build stays as it is.

**Goal:** the game reaches the main menu, then loads one map. 60 fps, 16:9, renderer changes, online play and new features are out of scope for now.

**Status, 2026-12-24:** steps 1 to 5 are done. All 676 C units and 33 assembly units compile and link to `build/port/Q3_USA.BIN`, and discs B and C boot in Flycast. The `-O1` disc C also loads a map with sound there, and the `-O2` disc C runs and looks right. On a real Dreamcast the `-O2` disc C works, except that the online connection crashed; the fix is not tested on a console yet.

Only `Q3_USA.BIN` is replaced. The launcher, `INTRO.BIN` and `GINXFER.BIN` stay original. New files go in `port/`, output in `build/port/`.

## Commands

Run the first four in the `q3-gccport` container and the last one in WSL. A new clone first needs `git submodule update --init port/sh4zam`.

```text
python3 port/tools/build.py compile     about 60 s; only changed units after that
python3 port/tools/build.py link
python3 port/tools/check.py             step 4
python3 port/tests/test_abi.py          also test_crash.py, test_start.py and test_math.py
python3 port/tools/disc.py b|c GDI      build/port/disc-b, build/port/disc-c
```

## Toolchain

- binutils 2.47, GCC 16.2.0, GMP 6.3.0, MPFR 4.2.1 and MPC 1.3.1, from ftp.gnu.org, checked against the SHA-256 pins of the Sonic Adventure project. The only other download is [sh4zam](#sh4zam-math).
- Target `sh-elf`, C only, little-endian, `--with-cpu=m4-single-only`, no newlib, with libgcc.
- Built in a new container and volume, `q3-gccport`, from the local image `dc-study:1`. That image already has `g++`, `make`, `xz` and Python.

## Flags

For every C unit, from `port/tools/build.py`:

```text
-ml -m4-single-only -mrenesas -mnomacsave -std=gnu89 -O2 -g -ffreestanding
-fno-isolate-erroneous-paths-dereference -fno-aggressive-loop-optimizations -fno-ipa-icf
-fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -fno-math-errno
-fno-tree-loop-distribute-patterns -ffunction-sections -fdata-sections
-include shc.h
```

- `-mrenesas` is SHC's calling convention. `-mnomacsave` lets a call change MACH and MACL, as SHC and libgcc do.
- `port/include/shc.h` defines the `_builtin_*` intrinsics for SH-4, and `port/include/port_math.h` those for floats. `port/include/cache.h` has the real cache operations.
- `port/tools/adapt.py` changes 7 kinds of code in memory before GCC reads it: hardware accesses (all become `volatile`), variadic macros, bit-fields, 64-bit `double`, host stand-ins, `static` names that another unit uses, and a short list of exact edits. `src/` stays as it is. A rule stops the build if its text is not in the file.
- The first boots used `-O1`. `-O2` needs the three flags of the second line:
  - `-fno-isolate-erroneous-paths-dereference`: GCC made a possible division by 0 in `RespawnItem` a call to `abort`. In the original, the result is 0.
  - `-fno-aggressive-loop-optimizations`: some units read past the end of an array on purpose.
  - `-fno-ipa-icf`: GCC made `syCacheSetForm_P2_` a jump to the cached address of its twin `syCacheInit_P2_`. Such code must run uncached. The game calls only the second one, so nothing was broken yet.

### Where SHC and GCC differ

A small probe, compiled with SHC 5.1 R13 `-size`, gave the SHC column. `port/tests/test_abi.py` tests the result: it runs the GCC code in an SH-4 interpreter. The expected number formats come from the original game code in the same interpreter.

| Subject | SHC | GCC default | Plan |
|---|---|---|---|
| Variadic calls | the last named argument and all later ones go on the stack | registers first; `va_list` is a struct | `-mrenesas` |
| Struct result | the caller pushes the address | address in R2 | `-mrenesas` |
| Bit-fields | the first field is the highest bit | the first field is the lowest bit | the adapter reverses the fields in 25 units |
| `double` | 32 bits with `-fpu=single` | 32 bits | same |
| `double` in 5 runtime units | 64 bits | 32 bits | the adapter uses `long double` there |
| `enum`, `char`, plain `int` bit-fields | 32 bits, signed, signed | the same | none |
| Division by 0 | gives 0 | libgcc reads a bad address | `port/divide.s` wraps the libgcc routines |

**Variadic functions.** 23 game units define or use them. Most take the address of the last argument and pass the list on as a `char *`. With `-mrenesas`, `va_list` is a plain pointer to the stack, so this works. The adapter changes `VA_START` to `__builtin_va_start`.

### Code that GCC must not take as it is

- 83 game units have `__GNUC__` blocks. Most only silence warnings. `syCache.c`, `syIntCtrl.c` and `sv_bot.c` have stand-ins for the host tests. The adapter puts the real code there.
- The host tests also define `__GNUC__`. Port blocks in `src/` therefore use `#if defined(__GNUC__) && defined(__sh__)`.
- GCC ignores `#pragma section`. Five modem units use it to register constructors, and `ov.c` uses it for the library handle. Without help, that code never runs, and nothing reports it. `port/q3.ld` collects `.data.__init_*cc`, `.data.__end_*cc` and `.data.ovg_libhdl`, and stops the link if one is missing.
- 16 functions have a different argument count in different units, and 2 are variadic in only some. Step 4 compares all declarations. This count comes from a text search and can miss some.
- About half of the 33 `.s` files are SHC runtime helpers, such as `__divls` and `__quick_odd_mvn`. GCC does not call them, so they can drop out of the link.

## Linker script

`port/q3.ld`: base address 0x8c010000, entry `__START_SYS`.

| Section | Contents |
|---|---|
| `.entry`, exactly 0x80 bytes | `strt1.s` and the Shinobi library handle, as in the original |
| `.text` | code; it stays writable, because the interrupt stubs store into their own literal pools |
| `.data` | constructor lists, exported data in the original order, then all other tables and strings, and the modem data |
| `.bss` | all zeroed storage, not in the file: named objects in the original order, then the rest |

The GD loader puts the data at its final address. The script therefore gives the copy loops of `_INITSCT` empty ranges, and one clear range for `.bss`. `_BSG_END` is the end of `.bss`, because the heap starts there and runs to 0x8cff0000. The stack uses 0x8cff0000 to 0x8d000000.

An unknown section, an undefined name or a duplicate name stops the link.

## Startup

1. `INTRO.BIN` calls `gsExitTo`. It reads the game file to the top of RAM, below `GINXFER.BIN`, and jumps to that program.
2. `GINXFER.BIN` copies the file to 0x8c010000, sector by sector and with no size limit. Then it starts it at 0xac010000 with SR 0x700000f0 and the stack and VBR at 0x8c00f400. I read this in its code. It also looks for a `SNIG` block in the new file; neither game file has one.
3. `strt1.s` clears the instruction cache and jumps to `_INIT`.
4. `_INIT` fills the stack area, runs `_INITSCT` and `_INITLIBH`, then calls `main`.
5. `main` moves the stack to 0x8d000000 and calls the system and engine setup.

`_INIT` runs before `.bss` is clear, so nothing before step 4 may use a global.

## Missing symbols

The units import 3,884 names. No unit exports 796 of them.

| Group | Names | Definition |
|---|---:|---|
| Section bounds | 65 | `port/q3.ld` |
| Zeroed storage | 707 | generated by `port/tools/link.py` |
| Zeroed storage inside another object | 1 | alias in `port/q3.ld`: `S49_options` is byte 49 of `Sregisters` |
| Functions inside a unit but not in its `exports` | 5 | the unit itself, without `static` |
| Data inside a unit but not in its `exports` | 12 | the unit itself, without `static`; some need an alias in `port/q3.ld` |
| Data in the bytes copied from the disc | 6 | `port/globals.s` |

- **Generated storage.** The size of each object is the distance to the next name in the original. The order and the address modulo 32 also stay the same. So the size of an object, the names inside it, and its alignment for DMA need no decision by hand.
- **Order.** The exported data and storage also keep the original order. This is necessary: `ui_splevel.c`, `ui_device.c`, `ui_select.c` and `ui_vmu.c` read separate variables of `ui_atoms.c` as one array.
- **Check.** The link stops if generated storage belongs inside an object that a unit defines. That name must be an alias.
- **Copied data.** `DspImage` (28,588 bytes) and `CountryImage` (4,840) come from your own `Q3_USA.BIN` at build time, after a hash check. They never enter Git. `_mp_SemaphoreAddress` is a pointer to the word after it. The port gives that word its own cache line, because `kdapi.c` reads it without the cache.

## Fixed addresses

I sorted the RAM addresses in the C files of the game. None of those found must become a symbol.

- Below 0x8c010000: boot ROM vectors, the system area and the boot stack. Fixed.
- 0x8c000000, 0x0c000000, 0x8cff0000 and 0x0cff0000: the limits of RAM. Fixed. `syHw.c` writes the last one as `0xcff0000`, which a search for eight digits misses.
- `sv_world.c`: two old addresses, used only for a difference of 0x141c bytes. Harmless.
- `unzip.c`: three CRC table values that only look like addresses.

A search of the source can miss a form. Step 4 therefore tests the linked file: each word in the old image or its zeroed storage, 0x8c010000 to 0x8c54b460, must have a relocation or an entry in a reviewed list.

## Disc tool

- Base: the `gdi` program from the Sonic projects (MIT), copied with its license. It can replace a file, move it and check the result. It reads this 20-track disc.
- `Q3_USA.BIN` has 643 sectors, and `1ST_READ.BIN` follows directly. A larger file must move.
- The `-O1` file has 643 sectors and would fit in the original place. The `-O2` file has 673 and does not.
- Track 3 has 194,983 sectors, from LBA 45096, that no file uses. The larger file goes there. Nothing else moves.
- `gsExitTo` has no fixed size limit: it reads the size from the disc. `INTRO.BIN` ends at 0x8c0df680, so several megabytes are free. `GINXFER.BIN` has no limit either.
- The tool never writes to the source disc. It checks the hashes of the original files first and reads the new file back.

| Test disc | Game file | Place | Shows |
|---|---|---|---|
| A | matching | original | every track is identical to the source; no console needed |
| B | matching | track 3 | the game starts from the new place |
| C | GCC | track 3 | the port |

Disc B separates a disc fault from a compiler fault.

## Steps

1. This plan.
2. Build the toolchain. Test the table of differences. Compile the 676 C units and report the errors by type.
3. Generate the definitions and the linker script. Link with no undefined or duplicate names.
4. Check the file without a console: sections, entry point, old addresses, and declarations that disagree.
5. Write the disc tool. Make discs A and B, then C.
6. Boot tests with Matt, in this order: startup, video, input, files, sound, map.

After each change in `src/`: `match --image game`, `match --image intro` and `python3 q3.py check`, at the same time. All three must pass.

## Crash screen

`port/crash.c` and `port/crash.s` show a text screen with a red border. The design and a part of the code come from the Sonic projects (MIT).

| Screen | When |
|---|---|
| CRASH | an exception that the game does not handle |
| FATAL ERROR | the game stops itself with an error text |
| HANG | 10 s without a vertical blank, or 30 s without a new picture |

It shows PC, PR, SP, SR, the exception address, R0 to R15, up to 9 possible callers and the last game error. `sh-elf-addr2line -f -e build/port/q3.elf ADDRESS` gives the function and line. This works only with the `q3.elf` of the same build. The hang check uses timer 1, and it stops before the game leaves for another program. A long load without a new picture can show HANG by mistake.

## Results of step 6

| Date | Disc | Machine | Result, reported by Matt |
|---|---|---|---|
| 2026-12-24 | B | Flycast | boots and works |
| 2026-12-24 | C, commit `3e71eac`, `-O1` | Flycast | boots and works; a map loads with sound |
| 2026-12-24 | C, `-O2`, file SHA-256 `86b1227c...` | Flycast | runs; everything looks right |
| 2026-12-24 | the same disc | Dreamcast | works, but crashes after the connection to the network |

Not reported yet: the disc with the network fix.

### The network crash

The screen showed an address error in `NG_IpInput` (`ngip_ip_adf6c.c`, line 175). The second network interface, `pppoe`, had `0x2FF` as its pointer to the next one. These are the bytes `FF 02 00 00`, the start of an IPv6 multicast address, at the offset where `eth0` + 206 is the start of an Ethernet frame. So the LAN adapter wrote a packet over the interface objects.

**Cause:** an original bug, not GCC. After a send, the network stack owns the buffer and frees it. The DNS client keeps it, and a retry sends it again. Then the free list has one buffer twice, and in the end the list leads into `eth0` itself.

I repeated the connection in the SH-4 interpreter, with DHCP, ARP, DNS and other network traffic in random orders:

| Build | Orders | Result |
|---|---:|---|
| original file | 20 | 1 with the same damage to `pppoe`, 1 endless loop, a damaged free list in all |
| port, before the fix | 20 | 2 endless loops, a damaged free list in all |
| port, after the fix | 30 | no damage |

DHCP has the same bug when a send fails, for example before the link is up. The adapter fixes both. The matching build keeps the bug.

## The -O2 build

| Check | Result |
|---|---|
| Units that compile | 709 of 709 |
| Undefined and duplicate names | 0 and 0 |
| File | 1,377,952 bytes, 673 sectors |
| End of the zeroed storage | 0x8c560e40; the heap is 88,544 bytes smaller than in the original |
| `check.py`, ABI, crash and start tests | all pass |

- **Delay loops:** `-O2` removed two empty loops that `-O1` kept. One is the wait between two disc reads in `gdFsRead`, the other is in the modem code. The adapter keeps both. An emulator would probably not show this fault.
- **Old addresses:** one more reviewed entry, a byte table that GCC makes of the switch in `PC_OperatorPriority`.
- **Order:** 50 pairs of objects no longer touch, 2 more than with `-O1`. The new ones are the modem's receive and send buffers, which the code reads by name.

## sh4zam math

`port/sh4zam` is a submodule: [sh4zam](https://github.com/gyrovorbis/sh4zam) (MIT) at `3bfab77`, 2026-12-23, 42 commits after v0.11.0. The port uses it for its float math; plain additions and products outside of vectors stay as they are. `src/` and the matching build do not change.

- `port/tools/mathrules.py` changes the text of the units: the runtime functions (`sin`, `atan2`, `pow` and others), the vector macros, and exact edits for divisions and written-out vector code.
- `port/math/` has the functions that needed new code, at the path of their unit. It also replaces the assembly in `dc_math.s`, except two copy routines.
- Units with math get `-std=gnu11 -fno-signed-zeros -fno-trapping-math -ffinite-math-only -DNDEBUG`. Without the third flag, GCC calls a function to look for a NaN in some comparisons.

**Two rules for new code:**

- The game keeps its GL matrix product in XMTRX. Code that changes XMTRX must run `PORT_XMTRX_CHANGED()`.
- Some sh4zam routines (`apply_4x4`, `ortho`, `frustum` and others) leave FPSCR.FR inverted. `longjmp` and the fiber server need it clear. Use the `apply_reverse` routines, or `PORT_SWAP_BANKS()` after the last use.

| Check | Before | With sh4zam |
|---|---:|---:|
| `fdiv` in the listing, with some data that looks like it | 480 | 212 |
| `fsqrt` | 19 | 0 |
| `fsrra`, `fsca` | 13, 26 | 170, 80 |
| `fipr`, `ftrv` | 7, 21 | 35, 57 |
| File | 1,377,952 bytes | 1,380,672 bytes |
| End of the zeroed storage | 0x8c560e40 | 0x8c5618e0 |

`check.py` and the ABI, crash, start and math tests pass. `test_math.py` compares 20 functions with the same formulas in Python. Nothing has run in an emulator or on a console yet.

Instructions for one call in the interpreter. This is not a time: it ignores the cache and the pipeline.

| Function | Before | With sh4zam |
|---|---:|---:|
| `R_CullLocalBox` | 817 | 225 |
| `RotatePointAroundVector` | 727 | 68 |
| `vectoangles` | 554 | 133 |
| GL rotate, `qglRotatef` | 1,145 | 109 |
| GL translate, `qglTranslatef` | 494 | 49 |
| GL vertices, `qglLockArraysEXT`, 30 vertices | 1,342 | 1,243 |
| `R_SetupProjection` | 733 | 193 |
| `RB_CalcEnvironmentTexCoords` | 2,247 | 1,403 |
| `RB_SurfaceMesh` with two frames | 3,791 | 3,110 |
| `R_RotateForEntity` | 324 | 355 |
| `RB_CalcDiffuseColor` | 768 | 825 |
| `BoxOnPlaneSide` | 38 | 47 |
| `MatrixMultiply` | 40 | 70 |

**Differences in the results:** most functions agree to about 1e-5. The larger ones:

- `vectoangles`: up to 0.0008 degrees. The network protocol keeps steps of 0.0055 degrees.
- The projection matrix: 0.0002, from the 65,536 angles of FSCA.
- Mesh normals and entity light: up to 0.006. The new code uses the exact cosine; the table of the original is slightly off.
- `VectorNormalize2` of a zero vector clears all of the output. The original clears only a part.
- Player movement is not bit-identical to other machines, so online prediction can correct itself a little more often.

**Divisions that stay:** those by a constant, and those whose exact result the code cuts to an integer: the light grid in `tr_bsp.c`, `1000 / fps` in `cg_players.c`, the durations in `g_mover.c`, `Intersection` in `ai_move.c`, and sizes in audio64 and Kamui.

## Results of step 5

| Check | Result |
|---|---|
| Disc A | all 20 tracks are identical to the source; deleted after the check |
| Disc B | the original game file at sector 45096; only track 3 changed |
| Disc C | the GCC file at sector 45096, 1,316,544 bytes; only track 3 changed |

The tool checks every pinned file before and after, the sector and size of every file, and the hash of every track.

## Results of step 4

| Check | Result |
|---|---|
| Old addresses without a relocation | 9, all reviewed |
| Endless loops | 4, all reviewed |
| Declarations that disagree | 15: 4 fixed, 11 reviewed as harmless |
| Crash screen in the interpreter | crash, fatal, hang and video off: all pass |
| Start to `main` in the interpreter | same hardware accesses, SP, SR and FPSCR as the original |

- The startup test clears only the last 16 KiB of `.bss`, and checks the start address as a value. One earlier run cleared all of it and also passed.
- The four fixed declarations: `ETD_Finish` returns nothing but `dc_lan.c` reads a result; `ui_pause.c` calls `CG_ScoresDown_f` without its argument; `ng_c7604.c` does the same with `ngIfOpen`; `net_chan.c` declares `ShortSwap` with another type.
- Three weak points came from a comparison with the Jet Set Radio port. All hardware accesses are now `volatile`. Eight NOPs follow each write to the cache register. The display code reads its interrupt flag again in each loop.

## Results of step 3

This table is from the first link. After the changes of steps 4 and 5, the file has 1,316,544 bytes (643 sectors), the storage ends at 0x8c551e60, and the heap is 27,136 bytes smaller than in the original.

| Check | Result |
|---|---|
| Undefined names | 0 |
| Duplicate names | 0 |
| File | 1,313,312 bytes, 642 sectors; the original has 643 |
| End of the zeroed storage | 0x8c54fde0; the heap is 18,816 bytes smaller than in the original |
| Entry block, bytes 0x30 to 0x80 | same as the original |
| Constructors and destructors | 5 and 2, in the original order |
| Modem data | same as the original |
| Objects that touch in the original | 1,646 of 1,694 pairs still touch |

The other 48 pairs are in network and modem code. GCC aligns character arrays to 4 bytes. No declaration covers two of these objects.

`ui_select.c` calls `PlayerSetup_SetLcdIcon` with one argument, but the function takes two. In the original, the second one is still in R5. The adapter adds it.

## Results of step 2

| Check | Result |
|---|---|
| Source archives against the SHA-256 pins | 5 of 5 |
| ABI test | 11 of 11 |
| Units that compile | 709 of 709: 676 C and 33 assembly |
| Compile errors | 0 |
| Assembly at the original addresses | 33 of 33 identical to the disc |
| Defined names | 5,838, none twice |
| Names no unit defines | the 796 of [Missing symbols](#missing-symbols), 13 libgcc helpers, `strcpy` and `strcmp` |

`port/runtime.c` defines `strcpy` and `strcmp`, because SHC makes them inline.

| Warning | Count | Units | Meaning |
|---|---:|---:|---|
| `maybe-uninitialized` | 81 | 47 | GCC cannot prove that the variable is set; the first place to look after a crash |
| `implicit-fallthrough` | 29 | 21 | a `case` without `break`, as in the original |
| `return-type`, `return-mismatch` | 8 | 8 | no result returned; no C unit uses these results |
| `unterminated-string-initialization` | 2 | 1 | harmless |
| `clobbered` | 1 | 1 | `rfiber.c`, see below |
| `uninitialized` | 1 | 1 | `v25ter.c`, modem code |

Four units need an exact edit because the original depends on a register that C does not mention:

- `kmFlowControl.c`: `kmiFLWCTRLStartPass` returns the result of its last call. Its caller passes that result on.
- `dc_lan.c`: `LAN_RunLink` returns the last result, and its caller compares it.
- `ui_botselect.c`: the key handler returns nothing for another player, and its caller plays the result as a sound. The port returns 0, no sound. This is a small difference from the original.
- `rfiber.c`: after `longjmp`, the original has the old `i` and `fiber`, so the scan starts again at the first fiber. The port sets both.

## Risks

- `kmProcessVertexRenderState.c` has a line with an order that C does not define. GCC gets an ordered form. `-Wsequence-point` reports no other unit.
- SHC evaluates arguments in its own order. A call such as `f(read(), read())` can change. No tool finds all of these.
- GCC can turn a copy loop in `memcpy` or `memset` into a call to itself. All units get `-fno-tree-loop-distribute-patterns`, and a check of the objects found no such call.
- Uninitialised values and the [original bugs](recovery.md#original-bugs-2026-12-23) can act differently. I check that list first when something crashes.

## Findings and failed attempts

- 2026-12-24: SHC does not run in this machine's WSL: `wibo-i686` fails with `Exec format error`. It runs in the `q3dc` image, so the two `match` commands run there and `check` runs in WSL.
- 2026-12-24: GCC's SH relocations keep a part of the address in the word itself. A tool that reads only the relocation table gets wrong addresses. My first comparison of the assembly units failed for this reason.
- 2026-12-24: the original prints `%5.2f` of -2.25 as `" -2.25"`, one character wider than C requires. The port does the same.
- 2026-12-24: some units hide GCC warnings with `#pragma GCC diagnostic`. Without those lines, 66 units give a few more: `dc_file.c` prints an unset `err` in three error messages and can return an unset `ret`, and `precomp.c` keeps a pointer to a dead local, which is a known original bug.
- 2026-12-24: `--wrap` in the linker needs the C name without the leading underscore. With it, the `__real_` names are undefined.
- 2026-12-24: `ov.c` reads a library table that starts at 0x8c00fc00. Its address and size are at 0x8c00fff0, and no code of the game sets them first. They must come from the boot ROM or an earlier program; I did not find which one. The startup test must set them, or the code writes to a random address.
- 2026-12-24: `gdFsClose` and `gdFsReadDma` contain an original disc check. It writes a small routine to 0x8c010040 and hooks the timer 0 vector. The port keeps it, and it can matter on a changed disc.
- 2026-12-24: the first disc A run failed in its last message, after all checks, because it read the size of a file that it had already deleted. A second run passed to the end.
