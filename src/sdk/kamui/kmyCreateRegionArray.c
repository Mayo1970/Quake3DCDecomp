/* Kamui2 region array setup: places each pass's lists in memory and writes the region array that points to them.
   The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */
typedef unsigned long KMDWORD;
typedef struct {
    KMDWORD flags;
    KMDWORD start;
} KmyPass;

typedef struct {
    KMDWORD base;
    KMDWORD size;
    KMDWORD isp_base;
    KMDWORD table;
    KMDWORD ol_base;
    KMDWORD isp_limit;
    KMDWORD ol_limit;
    KMDWORD next_opb;
    KMDWORD tile_clip;
    KMDWORD bg_base;
    KMDWORD x28;
    KMDWORD x2c;
    KmyPass pass[8];
} KmySub;

typedef struct {
    KMDWORD index;
    KMDWORD x;
    KMDWORD y;
    KMDWORD w;
    KMDWORD h;
    KMDWORD empty;
    KMDWORD last;
    KMDWORD pad;
} KmyTile;

typedef struct {
    KMDWORD id;
    KMDWORD write_ctrl;
    KMDWORD bg_tag;
} KmyRegs;

typedef struct {
    KMDWORD x0;
    KMDWORD w;
    KMDWORD h;
    KMDWORD npass;
    KMDWORD index;
    void (*callback)(KmyTile *tile);
    KmySub sub;
    KmyRegs *regs;
} KmyHandle;

typedef struct {
    KMDWORD none;
    KMDWORD start;
    KMDWORD size;
} KmyList;

typedef struct {
    KmyList ctl;
    KmyList x;
    KmyList list[5];
} KmyPassInfo;

typedef struct {
    KMDWORD ctrl;
    KMDWORD ptr[5];
} KmyRegion;
int kmyiCheckNativeHandle(KmyHandle *h);
int kmyCopyToFrameBuffer(KMDWORD offset, void *src, KMDWORD size);

extern volatile KMDWORD kmyDeviceFlags;

static const KMDWORD list_size[4] = { 0, 8, 16, 32 };

int kmyWriteDummyRegion(KMDWORD dst)
{
    volatile KMDWORD offset;
    KmyRegion r;
    offset = dst;
    r.ctrl = 0x10000000;
    r.ptr[0] = 0x80000000;
    r.ptr[1] = 0x80000000;
    r.ptr[2] = 0x80000000;
    r.ptr[3] = 0x80000000;
    r.ptr[4] = 0x80000000;
    kmyCopyToFrameBuffer(offset, &r, sizeof(r));
    return sizeof(r);
}

