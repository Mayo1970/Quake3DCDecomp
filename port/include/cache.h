/* The SH-4 cache and status register helpers that syCache.c and syIntCtrl.c write with #pragma inline_asm. */
#ifndef PORT_CACHE_H
#define PORT_CACHE_H

#define PORT_LINES(name, op) \
    PORT_INLINE void name(unsigned long address, unsigned long size) \
    { \
        unsigned long lines = (size + 31) >> 5; \
        do { \
            __asm__ __volatile__(op " @%0" : : "r"(address) : "memory"); \
            address += 32; \
        } while (--lines); \
    }

PORT_LINES(port_pref_lines, "pref")
PORT_LINES(ocbi_lines, "ocbi")
PORT_LINES(ocbp_lines, "ocbp")
PORT_LINES(ocbwb_lines, "ocbwb")
#define pref_lines(address, size) port_pref_lines((unsigned long)(address), size)

/* Continue in P2, uncached. The return address stays in P1, so the caller goes back to cached code. */
PORT_INLINE void enter_p2(void)
{
    unsigned long p2 = 0xa0000000;
    __asm__ __volatile__("mova 1f,r0\n\tor r0,%0\n\tjmp @%0\n\tnop\n\t.balign 4\n1:" : "+r"(p2) : : "r0", "memory");
}

PORT_INLINE void eight_nops(void)
{
    __asm__ __volatile__("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop");
}

/* Apply op to each cached line from first to last, found through the address array in entries from..to-1.
   With ram set, half of these entries are RAM, so stop after entry stop. index is the entry's part of the address. */
#define PORT_ENTRIES(name, op, from, to, stop, index) \
    PORT_INLINE void name(unsigned long first, unsigned long last, int ram) \
    { \
        unsigned long area = first & 0x80000000; \
        unsigned long entry; \
        first &= 0x7fffffff; \
        for (entry = (from); entry < (to); entry += 32) { \
            unsigned long line = *(volatile unsigned long *)(0xf4000000 | entry) & 0x1ffffc00; \
            line |= entry & (index); \
            if (line >= first && line <= last) { \
                __asm__ __volatile__(op " @%0" : : "r"(line | area) : "memory"); \
            } \
            if (ram && entry == (stop)) { \
                break; \
            } \
        } \
    }

#define PORT_HALVES(op, mnemonic) \
    PORT_ENTRIES(op##_low, mnemonic, 0, 0x2000, 0xfe0, 0x1fff) \
    PORT_ENTRIES(op##_high, mnemonic, 0x2000, 0x4000, 0x2fe0, 0x3fff) \
    PORT_ENTRIES(op##_high_ix, mnemonic, 0x2000, 0x4000, 0x2fe0, 0x1fff)

PORT_HALVES(ocbi, "ocbi")
PORT_HALVES(ocbp, "ocbp")
PORT_HALVES(ocbwb, "ocbwb")

PORT_INLINE void port_movcal(void *address, unsigned long data)
{
    register unsigned long value __asm__("r0") = data;
    __asm__ __volatile__("movca.l %0,@%1" : : "z"(value), "r"(address) : "memory");
}

/* syIntCtrl.c: purge the lines of size bytes, and one more. */
PORT_INLINE void purge_lines(void *address, long size)
{
    ocbp_lines((unsigned long)address, ((unsigned long)size & ~31ul) + 32);
}

/* clear SR.BL */
PORT_INLINE void unblock_exceptions(void)
{
    _builtin_set_cr(_builtin_get_cr() & ~0x10000000);
}

#endif
