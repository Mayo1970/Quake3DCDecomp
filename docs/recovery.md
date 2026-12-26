# Recovery guide

How to change a matched unit, add one, and find out why compiled code differs from the disc. A unit is one C or assembly file whose bytes `match` compares with the US game at a fixed offset.

On 2026-12-22, all 4,123 functions in the project's hint list had matching source. On 2026-12-23, another 34,166 bytes still came from the disc; the hints list no function there.

[history.md](history.md) records what each unit needed, and the lessons about how SHC chooses registers, stack slots and instruction order. The [original bugs](#original-bugs-2026-12-23) are listed at the end of this guide.

## Set up

Run every command from the project root. Import your disc, then install the compilers as described in [README](../README.md).

```sh
python3 q3.py start
python3 q3.py doctor
python3 q3.py match
```

`match` needs the R13 compiler, any other release that [units.json](../config/units.json) names, and an SH-4 GNU assembler. `doctor` lists what is missing, except Hitachi's `asmsh.exe`, which [two units](#approved-exceptions-2026-12-22) need.

## Change a matched unit

1. Find the unit in `config/units.json`. Note its `offset`, `size`, `strategy` and `compiler`. A C unit without `strategy` uses `speed`; one without `compiler` uses `r13`.
2. Edit the source, then probe it with the same settings. If `probe` says that a data section needs a fixup, add `--section NAME=ADDRESS` with the address in the unit's `sections`. For example:

   ```sh
   python3 q3.py probe src/sdk/shinobi/sySq.c 0x10f9f4 364 --strategy size
   ```

   Success prints `Exact byte match at 0x10f9f4`. If it fails, see [When the bytes differ](#when-the-bytes-differ).
3. If you renamed an exported function, change its name in every source that declares it, in `exports` and in every `imports` that uses it. The SHA-256 covers compiled bytes, so it stays the same while they do.
4. Check the whole project:

   ```sh
   python3 q3.py check
   python3 q3.py match
   ```

## Add a unit

### Choose the range

A file offset plus 0x8c010000 is the RAM address. `python3 q3.py asm OFFSET SIZE` lists common integer instructions. Use a full SH-4 disassembler for floating-point code, unknown words and control flow; the Docker image has `sh4-linux-gnu-objdump`.

R4 holds the first integer or pointer argument and R0 the result. The instruction after RTS executes before the function returns.

The range must be a whole object:

* Functions that reach each other with BSR usually belong in one unit. So do functions that share a literal pool.
* JSR between neighboring functions suggests two units.
* A unit with a literal pool must start on a 4-byte boundary. `match` refuses other placements when the code may contain a PC-relative `MOV.L` or a `MOVA`.

### Write and probe it

Write a self-contained C89 file, such as `build/candidate.c`. SHC's headers aren't available. Declare what you need, and use names such as `_builtin_strcmp` for the compiler's builtins.

```sh
python3 q3.py probe build/candidate.c OFFSET SIZE
```

* Add `--strategy` and `--compiler` to change the [flags or release](#compiler-and-strategy).
* Add `--section NAME=ADDRESS`, with a RAM address, for a data section that the code's fixups don't lead to, directly or through another data section.
* For a file with only data, give the file offset of its first data section, no size, and `--section` for each section.
* Leave out the offset and size to search for the code. This works only without fixups or data sections, and searches only the two code ranges in [disc.md](disc.md#main-image-layout).
* To search for functions that have fixups, use `python3 tools/dev/find.py SRC [STRATEGY]`.

A successful probe prints the exports, SHA-256, imports and section addresses for the next step. It reads imports and addresses from the disc, so it can't show that they are the right ones. Check the range, delay slots, callers and data ownership yourself.

### Record it

Move the file under `src/`, add it to `tools/handoff.py`, and add its entry to `config/units.json` in offset order. If you use `tools/dev/promote.py`, it adds the file to `handoff.py` itself; don't add it again.

| Key | Value |
|---|---|
| `source` | Path of the `.c` or `.s` file under `src/` |
| `offset` | File offset of the code, as a hex string. Without code, that of the first C or D section |
| `size` | Bytes of code, without data sections; `0` for a unit without code |
| `exports` | Each name without its leading underscore. Code has a byte offset, such as `0`; data has a section and offset, such as `"D+0x8"`. A unit with code must export some of it; a unit without code exports only data. |
| `sha256` | The hash that `probe` prints. It covers the code, then the C and D sections, all before linking |
| `imports` | Each name with its leading underscore, and its RAM address, such as `{"_Com_Error": "0x8c074326"}` |
| `sections` | RAM address of each data section, such as `{"C": "0x8c0eef4c"}`. A section that `#pragma section` names keeps its full name, such as `DSG_INIT_` |
| `strategy`, `compiler` | Only when they differ from `speed` and `r13` |

A name has one address across all units. An address has one name, unless one unit exports several names there or an extra name is an imported section bound (`_START_` or `_END_`). Use `fn_ADDRESS` for a function and `g_ADDRESS` for data until a caller, string or SDK hint supports a better name.

Add behavior tests, record the evidence in [history.md](history.md), then run `check` and `match`. The host tests need `cc`. They give a bound import inert storage unless `tests/semantics.c` or a C unit in the host build defines it. They can't establish full SH-4 behavior.

When several people work at once, merge only disjoint ranges and run both commands again.

## When the bytes differ

A mismatch gives both sizes, the number of 16-bit words that differ in the length they share, and the first 12 of those words. Each row has the file offset, SHC's word and the disc's, read as little-endian values.

The sizes can differ only for code, and only when you give `probe` a size. Otherwise the comparison takes as many disc bytes as SHC emitted. If a unit fails in `match`, probe it with its recorded size. If the sizes then differ, find the first extra or missing instruction: everything after it is shifted.

Work in this order.

### Compiler and strategy

The game was very probably built with SHC 5.1 R11. Many units give the same bytes with R13, but some match only with R11, so try both.

| Strategy | Where it has matched |
|---|---|
| `speed` | Game code and part of Kamui2 |
| `size` | Shinobi, Audio64, and parts of Kamui2 and NexGen |
| `debug` | Other parts of NexGen, and a few Kamui2 functions |
| `runtime`, `runtime64` | Hitachi's C runtime; `runtime64` is for code that uses double precision |
| `modem` | modem.lib, with `--compiler r27` |
| `plain` | One NexGen unit; the default flags without `-speed` |
| `cri`, `crispeed`, `crilib` | CRI's Sofdec and middleware libraries in `INTRO.BIN`: nearest rounding with `-size`, `-speed`, or `-speed` without inlining and loop changes |

[tools/compiler.py](../tools/compiler.py) has the exact flags. If no strategy fits, add one there, with tests, before you record the unit.

### Boundaries

If every function is exact but the literal pools are displaced, look for a unit boundary at a function start. A wrong constant or a missing function can also show up as a pool difference in the function before it.

### Source forms

Start from plain source and use globals directly. Then look for the symptom:

| The disc | Try |
|---|---|
| Calls and returns where SHC makes a tail call | `r = f(); return r;` |
| Loads a global again in each branch | Use the global in each branch; a local keeps it in a register |
| Scales a vector with different registers or `fmac` | Make VectorScale and VectorMA blocks that copy the scale: `{ float s = (scale); ... }` |
| Has a function that SHC inlined | Make it non-static |
| Inlines a function defined later in the file | `#pragma inline(name)` after its prototype |
| Tests a loop in another place | `while (1) { if (!c) break; ... }` instead of a loop condition |
| Has an extra register move in address arithmetic | A nested struct member at offset 0 |
| Has a float constant one bit away | Another spelling of the literal; `-round=zero` truncates it |
| Swaps R2 and R3 | Change the test just before: nested `if` or `&&`, `!x` or `x == 0`, or swapped branches |
| Swaps two stack slots | `x = x + n` instead of `x += n` |

Compile the whole unit before you trust a result. Stubs for functions in the same file can change the code. [Method: ranks and scheduler order](history.md#method-ranks-and-scheduler-order) explains how to work out instruction order, and [tr_shade.c](history.md#tr_shadec) how to trace registers and stack slots. [Source forms that moved the last registers in the ui units](history.md#source-forms-that-moved-the-last-registers-in-the-ui-units) lists more forms.

### Dead statements

A statement under `if (0)` or `if (0.0f)` emits no code but can change register allocation. Try it last, keep it only if the match fails without it, and record it as inferred.

If a form that SHC needs makes GCC warn in the host tests, put a pragma under `#ifdef __GNUC__` with the reason.

Never trim a compiled section to get a match.

## Hand-written assembly units

Some routines were written in SH-4 assembly, not C. They become `.s` units under `src/`. Use this path only with evidence that the routine is hand-written, and record that evidence in [history.md](history.md). It can be:

* instructions SHC never emits from plain C, such as FRCHG/FSCHG block moves, FIPR/FTRV sequences or post-increment copy loops
* a prologue or register use that isn't SHC's
* a known assembly module in the SDK

An assembler tool id in an SDK library isn't enough: C with `#pragma inline_asm` has it too.

Write the unit for GNU `as`, which runs with `--isa=sh4 --little`. The container provides `sh4-linux-gnu-as`; elsewhere, `SH_AS` can select another build of GNU `as`. Whichever build you use, the bytes must match the disc.

* Write every instruction as a mnemonic. Use labels for branches and pool loads.
* Write pool constants as `.long`. A `mov.w` constant is one labeled `.short` that a `mov.w` in the unit loads.
* Any other `.short` is refused, as is every directive except `.text`, `.global`, `.globl`, `.align`, `.p2align` and `.long`.
* `.p2align 2,0` pads a pool with zeros, as Hitachi's assembler does.
* Keep code and pools in `.text`. Export each entry with `.global _Name`.
* Undefined names become imports. Only aligned 32-bit words can be relocated, so reach other functions through a `.long`.

Probe and record it as you would C, but without `strategy`, `compiler` or `sections`:

```sh
python3 q3.py probe src/path/name.s OFFSET SIZE
```

## What the verifier does

`match` compiles every unit and compares its code and its C and D sections with the disc, after adding the recorded addresses. It also checks each unit's size, exports and SHA-256. A B section has no bytes to compare; its address must lie after the loaded image.

It builds a complete image from the units and fills the gaps from the disc. Every span has one owner, and unclaimed bytes belong to `disc`. After the whole image passes its SHA-256 check, `match` writes `build/Q3_USA.BIN` and `build/match.json`. It deletes the old copies first, so a failed compile or comparison leaves neither.

A match proves the bytes. It doesn't prove that the source is the original, or that every function boundary is right. The percentages that `match` prints count only hinted functions, in C and assembly together. The byte totals in `build/match.json` keep the two apart, as `compiled_bytes` and `assembly_bytes`.

`python3 q3.py match --hash-only` needs no disc. It shows only that the compiled bytes agree with the recorded hashes.

### Compiler selection

For R13, `SHC_DIR` selects a directory that contains `shc.exe`. Otherwise `local/kodachi` takes precedence over `local/r13`. R11 always comes from `local/r11`. R27 comes from the directory in `SHC_R27`, or from `/opt/katana-shc/R4/utl/Dev/Hitachi` if that isn't set.

The original Windows compilers run directly on Windows and through Wibo on Linux; `WIBO` selects the Wibo executable.

Each C file compiles alone in a temporary directory. Objects are cached in `build/cache` by source, flags and compiler files.

## Approved exceptions, 2026-12-22

Matt approved these three:

* **`#pragma inline_asm`**, only in `shinobi/syCache.c`, `shinobi/syIntCtrl.c` and, since 2026-12-24, `sofdec/adx_fcch.c`. All three are C with inline_asm helpers in the SDK. Matt also approved it for `mwPlySh4CpyMem`, but that form does not match, so it is a `.s` unit; see [the intro notes](history.md#introbin-2026-12-24). SHC writes assembly for them, and Hitachi's `asmsh.exe` assembles it. `ASMSH` gives the path of `asmsh.exe`; the default is `local/katana/sdk/UtlDevHitachi/asmsh.exe`.
* **The mnemonic `brk`** in `.s` units. GNU `as` doesn't have it, so `tools/assembler.py` encodes it as 0x003b.
* **Units below offset 0x80**, for the program entry, `shinobi/strt1.s`, at offset 0.

## Maps and independent checks

These files supplied leads for names and boundaries. Verify every lead in context.

* `build/strings.tsv` lists printable, NUL-terminated runs of at least five characters, with possible pointer slots. 3,818 runs have at least one pointer. Some apparent strings are instructions.
* `build/pointers.tsv` joins aligned words that point into the image to the MOV.L instructions that may load them.
* [source-hints.tsv](../config/source-hints.tsv) maps 766 disc offsets to one source file and line each in [id's GPL release at dbe4ddb](https://github.com/id-Software/Quake-III-Arena/tree/dbe4ddb10315479fc00086f08e25d968b4b43c49/code). It comes from exact matches of whole strings of at least eight characters to simple unescaped literals in C files. The project doesn't import the PC code.
* [sdk-hints.tsv](../config/sdk-hints.tsv) records one Katana R11b library member for each distinct offset and size. Its 159 spans cover 33,208 bytes, fixups included, and count as leads, not as source. R10 and 2.00J also matched some of them, and the versions and build dates in the game differ from stock R11b. Don't infer the retail SDK release from this file.

To recreate the larger string map, `build/reference.tsv`, which found 1,296 offsets across 157 files including ambiguous matches:

```sh
python3 q3.py reference /path/to/Quake-III-Arena
```

To recreate the SDK comparison, `build/sdk.tsv`, supply a Dreamcomp checkout that you trust, because the tool imports its SYSROF reader:

```sh
python3 tools/sdk.py ../dreamcomp /path/to/Katana-R11b /path/to/2.00J /path/to/Katana-R10
```

It looks for a unique even placement of every known byte outside 32-bit fixups. It requires at least 32 compared bytes and a run of 16 bytes, and skips unsupported members. Those three library sets gave 365 hits before deduplication. The tested revisions were Dreamcomp `3a7c0caeb10bc9f1dffe69bb24a6678ab2963f48` and Kodachi `4b83f3f94dfa9b4ec118e041a2ebbaef49118b0c`.

## Companion projects

| Project | Useful precedent |
|---|---|
| dreamcomp | SYSROF library parsing, compiler experiments and separating evidence from byte credit |
| sonic-adventure | Region-specific input hashes and profiles for multiple compiler generations |
| sonic-adventure-2 | GDI mapping, Shinobi startup bounds, per-unit matching and the stock tool download pins |
| jet-set-radio | Separates game and support programs. Its CodeWarrior results show why SDK identification alone cannot decide a compiler. |
| shcdecomp (Kodachi) | Builds native SHC stages and makes it possible to compare releases and investigate optimizer choices without Windows binaries |

## Original bugs, 2026-12-23

The comment review listed about 90 possible bugs. Each one was checked in the source. Every function has the same bytes as the disc, so a true fault is a fault of the original, and a fix would break the match. The source keeps them all.

The check is a reading of the code. None of these faults was shown on a console. Where the condition is not confirmed, the table says so.

### Engine and game

| File | Fault | When it shows |
| --- | --- | --- |
| `botlib/ea.c` | `ACTION_JUMPEDLASTFRAME` and `ACTION_MOVELEFT` share bit 128 | a bot moves left and jumps |
| `botlib/ai_gen.c` | `GeneticSelection` draws `select` and never uses it | always |
| `botlib/precomp.c` | the `__LINE__` and `__FILE__` tokens are returned as pointers to a dead local | a script uses such a macro in a define |
| `botlib/precomp.c` | two `strncat` limits leave no room for the NUL or for the text already there | a macro argument of 63 characters, or an include path of 64 |
| `client/cl_parse.c` | svc 9 uses the local player index from the message unchecked | a server sends 4 or more |
| `client/cl_keys.c` | `Key_ClearStates` passes a local player where `CL_KeyEvent` takes a controller | player and controller numbers differ |
| `game/g_session.c` | no team is assigned when the model skin is not red or blue | a team game without a `team` key |
| `game/g_items.c` | the bot test looks at the item and not at the player | `dmflags` has permanent powerups and a bot takes one |
| `misc/fn_8c0531d8.c` | the results of two syCfg calls are not checked | the flash read fails |
| `qcommon/cm_trace.c` | the inverse rotation only negates the angles (an id FIXME) | a model that turns about more than one axis |
| `qcommon/q_shared.c` | `fn_8c06beae` with flags 3 also keeps `*`, `#` and `,` | a phone number has them |
| `server/sv_ccmds.c` | `kick` reads any argument that starts with a digit as a slot | a name such as `3dfx` |
| `server/sv_ccmds.c` | `dumpuser` prints the usage text of `info` | no argument |
| `server/sv_snapshot.c` | a snapshot can keep the old entity list or area size | an early return, or all its clients are skipped |
| `server/sv_init.c, sv_snapshot.c` | arrays of 4 are filled up to `sv_maxclients` | **Condition not confirmed:** `sv_maxclients` above 4 |

### Audio64 and Kamui2

| File | Fault | When it shows |
| --- | --- | --- |
| `sdk/audio64/amheap.c` | the alignment test of a fixed block looks at the purgable table | a debug check only |
| `sdk/kamui/fn_8c0c9490.c` | the old interrupt vector is restored only when another one replaced ours | removal |
| `sdk/kamui/fn_8c0db090.c` | the scan line test reads bit 18, while the field bit is bit 10 | interlaced modes |
| `sdk/kamui/fn_8c0dace0.c` | `kmyGetRenderPacket` returns 0 also when no packet is free | 8 packets in use |
| `sdk/kamui/fn_8c0dace0.c` | `kmyReleaseRenderPacket` does not check that the packet is in use | a second release |
| `sdk/kamui/kmyMoveParameterBoundary.c` | the lower limit test adds the size, but the move subtracts it | a move down below the base |
| `sdk/kamui/kmyCopyToTexture.c` | the callback is not called, and the DMA handle can stay unset | a DMA copy of less than 32 bytes |

### Modem

| File | Fault | When it shows |
| --- | --- | --- |
| `atcom.c` | `AT%L` and its write form accept an address that is not a multiple of 4 | such an address |
| `bl.c` | two day counts come from `wait` and not from `elapsed` | a day or more has passed |
| `cmm.c, util_mod.c` | the parity code counts bit 7 but never clears it | **Condition not confirmed:** a character with bit 7 set |
| `cmm.c` | a signed character is compared with an unsigned one | a control character of 0x80 or more |
| `dce.c` | a flush can set transmit phase 4, which the async transmitter does not handle | **Condition not confirmed:** more than 64 bytes left in async mode |
| `line_est.c` | rate 38 has no case and gives 0 | rate 38 |
| `line_est.c` | a maximum rate of 0 (no limit) lowers the minimum to 0 | a `+MS` minimum without a maximum |
| `pacing.c` | the loop stops only when `queued` is equal to `budget` | more bytes wait than the budget |
| `roc_cc.c` | the first tone sets the gap length from the clock value | the first tone after a reset |
| `roc_k56.c` | the gain index is limited to 50, but the table has 25 entries | **Condition not confirmed:** a level of 44 or more |
| `roc_k56.c` | `bits &= 0x80` clears every V.32 rate bit | V.32 with trellis at 9600 |
| `roc_k56.c` | the receive level wraps below 0, and is not converted for some modes | a strong signal, or a mode without a case |
| `roc_k56.c` | a short delay becomes a very long one instead of 0 | modes 0x46 to 0x4c |
| `roc_k56.c` | error 1470 leaves the interrupt handler without its cleanup | more than 50 passes in one interrupt |
| `roc_wa.c` | `slow` is not initialised | a K56 rate above the three lowest |
| `roc_wa.c` | `MeasurePeak` divides by the average without a test for 0 | **Condition not confirmed:** the pump reads 0 |
| `tci_modm.c` | a backspace makes the parser read the wrong number | `ATS5=32` and then a backspace |
| `tci_modm.c` | the command length is checked after the store | a command of 42 characters |
| `v14.c` | data overwrites the waiting XON or XOFF | data is ready at the same time |
| `v25ter.c` | the 600 bit/s test for Bell exists only for transmit | receive range of 600 only |
| `v25ter.c` | `RateDown` gives 55 and not 56 | a speed above 56000 |
| `v42.c` | break setting 6 does not wait for the data | **Condition not confirmed:** `OIS(1) & 6` is 6 |
| `v42.c` | the maker group test uses OR, so it does not require the group byte 0xff | other XID groups |
| `v42.c` | a TEST command of the peer counts as our own reply | loopback test |
| `v42.c` | the break length is read when it is absent, and ignored when it is there | a break frame |
| `v42.c` | a full data frame waits for 3 more bytes | more data waits in the DTE |
| `v42bis.c` | a codeword is counted twice | a string ends at the last node |
| `vxd_int.c` | the escape guard limit has 8 bits, but the clock has 32 | after 2.55 s |

### NexGen and runtime

| File | Fault | When it shows |
| --- | --- | --- |
| `nexgen/ngos_ngdclan_ad274.c` | the packet data goes to the free list, not the buffer header | the LAN adapter refuses the buffer |
| `nexgen/ngip_ip_adf6c.c` | a datagram that arrived in fragments is joined and then dropped | any such datagram |
| `nexgen/ngip_su_brecv.c` | every second chained buffer is skipped, and address 0 is read | a received chain |
| `nexgen/ngos_rawprint.c` | `%d` prints `-0` | -2147483648 |
| `runtime/_i_fmds.c` | the quotient can be one too large | the division rounds up to a whole number |
| `runtime/fn_8c0c61f4.c` | `%#x` with a precision copies a negative length | the value 0 |
| `runtime/fn_8c0c61f4.c` | the sign and `0x` count as digits, and zeros go before `0x` | `%.3d` with -5, `%#06x` with 1 |
| `runtime/fn_8c0c72e8.c` | infinity becomes 0, and -0 loses its sign | `1e1000`, `-0` |
| `runtime/fn_8c0e1254.c` | the modf helper keeps the fraction in the whole part | no effect on its caller |
| `runtime/fn_8c0e2cc0.c` | the byte before the number is read | a carry out of the first byte, no effect |
| `runtime/strstr.c` | an empty search text gives NULL | an empty `s2` |

### Shinobi

| File | Fault | When it shows |
| --- | --- | --- |
| `kdapi.c` | `kdSetCallback` replaces a callback that still waits | two calls in one frame |
| `kdapi.c` | `kdExitSystem` removes the wrong handler | always |
| `ov.c` | a new entry is stored without a test of the table size | more than 120 libraries |
| `ov.c` | `ovInit` does not clear the count | **Condition not confirmed:** the memory is not 0 at the start |
| `mpdrv.c` | the product name starts one byte early | swap mode |
| `pdPnt.c, pdTmr.c` | slot 255 is used as an array index | a port that has no slot |
| `syCfg.c` | a failed flash read gives language -48, or an ID that was not read | the flash read fails |
| `syG2/sy_g2_write.c` | the AICA FIFO limits miss the sound memory | a CPU write to sound memory |
| `syRtc.c` | the reference new moon is about one day early (from general knowledge) | the age of the moon |
| `vmsapi.c` | the removal is reported after the new card is attached | a card is replaced while its drive is busy |
| `vmsphys.c` | a write error other than `E_WRITE` counts as good | format and FAT save |
| `vmsphys.c` | `vmsfs_fclose` returns `E_OK` when nothing was saved | the card is removed, or the FAT save fails |
| `vmsphys.c` | `dirRechain` uses block 0xffff | no free block after a write error |
| `vmsphys.c` | the result of the system block write is lost | the FAT moves |
| `vmsphys.c` | `chainCheck` accepts an entry of 0 blocks, and `vmsfs_scanfile` follows the chain before the check | a damaged card |
| `vmsphys.c` | `vmsfs_rewrite_exec_file` writes from card block 0 | a program that starts at another block |

### Intro player

These come from the work on `INTRO.BIN`. The CRI and Ginsu libraries hold most of them. A comment with "Original bug" marks most of the places in the source.

| File | Fault |
| --- | --- |
| `sdk/kamui/kmSetPaletteMode.c` | the 4-bit palette copy sends every bank to bank 0 and marks no bank as changed |
| `sdk/middleware/gsc_fsg.c` | `mwGscFsgInit` and `mwGscFsgReinit` return a value that is never set |
| `sdk/middleware/gsc_gl.c` | the table is cleared before its start is aligned; a stalled round counts twice; a size is read before the null check |
| `sdk/middleware/mwsfd.c` | the `memset` of a new player has its last two arguments swapped; a failed start leaves the interrupts off; one function uses a player that is never set; two read the player before the null check |
| `sdk/middleware/mwsfdifx.c` | the display is read before the null check |
| `sdk/middleware/mwrnv2.c` | one return leaves the interrupts off; the show callback gets the object of the draw callback; the palette bank is ignored; a picture size is the size of a pointer |
| `sdk/middleware/mw_rna.c` | the last 32 bytes of the buffer stay zero, although a transfer can start up to 32 bytes into it |
| `sdk/middleware/sg_cvfs.c` | a scan can write 297 characters where the callers have room for 36; three results have no value for an unknown device |
| `sdk/sofdec/adx_baif.c`, `adx_bsps.c` | an AIFF file with no sound chunk gives an unset pointer; the values for 8-bit and 4-bit samples are replaced |
| `sdk/sofdec/adx_errs.c` | the number text goes to another buffer than the one that is read |
| `sdk/sofdec/adx_fs.c` | when the first read of `ADXF_LoadPartitionNw` fails, the load number stays set and blocks the next load |
| `sdk/sofdec/adx_sje.c` | nothing marks a filter as used; the first sample uses the filter before the null check |
| `sdk/sofdec/adx_stmc.c` | a file that does not open gives a null handle to the next calls |
| `sdk/sofdec/adx_tsvr.c` | the second header size is added before it is set when the first chunk has the header; a decoder stall in replay mode stops the player and does not replay |
| `sdk/sofdec/cmpint64.c` | two negative values compare the wrong way in the low word |
| `sdk/sofdec/mpv_vlc.c` | index 0 is not a valid code, but it decodes as the code before it |
| `sdk/sofdec/sfd_adxt.c` | the frame search reads `last` before it is set |
| `sdk/sofdec/sfd_mpvd.c` | the mask of the 18-bit rate removes bit 16 |
| `sdk/sofdec/sfd_pl2.c` | a channel changes although the function reports an error |
| `sdk/sofdec/sfd_set.c` | a condition for all handles goes only to the first one |
| `sdk/sofdec/sfd_tim.c` | one clock never sets the time while the video plays |
| `sdk/sofdec/sfh_main.c` | `strpbrk` with `"Ver."` searches for one of the characters, not for the text |

### Faults in our text

* `fn_8c0d9f28.c` and `fn_8c0dadcc.c` had the queue fields `ch2` and `pvr` swapped. Handles with flag 8 program the channel 2 registers and wait for event 18. Handles without it program the PVR DMA registers and wait for event 17.
* 22 comments and one parameter name said something that the code does not do, or did not name the fault.

### Not bugs

* `line_est.c`: the sum of modulations cannot carry, because `dp_mod_types` never has bit 23.
* `roc_wa.c`: the renegotiation timer flag is cleared at the start of each renegotiation, in `roc_k56.c`.
* `v42.c`: `bis_accept` is set only when `p0` is not 0, so one of the two passes always runs.
* `fn_8c0d9634.c`: its two callers handle zero before the call, so the digits are never all zero.
* `syCache.c`: `syCacheOCBI` aligns the address, adds the offset to the size and excludes size 0.
