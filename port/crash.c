/* The crash, hang and fatal error screen of the port. It writes to the frame buffer that the display shows now.
   Adapted from engine/dc/crash.c of the Jet Set Radio project, MIT, see LICENSE.sonic-adventure. */
#include "crash.h"

typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;

#define REG(address) (*(volatile Uint32 *)(address))
#define BORDER_COLOR REG(0xa05f8040)
#define FB_R_CTRL REG(0xa05f8044)
#define FB_R_SOF1 REG(0xa05f8050)
#define FB_R_SOF2 REG(0xa05f8054)
#define VO_CONTROL REG(0xa05f80e8)
#define TEA REG(0xff00000c)
#define TRA REG(0xff000020)
#define EXPEVT REG(0xff000024)
#define VIDEO_RAM ((volatile Uint32 *)0xa5000000)
/* P1 does not use the TLB, so a read through it cannot raise a second TLB miss. */
#define P1 0x80000000UL

/* The words that crash.s and syIntMasterISR push. r[0] to r[7] are bank 1 there, not the values of the game. */
typedef struct {
    Uint32 fpscr, fpul, handler_sr, r[15];
    Uint32 macl, mach, vbr, gbr, pr, pc, sr;
} frame_t;

enum {
    SR_RB = 0x20000000,
    VIDEO_BLANK = 8,
    WIDTH = 640,
    LEFT = 44,
    TOP = 68,
    SCALE = 3,
    CELL_W = 4 * SCALE,
    CELL_H = 6 * SCALE,
    COLUMNS = 46,
    ROWS = 19,
    VRAM_BYTES = 8 * 1024 * 1024,
    STACK_WORDS = 1024,
    MAX_CALLERS = 9,
    HANG_SECONDS = 30,
    STALL_SECONDS = 10,
    /* TMU1 counts at 50 MHz / 64 */
    ONE_SECOND = 50000000 / 64 - 1
};

extern volatile int s_vblankCount;

int syTmrInt1Set(Uint32 count, void (*fn)(void *), void *arg);
void syTmrInt1Cancel(void);
int __real_kmEndScene(void *config);
void __real_syBtExit(void);

static char screen[ROWS][COLUMNS];
static char lastError[2 * COLUMNS];
static volatile int frames;

/* 3 by 5 dots, one octal digit per row, for ' ' to '_' */
static const Uint16 glyphs[64] = {
    000000, 022202, 055000, 057575, 000000, 051245, 000000, 022000, 024442, 021112, 005250, 002720, 000024, 000700,
    000002, 011244, 075557, 026227, 071747, 071717, 055711, 074717, 074757, 071111, 075757, 075717, 002020, 002024,
    012421, 007070, 042124, 071202, 000000, 025755, 065656, 074447, 065556, 074647, 074644, 074557, 055755, 072227,
    011157, 055655, 044447, 057755, 057775, 075557, 075744, 075571, 065655, 074717, 072222, 055557, 055552, 055775,
    055255, 055222, 071247, 064446, 044211, 031113, 025000, 000007
};

static Uint16 glyph(int c)
{
    if (c >= 'a' && c <= 'z') {
        c -= 'a' - 'A';
    }
    return c >= ' ' && c <= '_' ? glyphs[c - ' '] : 0;
}

/* Interlaced fields are alternate lines of one buffer, so one pass from the lower start draws both. */
static void draw(void)
{
    static const Uint8 pixelBytes[4] = {2, 2, 3, 4};
    Uint32 bytes = pixelBytes[(FB_R_CTRL >> 2) & 3];
    Uint32 stride = WIDTH * bytes / 4;
    Uint32 words = CELL_W * bytes / 4;
    Uint32 start = FB_R_SOF1 & (VRAM_BYTES - 4);
    Uint32 other = FB_R_SOF2 & (VRAM_BYTES - 4);
    volatile Uint32 *video = VIDEO_RAM;
    int x, y, row, dot, i;

    if (other && other < start) {
        start = other;
    }
    if (start > VRAM_BYTES - (TOP + ROWS * CELL_H) * WIDTH * bytes) {
        return;
    }
    video += start / 4 + TOP * stride + LEFT * bytes / 4;
    for (y = 0; y < ROWS; y++) {
        for (x = 0; x < COLUMNS; x++) {
            volatile Uint32 *out = video + y * CELL_H * stride + x * words;
            Uint32 bits = glyph(screen[y][x]);
            for (row = 0; row < 6; row++, bits <<= 3) {
                Uint32 pixels[CELL_W];
                Uint8 *p = (Uint8 *)pixels;
                for (dot = 0; dot < 4; dot++) {
                    int on = dot < 3 && (bits & (040000 >> dot)) ? 255 : 0;
                    for (i = 0; i < (int)(SCALE * bytes); i++) {
                        *p++ = on;
                    }
                }
                for (i = 0; i < SCALE; i++, out += stride) {
                    for (dot = 0; dot < (int)words; dot++) {
                        out[dot] = pixels[dot];
                    }
                }
            }
        }
    }
}