void kmyGenerateRegionArray(KmyHandle *h)
{
    KmyPassInfo info[8];
    KmyRegion out[8];
    KmyTile tile;
    KmySub *s;
    KMDWORD total;
    KMDWORD dst;
    KMDWORD n;
    KMDWORD pos;
    KMDWORD tt;
    int i;
    s = &h->sub;
    total = h->w * h->h;
    for (i = 0; (KMDWORD)i < h->npass; i++) {
        KMDWORD *q;
        KmyPassInfo *u;
        KMDWORD flags;
        KMDWORD off;
        KMDWORD j;
        flags = s->pass[i].flags;
        if (0) {
            tile.x = tile.x;
        }
        q = (KMDWORD *)&info[i];
        u = &info[i];
        if (0.0f) {
            s++;
        }
        q = (KMDWORD *)&info[i];
        *q = flags & 0x7f000000;
        off = 0;
        for (j = 0; j < 5; j++) {
            KMDWORD k;
            q = (KMDWORD *)&u->list[j];
            k = (flags >> (4 * j)) & 3;
            ((KmyList *)q)->start = s->pass[i].start + off;
            ((KmyList *)q)->size = 4 * list_size[k];
            off += ((KmyList *)q)->size * total;
            if (k == 0) {
                ((KmyList *)q)->none = 0x80000000;
            } else {
                ((KmyList *)q)->none = 0;
            }
        }
    }
    dst = s->table;
    if (kmyDeviceFlags & 0x80) {
        dst += kmyWriteDummyRegion(s->table);
    }
    tile.w = h->w;
    tile.h = h->h;
    for (n = 0; n < total; n++) {
        int i;
        tile.index = n;
        tile.empty = 0;
        tile.last = 0;
        if (n == total - 1) {
            tile.last |= 1;
        }
        h->callback(&tile);
        pos = ((tile.y & 63) << 8) | ((tile.x & 63) << 2);
        {
            KMDWORD y = tile.y;
            y = tile.w * y;
            tt = y + tile.x;
        }
        for (i = 0; (KMDWORD)i < h->npass; i++) {
            KmyList *q;
            int j;
            q = (KmyList *)&info[i];
            out[i].ctrl = q->none | pos;
            for (j = 0; j < 5; j++) {
                KMDWORD none;
                q = &info[i].list[j];
                if (tile.empty != 1) {
                    none = q->none;
                } else {
                    none = 0x80000000;
                }
                out[i].ptr[j] = none | (q->start + tt * q->size);
            }
            if (h->sub.pass[i].flags & 0x40) {
                out[i].ptr[1] = out[i].ptr[3];
            }
            if (h->sub.pass[i].flags & 0x4000) {
                out[i].ptr[3] = out[i].ptr[1];
            }
            if (h->sub.pass[i].flags & 0x40000) {
                out[i].ptr[4] = out[i].ptr[2];
            }
            if (i > 0) {
                if (h->sub.pass[i].flags & 0x80) {
                    out[i].ptr[1] = out[i - 1].ptr[1];
                }
                if (h->sub.pass[i].flags & 0x8000) {
                    out[i].ptr[3] = out[i - 1].ptr[3];
                }
            }
        }
        if (tile.last & 1) {
            break;
        }
        kmyCopyToFrameBuffer(dst + n * h->npass * sizeof(KmyRegion), out, h->npass * sizeof(KmyRegion));
    }
    out[h->npass - 1].ctrl |= 0x80000000;
    kmyCopyToFrameBuffer(dst + tile.index * h->npass * sizeof(KmyRegion), out, h->npass * sizeof(KmyRegion));
}

int kmyCreateRegionArray(KmyHandle *h)
{
    KMDWORD sizes[8];
    KmyHandle *p;
    KmySub *s;
    KMDWORD area;
    KMDWORD bytes;
    KMDWORD sum;
    KMDWORD off;
    KMDWORD i;
    KMDWORD v;
    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    p = h;
    s = &p->sub;
    if (p->npass == 0 || p->npass > 8) {
        return 0xeeee;
    }
    sum = 0;
    area = p->w * p->h;
    bytes = area * p->npass * 24;
    i = 0;
    for (; i < p->npass; i++) {
        KMDWORD f = p->sub.pass[i].flags;
        f = list_size[f & 3] + list_size[(f >> 4) & 3] + list_size[(f >> 8) & 3] + list_size[(f >> 12) & 3] + list_size[(f >> 16) & 3];
        f *= area * 4;
        sizes[i] = f;
        sum += f;
    }
    if (bytes + sum > s->size) {
        return 0xeeee;
    }
    v = ((s->size - sum - bytes) >> 2) * 3;
    s->ol_base = (s->table - sum + 0xffffff00) & ~127;
    s->ol_limit = (s->base + v) & ~31;
    s->next_opb = s->ol_base;
    s->isp_limit = s->ol_limit - 256;
    p->regs->bg_tag = (p->regs->bg_tag & 0xff000000) | ((s->bg_base - s->isp_base) * 2);
    off = 0;
    for (i = 0; i < p->npass; i++) {
        s->pass[i].start = s->ol_base + off;
        off += sizes[i];
    }
    kmyGenerateRegionArray(h);
    return 0;
}
