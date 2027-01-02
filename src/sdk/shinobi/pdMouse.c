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

void pdPntInit(void);
void pdPntExit(void);
Btn *pdPntGetButton(Uint32 port, Sint32 kind);
Raw *pdPntGetAxis(Uint32 port, Sint32 kind);
Stat *pdPntGetInfo(Uint32 port, Sint32 kind);
void pdPntEntryIntFunc(void (*func)(void), Sint32 no);
void pdPntExecServer(void);

#ifdef INTRO
#define BUILD "Sep 26 2000 21:51:17"
#else
#define BUILD "Sep 29 2000 10:25:33"
#endif
const char pdMouseVersion[] = "\npdMouse Ver 2.02 Build:" BUILD "\n";
static const Uint8 ports[4] = {0, 6, 12, 18};
static const Uint8 slot[24] = {0, 255, 255, 255, 255, 255, 1, 255, 255, 255, 255, 255,
                               2, 255, 255, 255, 255, 255, 3, 255, 255, 255, 255, 255};
Mouse pdMouseState[4];
Sint32 pdMouseExtendedOn;

static void mouse_server(void);

void pdMouseInit(void)
{
    Sint32 mask = get_imask();

    set_imask(15);
    pdMouseExtendedOn = 0;
    pdPntInit();
    pdPntEntryIntFunc(mouse_server, 0);
    set_imask(mask);
}

void pdMouseExit(void)
{
    Sint32 mask = get_imask();

    set_imask(15);
    pdPntExit();
    set_imask(mask);
}

Btn *pdMouseGetButton(Uint32 port)
{
    Btn *p = pdPntGetButton(port, 0);

    if (pdMouseExtendedOn == 0) {
        p->on &= BUTTONS;
        p->off |= ~BUTTONS;
        p->press &= BUTTONS;
        p->release &= BUTTONS;
    }
    return p;
}

Mouse *pdMouseGetAxis(Uint32 port)
{
    return &pdMouseState[slot[port]];
}

Stat *pdMouseGetInfo(Uint32 port)
{
    Stat *p = pdPntGetInfo(port, 0);

    p->on &= BUTTONS;
    p->connect &= 7;
    return p;
}

void pdMouseEnableAllCaps(Sint32 on)
{
    pdMouseExtendedOn = on;
}

void pdMouseExecServer(void)
{
    pdPntExecServer();
}

static void mouse_server(void)
{
    Sint32 i;
    Mouse *m = pdMouseState;
    Stat *st;
    Raw *raw;

    for (i = 0; i < 4; i++, m++) {
        st = pdPntGetInfo(ports[i], 0);
        if (st->connect > 0) {
            raw = pdPntGetAxis(ports[i], 0);
            m->kind = raw->kind;
            m->axis[0] = raw->axis[0] - 0x200;
            m->axis[1] = raw->axis[1] - 0x200;
            m->axis[2] = raw->axis[2] - 0x200;
            if (pdMouseExtendedOn) {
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