static void clear(void)
{
    int i;

    for (i = 0; i < ROWS * COLUMNS; i++) {
        screen[0][i] = ' ';
    }
}

/* Long text continues on the next rows. */
static void text(int row, int column, const char *s, int rows)
{
    int at = column;

    for (; *s; s++) {
        if (at == COLUMNS - 1 || *s == '\n') {
            if (--rows == 0) {
                return;
            }
            row++;
            at = column;
            if (*s == '\n') {
                continue;
            }
        }
        screen[row][at++] = *s;
    }
}

static void hex(int row, int column, Uint32 value, int digits)
{
    while (digits) {
        screen[row][column + --digits] = "0123456789ABCDEF"[value & 15];
        value >>= 4;
    }
}

static const char *cause(Uint32 code)
{
    switch (code) {
    case 0x040:
    case 0x060:
        return "TLB MISS";
    case 0x080:
    case 0x0a0:
    case 0x0c0:
        return "PAGE PROTECTION";
    case 0x0e0:
        return "ADDRESS ERROR ON READ OR FETCH";
    case 0x100:
        return "ADDRESS ERROR ON WRITE";
    case 0x120:
        return "FPU EXCEPTION";
    case 0x160:
        return "TRAPA";
    case 0x180:
        return "ILLEGAL INSTRUCTION";
    case 0x1a0:
        return "ILLEGAL DELAY SLOT";
    case 0x1e0:
        return "USER BREAK";
    case 0x800:
    case 0x820:
        return "FPU DISABLED";
    default:
        return "EXCEPTION";
    }
}

static int in_ram(Uint32 address)
{
    Uint32 top = address >> 24;

    return top == 0x8c || top == 0xac || top == 0x0c;
}

/* A return address is 4 bytes after a JSR, BSRF or BSR. */
static int return_address(Uint32 address)
{
    Uint32 op;

    if ((address & 1) || !in_ram(address) || !in_ram(address - 4)) {
        return 0;
    }
    op = *(volatile Uint16 *)((address - 4) | P1);
    return (op & 0xf0ff) == 0x400b || (op & 0xf0ff) == 0x0003 || (op & 0xf000) == 0xb000;
}

static void callers(Uint32 sp)
{
    int i, count = 0;

    text(12, 1, "POSSIBLE CALLERS  +OFFSET FROM SP", 1);
    if ((sp & 3) || !in_ram(sp)) {
        text(13, 1, "INVALID STACK POINTER", 1);
        return;
    }
    for (i = 0; i < STACK_WORDS && count < MAX_CALLERS && in_ram(sp + i * 4); i++) {
        Uint32 word = *(volatile Uint32 *)((sp + i * 4) | P1);
        if (return_address(word)) {
            int row = 13 + count / 3, column = 1 + count % 3 * 15;
            text(row, column, "+", 1);
            hex(row, column + 1, i * 4, 3);
            hex(row, column + 5, word, 8);
            count++;
        }
    }
}

static void title(const char *what)
{
    clear();
    text(0, 1, "QUAKE III ARENA GCC PORT", 1);
    text(0, 28, what, 1);
    if (lastError[0]) {
        text(16, 1, "LAST GAME ERROR", 1);
        text(17, 1, lastError, 2);
    }
}

