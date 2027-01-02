/* Kamui2 (INTRO.BIN 0x3030): the status of the render with this ID. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD used;
    KMDWORD id;
    KMDWORD pad8[3];
    KMDWORD state;
    KMDWORD pad24[134];
} KmQue;

/* The slots after the 48 bytes of counters of the game's kmiFlowCTRLExtension; invented name. */
extern KmQue kmy_render_queue[8];

int kmGetRenderStatus(KMDWORD id)
{
    KMDWORD i;
    KmQue *p;

    p = kmy_render_queue;
    for (i = 0; i < 8; p++, i++) {
        if (p->used && p->id == id) {
            switch (p->state) {
            case 2:
            case 3:
                return 0x100;
            case 4:
                return 0x101;
            case 5:
                return 102;
            case 6:
                return 103;
            case 7:
                return 104;
            }
            break;
        }
    }
    return 105;
}
