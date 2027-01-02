/* Shinobi syIntChkDump: when the address checker traps, dumps the saved registers
   and the hardware registers in reg_tbl, then waits for RETURN. */
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;

Sint32 syIntAdrChk_init(void);
void syIntAdrChk_prints(const char *s);
void syIntAdrChk_printh(Uint32 v);
Sint32 syIntAdrChk_getchar(void);
void syIntAdrChk_finish(void);

static const Uint32 *const reg_tbl[69] = {
    (Uint32 *)0xff000010, (Uint32 *)0xff00001c, (Uint32 *)0xff000038, (Uint32 *)0xff00003c,
    (Uint32 *)0xffa00000, (Uint32 *)0xffa00004, (Uint32 *)0xffa00010, (Uint32 *)0xffa00014,
    (Uint32 *)0xffa0001c, (Uint32 *)0xffa00020, (Uint32 *)0xffa00028, (Uint32 *)0xffa0002c,
    (Uint32 *)0xffa00030, (Uint32 *)0xffa00034, (Uint32 *)0xffa0003c, (Uint32 *)0xffa00040,
    (Uint32 *)0xa05f6800, (Uint32 *)0xa05f6804, (Uint32 *)0xa05f6810, (Uint32 *)0xa05f6814,
    (Uint32 *)0xa05f6c04, (Uint32 *)0xa05f6c10, (Uint32 *)0xa05f7404, (Uint32 *)0xa05f7408,
    (Uint32 *)0xa05f740c, (Uint32 *)0xa05f7800, (Uint32 *)0xa05f7804, (Uint32 *)0xa05f7808,
    (Uint32 *)0xa05f780c, (Uint32 *)0xa05f7810, (Uint32 *)0xa05f7820, (Uint32 *)0xa05f7824,
    (Uint32 *)0xa05f7828, (Uint32 *)0xa05f782c, (Uint32 *)0xa05f7830, (Uint32 *)0xa05f7840,
    (Uint32 *)0xa05f7844, (Uint32 *)0xa05f7848, (Uint32 *)0xa05f784c, (Uint32 *)0xa05f7850,
    (Uint32 *)0xa05f7860, (Uint32 *)0xa05f7864, (Uint32 *)0xa05f7868, (Uint32 *)0xa05f786c,
    (Uint32 *)0xa05f7870, (Uint32 *)0xa05f7c00, (Uint32 *)0xa05f7c04, (Uint32 *)0xa05f7c08,
    (Uint32 *)0xa05f7c0c, (Uint32 *)0xa05f7c10, (Uint32 *)0xa05f8020, (Uint32 *)0xa05f802c,
    (Uint32 *)0xa05f8044, (Uint32 *)0xa05f8048, (Uint32 *)0xa05f8050, (Uint32 *)0xa05f8054,
    (Uint32 *)0xa05f8058, (Uint32 *)0xa05f805c, (Uint32 *)0xa05f8060, (Uint32 *)0xa05f8064,
    (Uint32 *)0xa05f8124, (Uint32 *)0xa05f8128, (Uint32 *)0xa05f812c, (Uint32 *)0xa05f8130,
    (Uint32 *)0xa05f8134, (Uint32 *)0xa05f8138, (Uint32 *)0xa05f8148, (Uint32 *)0xa05f814c,
    (Uint32 *)0xa05f8150
};

static Uint32 *ctx_regs;

void syIntAdrChk_dumpline(const char *label, Sint32 start, Sint32 count);

void syIntChkDump(Uint16 code, Uint32 *regs)
{
    Sint32 mode;
    Uint32 sp;
    Sint32 i;

    switch (code) {
    case 0x300:
    case 0x340:
    case 0x380:
    case 0x3c0:
        break;
    default:
        return;
    }
    ctx_regs = regs;
    mode = syIntAdrChk_init();
    syIntAdrChk_prints("\r\n --- ADDRESS CHECKER TRAP --- \r\n");
    syIntAdrChk_dumpline("FR0-7:    ", 10, 8);
    syIntAdrChk_dumpline("FR8-15:   ", 18, 8);
    syIntAdrChk_dumpline("FR0-7(B): ", 26, 8);
    syIntAdrChk_dumpline("FR8-15(B):", 34, 8);
    syIntAdrChk_prints("FPUL: ");
    syIntAdrChk_printh(ctx_regs[42]);
    syIntAdrChk_prints(" FPSCR: ");
    syIntAdrChk_printh(ctx_regs[43]);
    syIntAdrChk_dumpline("\r\nR0-7:     ", 45, 8);
    sp = ctx_regs[60];
    ctx_regs[60] = ctx_regs[1];
    syIntAdrChk_dumpline("R8-15:    ", 53, 8);
    ctx_regs[60] = sp;
    syIntAdrChk_dumpline("\r\nR0-7(B):  ", 2, 8);
    syIntAdrChk_prints("MACL: ");
    syIntAdrChk_printh(ctx_regs[60]);
    syIntAdrChk_prints(" MACH: ");
    syIntAdrChk_printh(ctx_regs[61]);
    syIntAdrChk_prints("\r\nVBR: ");
    syIntAdrChk_printh(ctx_regs[62]);
    syIntAdrChk_prints(" GBR: ");
    syIntAdrChk_printh(ctx_regs[63]);
    syIntAdrChk_prints(" DBR: ");
    syIntAdrChk_printh(ctx_regs[0]);
    syIntAdrChk_prints("\r\nPR: ");
    syIntAdrChk_printh(ctx_regs[64]);
    syIntAdrChk_prints(" PC: ");
    syIntAdrChk_printh(ctx_regs[65]);
    syIntAdrChk_prints(" SR: ");
    syIntAdrChk_printh(ctx_regs[66]);
    for (i = 0; i < 69; i++) {
        if (i % 4 == 0)
            syIntAdrChk_prints("\r\n");
        syIntAdrChk_printh((Uint32)reg_tbl[i]);
        syIntAdrChk_prints(":");
        syIntAdrChk_printh(*reg_tbl[i]);
        syIntAdrChk_prints(" ");
    }
    syIntAdrChk_prints("\r\n");
    switch (mode) {
    case 0:
        syIntAdrChk_prints("Please, cancel the interrupt from ADRESS CHECKER,\r\n then hit RETURN key.");
        break;
    case 1:
    default:
        syIntAdrChk_prints("Please, cancel the interrupt from ADRESS CHECKER.");
        break;
    }
    while ((char)syIntAdrChk_getchar() != 13)
        ;
    *(volatile Uint32 *)0xff000024 = code;
    syIntAdrChk_finish();
}

void syIntAdrChk_dumpline(const char *label, Sint32 start, Sint32 count)
{
    Sint32 i;

    syIntAdrChk_prints(label);
    for (i = start; i < start + count; i++) {
        syIntAdrChk_printh(ctx_regs[i]);
        syIntAdrChk_prints(" ");
    }
    syIntAdrChk_prints("\r\n");
}
