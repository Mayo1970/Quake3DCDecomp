# The US disc

This page covers the US release of *Quake III Arena* for the Dreamcast (MK-51061 V0.800).

## Which file runs the game?

`QUAKE3/Q3_USA.BIN` holds the game, engine, menus, runtime and SDK libraries. The disc's other programs start it or support it.

| Disc path | LBA | Bytes | Role and evidence |
|---|---:|---:|---|
| **QUAKE3/Q3_USA.BIN** | **548308** | **1,316,164** | The game |
| 1ST_READ.BIN | 548951 | 98,692 | Ginsu launcher, named as the boot file in IP.BIN |
| GINSU.INI | 548237 | 258 | Selects INTRO first and names the transfer and reset programs |
| QUAKE3/INTRO.BIN | 437360 | 354,724 | Sofdec intro, with the game's path at file offset 0x15b44 |
| GINXFER.BIN | 548238 | 8,436 | Transfer program, with a `SNIG` header |
| GINRESET.BIN | 548162 | 153,024 | Reset program, with strings from the older Shinobi 1.62 and Kamui 1.11 |

The likely boot order is `1ST_READ.BIN`, `INTRO.BIN`, then `Q3_USA.BIN`. It is inferred from IP.BIN, `GINSU.INI` and strings in the programs, not from an emulator trace.

This project decompiles `Q3_USA.BIN` and `INTRO.BIN`. `INTRO.BIN` is not complete: see [the intro notes](history.md#introbin-2026-12-24).

## Disc layout

| Track | Contents |
|---|---|
| 1 | Low-density ISO with three text files and WARNING.DA |
| 2 | Audio |
| 3 | Start of the high-density ISO volume `QUAKE31`, at LBA 45000 |
| 4–19 | Audio |
| 20 | Rest of `QUAKE31`, from LBA 437360, including all six files above |

The volume's primary descriptor is at LBA 45016. LBAs in its directories are absolute. To get a file's first sector within its track, subtract 45000 on track 3, or 437360 on track 20.

## High-density file inventory

The volume has 477 files: five BINs, one INI, WARNING.DA, two identical copies of AUDIO64.DRV, three SFD movies, six DM3 demos, 230 PVRs and 229 ZIPs. The title and loading assets, player models, sounds and level data are all outside the game executable.

- **Levels:** 38 directories, DC_MAP01–24, DC_SS201–205 and DC_SS401–409. The ZIPs contain 38 AAS files and 39 BSPs, including the UI map `maps/p_tube.bsp`.
- **Assets:** the ZIPs include 6,769 PVRs, 2,884 ADPs and 1,703 MD3s, counting duplicates.
- **Bots:** 38 nested ZIPs, all with the same SHA-256. Each has 104 `.c` and six `.h` files. These are bot definitions and scripts, such as `botfiles/bots/anarki_c.c`.
- **Demos:** all six give their version as `Q3 1.11 win-x86 Nov 29 1999` and their protocol as 43, which suggests that they were recorded on a PC. They don't show which source revision the Dreamcast port used.
- **Code and symbols:** no QVM, ELF, linker map or symbol file appears in the ISO or ZIP listings. The game, cgame and menu code is in `Q3_USA.BIN`. The search went by file extension, so it can't rule out a format embedded in another file.

### List the files on your disc

```sh
python3 q3.py start "/path/to/game.chd"
```

Give the path of a CHD or GDI even if you have run `start` before. Without a path, `start` uses the copy in `orig/` and doesn't read the disc again. A `Q3_USA.BIN` on its own can't produce these lists:

| Output | Contents |
|---|---|
| `build/disc.tsv` | LBA, size and path of every file |
| `build/archives.tsv` | Name, size and CRC-32 of every ZIP entry. Entries in the nested bot ZIP are listed once, under its SHA-256 |
| `build/disc.json` | File counts and the demos' map, protocol and version |

`start` keeps only the six files in the first table, in `orig/`. It doesn't unpack the assets, and it doesn't verify the audio tracks or every asset's contents.

## Main image layout

`Q3_USA.BIN` is a raw little-endian SH-4 image loaded at **0x8c010000**. Offsets in this project are file offsets, so address = offset + 0x8c010000.

| File offset | Contents |
|---|---|
| 0x0 | Boot stub |
| 0x80–0xd335a | Code, with literal pools, padding, tables and some embedded data |
| 0xd335a–0x108340 | Padding and a bounds table, then data that includes the source names and most of the library identifiers below |
| 0x108340–0x13da60 | Startup code, then more code with the same kinds of data |
| 0x13da60–0x141544 | A bounds table, then data that includes the syStart and Shinobi identifiers |

Each range excludes its end offset. The edges of the two code ranges are provisional, and the ranges include data, so don't measure progress against their size; [function-hints.tsv](../config/function-hints.tsv) has heuristic function boundaries.

The boot stub loads the address 0x8c118340 from offset 0x2c and jumps to it, at offset 0x108340. The startup code there loads 0x8c0559d6 from 0x108490 and calls it at 0x108360. Offset **0x459d6** is the entry point of the game. The recovered source has `main` there, in [dc_main.c](../src/dc/dc_main.c).

Two more things support the base address. The bounds table at 0x13da60 starts with 0x8c010000, 0x8c010060, 0x8c010060 and 0x8c010080. Thousands of aligned words also point to strings when read with this base.

## Evidence for Katana

**The port uses the Katana SDK.** The strongest evidence is in the game itself, which contains build identifiers from Katana's libraries:

| File offset | Identifier | Date |
|---|---|---|
| 0xea943 | Kamui2 16,5,4,1 | September 26 2000 |
| 0xebde1 | Audio64 11.0.h.2 | September 26 2000 |
| 0xec519, 0xec5bd, 0xecf41 | NexGen modem, LAN and IP 1.2 | October 12 2000 |
| 0x13db5d | syStart 1.17 | August 8 2000 |
| 0x13dc44 | Shinobi 1.63 | September 29 2000 |

The game's code also matches members of the Katana libraries. An early search, using signatures from the R11b SDK alone, gave 159 distinct leads covering 33,208 bytes. That total includes relocation words, which the comparison masked. The boot stub and startup tables resemble those in the Sonic Adventure projects.

## Source names in the image

Each string names a source file, which suggests that code from that file is in the image. Strings can be shared, so one alone doesn't show which file a function belongs to.

| File offset | Source file |
|---|---|
| 0xda780 | dc/dc_logo.c |
| 0xda808 | dc/dc_audio.c |
| 0xda84c | dc/dc_file.c |
| 0xdaa20 | dc/dc_init.c |
| 0xdac08 | dc/dc_gl.c |
| 0xdfff8 | qcommon/msg.c |
| 0xe11d8 | renderer/tr_bsp.c |
| 0xe1a98 | renderer/tr_main.c |

## The copy examined

These findings come from a CHD with SHA-1 `7b6107c4b82105f3e16ff3a636f758fb781e106a` and data SHA-1 `8544ee29a05286d589f530881861bc43d3cf8453`. Yours can differ: `start` checks the extracted files against [SHA256SUMS](../config/SHA256SUMS), not the CHD, so a differently compressed copy can work.

IP.BIN gives the product as `MK-51061`, the version as `V0.800`, the region as U and the date as `20001004`. The NexGen identifiers are dated eight days later, so the header date doesn't establish when the final build was made.
