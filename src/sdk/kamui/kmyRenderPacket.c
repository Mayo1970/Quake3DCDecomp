/* Kamui2 kmyRenderPacket (0xcace0): eight render packets allocated from a bit mask. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD id;
    KMDWORD pad[10];
} KmyRenderPacket;

typedef struct {
    char pad[0x248];
    KMDWORD used;
    KMDWORD count;
    KMDWORD pad250;
    KmyRenderPacket packets[8];
} KmyRenderState;

extern volatile KmyRenderState kmyTAExtension;

int kmyIsRenderPacket(KmyRenderPacket *pkt)
{
    KmyRenderState *s;
    int i;
    int found;

    found = 0;
    s = (KmyRenderState *)&kmyTAExtension;
    for (i = 0; i < 8; i++) {
        if (&s->packets[i] == pkt) {
            found = 1;
        }
    }
    return found;
}

int kmyGetRenderPacket(KmyRenderState *s, KmyRenderPacket **out)
{
    int i;
    KmyRenderState *t;

    if (s != 0) {
        t = s;
        for (i = 0; i < 8; i++) {
            if ((t->used & (1 << i)) == 0) {
                t->used |= 1 << i;
                t->packets[i].id = i;
                t->count++;
                *out = &t->packets[i];
                break;
            }
        }
        return 0;
    }
    return 0xeeee;
}

int kmyInitializeAllRenderPackets(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        kmyTAExtension.packets[i].id = i;
    }
    return 0;
}

int kmyInitializeRenderPacket(void)
{
    return 0;
}

int kmyReleaseRenderPacket(KmyRenderPacket *pkt)
{
    KmyRenderState *s;
    KmyRenderPacket *p;

    if (kmyIsRenderPacket(pkt) == 0) {
        return 0xeeee;
    }
    p = pkt;
    s = (KmyRenderState *)&kmyTAExtension;
    s->used &= ~(1 << p->id);
    s->count--;
    return 0;
}

int kmyConnectRenderPacket(void)
{
    return 0;
}

int kmyDisnnectRenderPacket(void)
{
    return 0;
}
