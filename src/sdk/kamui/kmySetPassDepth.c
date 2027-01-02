/* Kamui2 kmySetPassDepth (0xba284): sets the pass size and depth, recomputes the pass buffer bounds,
   then copies four words of kmyDisplayExtension into the pass's regs. */
typedef struct {
    unsigned long base;
    unsigned long size;
    unsigned long isp_base;
    unsigned long table;
    unsigned long ol_base;
    unsigned long isp_limit;
    unsigned long ol_limit;
    unsigned long next_opb;
    unsigned long tile_clip;
    unsigned long bg_base;
} KmPassBuf;

typedef struct {
    unsigned long id;
    unsigned long write_ctrl;
    unsigned long bg_tag;
    unsigned long bg_depth;
    unsigned long write_stride;
    unsigned long clip_x;
    unsigned long clip_y;
} KmPassRegs;

typedef struct {
    unsigned long x0;
    unsigned long w;
    unsigned long h;
    unsigned long npass;
    unsigned long index;
    unsigned long callback;
    KmPassBuf buf;
    unsigned long x40;
    char pad44[0x88 - 0x44];
    KmPassRegs *regs;
} KmPass;

typedef struct {
    unsigned long mode, format, set, clip_x, clip_y, burst, read_size, write_stride, read_ctrl, write_ctrl;
    char pad28[0x1d8 - 0x28];
    unsigned long device_flags;
} KmDev;

typedef struct {
    unsigned long size;
    unsigned long used;
} KmPool;

extern volatile KmDev kmyDisplayExtension;
extern volatile KmPool kmyTAExtension;

int kmyiCheckNativeHandle(KmPass *p);

int kmySetPassDepth(KmPass *p, unsigned long w, unsigned long h, unsigned long n)
{
    KmPass *q;
    KmPassBuf *b;
    KmPassRegs *r;
    volatile KmPool *pool;

    if (kmyiCheckNativeHandle(p) == 0) {
        return 0xeeee;
    }
    pool = &kmyTAExtension;
    q = p;
    b = &q->buf;
    r = q->regs;
    q->npass = n;
    q->w = w;
    q->h = h;
    q->buf.tile_clip = ((h - 1) << 16) | (w - 1);
    b->isp_base = b->base;
    b->table = b->base + b->size - q->w * q->h * q->npass * 24;
    if (kmyDisplayExtension.device_flags & 0x80) {
        b->table -= 24;
    }
    b->bg_base = b->table - 256;
    r->clip_x = kmyDisplayExtension.clip_x;
    r->clip_y = kmyDisplayExtension.clip_y;
    r->write_stride = kmyDisplayExtension.write_stride;
    r->write_ctrl = kmyDisplayExtension.write_ctrl;
    return 0;
}
