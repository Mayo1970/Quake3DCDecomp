/* Shinobi pdMouse 2.02: mouse state per controller port, over the pdPnt pointer calls. */
typedef unsigned char Uint8;
typedef short Sint16;
typedef long Sint32;
typedef unsigned long Uint32;

#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define BUTTONS 0x3000e

typedef struct {
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} Btn;

typedef struct {
    Uint8 id;
    Uint8 on;
    Uint8 connect;
} Stat;

typedef struct {
    Uint8 kind;
    Sint16 axis[8];
} Raw;

typedef struct {
    Uint8 kind;
    Sint16 axis[8];
} Mouse;

void fn_8c127124(void);
void fn_8c1271aa(void);
Btn *fn_8c127230(Uint32 port, Sint32 kind);
Raw *fn_8c1272a0(Uint32 port, Sint32 kind);
Stat *fn_8c1272d4(Uint32 port, Sint32 kind);
void fn_8c127304(void (*func)(void), Sint32 no);
void fn_8c127410(void);

#ifdef INTRO
#define BUILD "Sep 26 2000 21:51:17"
#else
#define BUILD "Sep 29 2000 10:25:33"
#endif
const char g_8c14e394[] = "\npdMouse Ver 2.02 Build:" BUILD "\n";
static const Uint8 ports[4] = {0, 6, 12, 18};
static const Uint8 slot[24] = {0, 255, 255, 255, 255, 255, 1, 255, 255, 255, 255, 255,
                               2, 255, 255, 255, 255, 255, 3, 255, 255, 255, 255, 255};
Mouse g_8c53025c[4];
Sint32 g_8c5302a4;

static void mouse_server(void);

void fn_8c11e0e8(void)
{
    Sint32 mask = get_imask();

    set_imask(15);
    g_8c5302a4 = 0;
    fn_8c127124();
    fn_8c127304(mouse_server, 0);
    set_imask(mask);
}

void fn_8c11e12c(void)
{
    Sint32 mask = get_imask();

    set_imask(15);
    fn_8c1271aa();
    set_imask(mask);
}

Btn *fn_8c11e164(Uint32 port)
{
    Btn *p = fn_8c127230(port, 0);

    if (g_8c5302a4 == 0) {
        p->on &= BUTTONS;
        p->off |= ~BUTTONS;
        p->press &= BUTTONS;
        p->release &= BUTTONS;
    }
    return p;
}

Mouse *fn_8c11e198(Uint32 port)
{
    return &g_8c53025c[slot[port]];
}

Stat *fn_8c11e1ae(Uint32 port)
{
    Stat *p = fn_8c1272d4(port, 0);

    p->on &= BUTTONS;
    p->connect &= 7;
    return p;
}

void fn_8c11e1cc(Sint32 on)
{
    g_8c5302a4 = on;
}

void fn_8c11e1d2(void)
{
    fn_8c127410();
}

static void mouse_server(void)
{
    Sint32 i;
    Mouse *m = g_8c53025c;
    Stat *st;
    Raw *raw;

    for (i = 0; i < 4; i++, m++) {
        st = fn_8c1272d4(ports[i], 0);
        if (st->connect > 0) {
            raw = fn_8c1272a0(ports[i], 0);
            m->kind = raw->kind;
            m->axis[0] = raw->axis[0] - 0x200;
            m->axis[1] = raw->axis[1] - 0x200;
            m->axis[2] = raw->axis[2] - 0x200;
            if (g_8c5302a4) {
                m->axis[3] = raw->axis[3] - 0x200;
                m->axis[4] = raw->axis[4] - 0x200;
                m->axis[5] = raw->axis[5] - 0x200;
                m->axis[6] = raw->axis[6] - 0x200;
                m->axis[7] = raw->axis[7] - 0x200;
            } else {
                m->axis[3] = 0;
                m->axis[4] = 0;
                m->axis[5] = 0;
                m->axis[6] = 0;
                m->axis[7] = 0;
            }
        } else {
            m->kind = 0;
            m->axis[0] = 0;
            m->axis[1] = 0;
            m->axis[2] = 0;
            m->axis[3] = 0;
            m->axis[4] = 0;
            m->axis[5] = 0;
            m->axis[6] = 0;
            m->axis[7] = 0;
        }
    }
}
