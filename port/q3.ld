/* Q3_USA.BIN from GCC objects. port/tools/link.py makes order_data.ld and order_bss.ld. */
ENTRY(__START_SYS)

SECTIONS
{
    . = 0x8c010000;
    /* syStart.c walks this block as an array of 32-byte library records. */
    .entry :
    {
        __START_DSGLH = .;
        src/sdk/shinobi/strt1.o(.text)
        port/globals_s.o(.entry.first)
        src/sdk/shinobi/ov.o(.data.ovg_libhdl)
        __END_DSGLH = .;
        __START_DSGLE = .;
        port/globals_s.o(.entry.last)
        __END_DSGLE = .;
    }
    ASSERT(__END_DSGLH == 0x8c010060 && __END_DSGLE == 0x8c010080, "the entry block has the wrong size")

    .text : { *(.text .text.*) }

    .data : ALIGN(32)
    {
        __START_DSG_INIT_ = .;
        *(.data.__init_*cc)
        __END_DSG_INIT_ = .;
        __START_DSG_END_ = .;
        *(.data.__end_*cc)
        __END_DSG_END_ = .;
        INCLUDE order_data.ld
        *(.rodata .rodata.* .data .data.*)
        . = ALIGN(32);
    }
    ASSERT(__END_DSG_INIT_ - __START_DSG_INIT_ == 20 && __END_DSG_END_ - __START_DSG_END_ == 8,
           "a constructor or destructor of the modem code is missing")

    .bss (NOLOAD) : ALIGN(32)
    {
        __START_B = .;
        INCLUDE order_bss.ld
        *(.bss .bss.* COMMON)
        . = ALIGN(32);
        __END_B32 = .;
    }

    /* The file is loaded where it runs, so _INITSCT gets nothing to copy and one block to clear.
       The heap starts at __END_BSG32. */
    __START_D = .; __START_D32 = .; __START_R = .; __END_R = .; __START_R32 = .; __END_R32 = .;
    __END_B = .; __START_B32 = .; __START_BSG = .; __END_BSG = .; __START_BSG32 = .; __END_BSG32 = .;
    __START_DSG = .; __START_DSG32 = .; __START_RSG = .; __END_RSG = .; __START_RSG32 = .; __END_RSG32 = .;
    __START_D_INIT_ = .; __END_D_INIT_ = .; __START_D_END_ = .; __END_D_END_ = .; __START_G0 = .;
    INCLUDE order_empty.ld
    ASSERT(. < 0x8c800000, "too little RAM is left for the heap")

    /* ld makes these for a shared library's relocations. Here they must stay empty. */
    .rela.dyn : { *(.rela.*) }
    ASSERT(SIZEOF(.rela.dyn) == 0, "the file has dynamic relocations")

    .comment 0 : { *(.comment) }
    .debug_aranges 0 : { *(.debug_aranges) }
    .debug_info 0 : { *(.debug_info) }
    .debug_abbrev 0 : { *(.debug_abbrev) }
    .debug_line 0 : { *(.debug_line) }
    .debug_line_str 0 : { *(.debug_line_str) }
    .debug_str 0 : { *(.debug_str) }
    .debug_frame 0 : { *(.debug_frame) }
    .debug_loclists 0 : { *(.debug_loclists) }
    .debug_rnglists 0 : { *(.debug_rnglists) }
    /DISCARD/ : { *(.eh_frame) }
}

/* Names that another unit gives to an object. The addresses in the names are the original ones. */
_fn_8c041a58 = _CG_RegisterClientModelname;
_fn_8c0420c2 = _CG_ScanForExistingClientInfo;
_g_8c101af4 = _g_botInfos;
_g_8c101b74 = _g_arenaInfos;
_g_8c102154 = _next;
_g_8c109f5c = _g_8c109f54 + 8;
_g_8c10bf94 = _fadeMenu;
_g_8c10d8f0 = _g_8c10d8e8 + 8;
_g_8c10f398 = _amg_callback;
_g_8c10f3b8 = _acg_installed;
_S49_options = _Sregisters + 49;
