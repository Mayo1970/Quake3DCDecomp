/* Kamui2 kmStartVertexStrip (INTRO.BIN 0xd7b4): writes the prepared global parameter to the current list through the
   store queues. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD list;
    KMDWORD size;
} KmListState;

typedef struct {
    KMDWORD **top;
    KMDWORD *global;
    KmListState *state;
} KmVertexBuffer;

void _builtin_prefetch(void *p);
void kmyMemCopy(void *dst, void *src, int n);

int kmStartVertexStrip(KmVertexBuffer *vb)
{
    KMDWORD *sq;
    KMDWORD size;
    KMDWORD list;

    list = vb->state->list;
    sq = (KMDWORD *)(((KMDWORD)vb->top[list] & 0x3ffffff) | 0xe0000000);
    *(KMDWORD *)0xff000038 = *(KMDWORD *)0xff00003c = (KMDWORD)vb->top[list] >> 24;
    size = vb->state->size;
    kmyMemCopy(sq, vb->global, size);
    _builtin_prefetch(sq);
    if (size == 64) {
        sq += 8;
        _builtin_prefetch(sq);
    }
    vb->top[list] += size / 4;
    return 0;
}