static void registers(const frame_t *frame, Uint32 sp)
{
    Uint32 bank[8], value;
    int i;

    __asm__ __volatile__("stc r0_bank,%0" : "=r"(bank[0]));
    __asm__ __volatile__("stc r1_bank,%0" : "=r"(bank[1]));
    __asm__ __volatile__("stc r2_bank,%0" : "=r"(bank[2]));
    __asm__ __volatile__("stc r3_bank,%0" : "=r"(bank[3]));
    __asm__ __volatile__("stc r4_bank,%0" : "=r"(bank[4]));
    __asm__ __volatile__("stc r5_bank,%0" : "=r"(bank[5]));
    __asm__ __volatile__("stc r6_bank,%0" : "=r"(bank[6]));
    __asm__ __volatile__("stc r7_bank,%0" : "=r"(bank[7]));
    text(4, 1, "PC             PR             SP", 1);
    hex(4, 4, frame->pc, 8);
    hex(4, 19, frame->pr, 8);
    hex(4, 34, sp, 8);
    text(5, 1, "SR             FPSCR", 1);
    hex(5, 4, frame->sr, 8);
    hex(5, 22, frame->fpscr, 8);
    for (i = 0; i < 16; i++) {
        value = i == 15 ? sp : frame->r[i];
        if (i < 8 && !(frame->sr & SR_RB)) {
            value = bank[i];
        }
        if (!(i & 3)) {
            text(7 + i / 4, 1, i == 0 ? "R00" : i == 4 ? "R04" : i == 8 ? "R08" : "R12", 1);
        }
        hex(7 + i / 4, 5 + i % 4 * 10, value, 8);
    }
    callers(sp);
}

/* The border is red too, in case the frame buffer is not on the screen. */
static void stop(void)
{
    BORDER_COLOR = 0xff0000;
    for (;;) {
        FB_R_CTRL |= 1;
        VO_CONTROL &= ~VIDEO_BLANK;
        draw();
    }
}

void port_crash_exception(const frame_t *frame)
{
    Uint32 sp, code = EXPEVT;

    __asm__ __volatile__("stc sgr,%0" : "=r"(sp));
    title("CRASH");
    hex(2, 1, code, 4);
    text(2, 7, cause(code), 1);
    text(5, 31, "AT", 1);
    hex(5, 34, code == 0x160 ? TRA >> 2 : TEA, 8);
    registers(frame, sp);
    stop();
}

void port_fatal(const char *message)
{
    _builtin_set_imask(15);
    title("FATAL ERROR");
    text(2, 1, message, 9);
    callers((Uint32)__builtin_frame_address(0));
    stop();
}

/* Com_Error jumps back to the main loop and shows nothing, so the screen keeps its last text. */
void port_note_error(const char *message)
{
    int i;

    for (i = 0; i < (int)sizeof(lastError) - 1 && message[i]; i++) {
        lastError[i] = message[i];
    }
    lastError[i] = 0;
}

/* Runs each second. It returns, so a game that was only slow can continue and draw over the screen. */
static void watch(void *arg)
{
    static int lastFrames, lastBlanks, idle, stalled;
    const char *why = 0;
    Uint32 sp;

    (void)arg;
    idle = frames == lastFrames ? idle + 1 : 0;
    stalled = s_vblankCount == lastBlanks ? stalled + 1 : 0;
    lastFrames = frames;
    lastBlanks = s_vblankCount;
    if (stalled >= STALL_SECONDS) {
        why = "NO VERTICAL BLANK FOR 10 SECONDS";
    } else if (idle >= HANG_SECONDS) {
        why = "NO NEW PICTURE FOR 30 SECONDS";
    }
    if (why) {
        /* syIntMasterISR starts its frame at the interrupted stack pointer. */
        __asm__ __volatile__("stc sgr,%0" : "=r"(sp));
        title("HANG");
        text(2, 1, why, 1);
        registers((const frame_t *)(sp - sizeof(frame_t)), sp);
        draw();
    }
    syTmrInt1Set(ONE_SECOND, watch, 0);
}

void port_watch_start(void)
{
    syTmrInt1Set(ONE_SECOND, watch, 0);
}

int __wrap_kmEndScene(void *config)
{
    frames++;
    return __real_kmEndScene(config);
}

void __wrap_syBtExit(void)
{
    syTmrInt1Cancel();
    __real_syBtExit();
}
