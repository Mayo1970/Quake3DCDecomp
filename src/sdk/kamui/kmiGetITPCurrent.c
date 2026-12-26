/* Kamui2 kmiGetITPCurrent (0xcf058): reads the PVR's TA_ITP_CURRENT and TA_NEXT_OPB registers into a block. */
#define TA_NEXT_OPB 0x134
#define TA_ITP_CURRENT 0x138

typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD pad[16];
    KMDWORD itp0;
    KMDWORD itp1;
} KmyItp;

KMDWORD fn_8c0d9e5a(KMDWORD off);

void kmiGetITPCurrent(KmyItp *p)
{
    p->itp0 = fn_8c0d9e5a(TA_ITP_CURRENT);
    p->itp1 = fn_8c0d9e5a(TA_NEXT_OPB);
}
