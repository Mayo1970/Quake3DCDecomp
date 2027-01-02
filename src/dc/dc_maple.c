/* Maple input: pad, mouse and keyboard to Quake key and joystick events. */
#define NULL ((void *)0)
#define PAD_ABXY_START 0x60e

typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;

typedef struct {
    Uint32 function;
    Uint8 fd[3][4];
    Uint8 is_root;
    Uint8 area_code;
    Uint8 connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} KDS_DEVICEINFO;

typedef struct {
    Uint32 id;
    Uint32 support;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
    Uint16 r, l;
    Sint16 x1, y1, x2, y2;
    char *name;
    void *extend;
    Uint32 old;
    KDS_DEVICEINFO *info;
} PDS_PERIPHERAL;

typedef struct {
    Uint8 ctrl;
    Uint8 led;
    Uint8 key[6];
    void *info;
} PDS_KEYBOARD;

typedef struct {
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} mouseBtn_t;

typedef struct {
    Uint8 kind;
    Sint16 x, y, z;
    Sint16 axis[5];
} mouse_t;

typedef struct {
    Uint32 mask;
    int key;
} keyMap_t;

typedef struct {
    int keys[4];
} keySet_t;

typedef struct {
    int buttons;
    int axis[4];
    keySet_t keys;
    int pad[4];
} portState_t;

void Com_Error(int code, const char *fmt, ...);
void CL_KeyEvent(int controller, int key, int down);
void CL_JoystickEvent(int controller, int dx, int dy);
const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port);
const PDS_KEYBOARD *pdKbdGetData(Uint32 port);
void pdKbdInit(void);
void pdMouseInit(void);
mouseBtn_t *pdMouseGetButton(Uint32 port);
mouse_t *pdMouseGetAxis(Uint32 port);
char *strstr(const char *s, const char *find);

Uint32 maplePorts[4] = { 0, 6, 12, 18 };
keyMap_t padKeyMap[16] = {
    { 0x10, 0xb7 }, { 0x20, 0xb8 }, { 0x40, 0xb9 }, { 0x80, 0xba },
    { 0x1000, 0xbb }, { 0x2000, 0xbc }, { 0x4000, 0xbd }, { 0x8000, 0xbe },
    { 0x4, 0xbf }, { 0x2, 0xc0 }, { 0x1, 0xc1 }, { 0x800, 0xc2 },
    { 0x400, 0xc3 }, { 0x200, 0xc4 }, { 0x100, 0xc5 }, { 0x8, 0xcc },
};
keyMap_t mouseKeyMap[3] = { { 4, 0xcd }, { 8, 0xce }, { 2, 0xcf } };
keyMap_t kbdModifierMap[5] = { { 0x22, 0x68 }, { 0x11, 0x66 }, { 0x44, 0x67 }, { 8, 0x69 }, { 0x80, 0x6a } };
int kbdKeyMap[107] = {
    0, 0, 0, 0, 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l',
    'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', '1', '2',
    '3', '4', '5', '6', '7', '8', '9', '0', 13, 27, 127, 9, ' ', '-', '=', '[',
    ']', '\\', 0, ';', '\'', '`', ',', '.', '/', 0x80, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a,
    0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0x91, 0x90, 0x82, 0x8a, 0x8e, 0x8d, 0x8b, 0x8f, 0x8c, 0x86,
    0x85, 0x84, 0x83, 0xb4, 0xb1, 0xb5, 0xb2, 0xb3, 0xae, 0xab, 0xac, 0xad, 0xa8, 0xa9, 0xaa, 0xa5,
    0xa6, 0xa7, 0xaf, 0xb0, 0, 0x94, 0x88, 0x87, 0x89, 0x92, 0x93,
};

portState_t portStates[4];

void DC_PadEvents(int port, const PDS_PERIPHERAL *p)
{
    int *st;
    Uint32 i;
    int key;
    int v;

    st = &portStates[port].buttons;
    if (p->on == PAD_ABXY_START && (~st[0] & p->on)) {
        st[0] = p->on;
        Com_Error(6, NULL);
    }
    for (i = 0; i < 16; i++) {
        if (p->press & padKeyMap[i].mask) {
            CL_KeyEvent(port, padKeyMap[i].key, 255);
        } else if (p->release & padKeyMap[i].mask) {
            key = padKeyMap[i].key;
            CL_KeyEvent(port, key, 0);
        }
    }

    key = p->x1;
    if (key < 0) {
        CL_KeyEvent(port, 202, -key);
        key = 202;
    } else if (key > 0) {
        CL_KeyEvent(port, 203, key);
        key = 203;
    } else {
        key = 0;
    }
    if (st[1] && st[1] != key) {
        CL_KeyEvent(port, st[1], 0);
    }
    st[1] = key;

    key = p->y1;
    if (key < 0) {
        CL_KeyEvent(port, 200, -key);
        key = 200;
    } else if (key > 0) {
        CL_KeyEvent(port, 201, key);
        key = 201;
    } else {
        key = 0;
    }
    if (st[2] && st[2] != key) {
        CL_KeyEvent(port, st[2], 0);
    }
    st[2] = key;

    v = p->l;
    if (v > 0) {
        CL_KeyEvent(port, 198, v);
        key = 198;
    } else {
        key = 0;
    }
    /* This write never runs, and that the original had it is inferred. It makes the
       compiler rank the button loop's mask pointer before its key pointer. */
    if (0) {
        key = 0;
    }
    if (st[3] && st[3] != key) {
        CL_KeyEvent(port, 198, 0);
    }
    st[3] = key;

    v = p->r;
    if (v > 0) {
        CL_KeyEvent(port, 199, v);
        key = 199;
    } else {
        key = 0;
    }
    if (st[4] && st[4] != key) {
        CL_KeyEvent(port, 199, 0);
    }
    st[4] = key;

    CL_JoystickEvent(port, p->x2, p->y2);
    st[0] = p->on;
}

void DC_KeyboardEvents(int port, Uint32 pa)
{
    const PDS_KEYBOARD *kb;
    int *st;
    int keys[16];
    int *out;
    int *sp;
    int key;
    int i;
    int j;

    kb = pdKbdGetData(pa);
    st = portStates[port].keys.keys;
    out = keys;
    for (i = 0; i < 4; i++) {
        if (!kb->key[i]) {
            break;
        }
        *out++ = kb->key[i];
    }
    for (i = 0; (Uint32)i < sizeof(kbdModifierMap) / sizeof(kbdModifierMap[0]); i++) {
        if (kb->ctrl & kbdModifierMap[i].mask) {
            *out++ = kbdModifierMap[i].key;
        }
    }
    *out = 0;
    keys[4] = 0;

    sp = st;
    for (;;) {
        key = *sp++;
        if (!key) {
            break;
        }
        for (j = 0; ; j++) {
            if (!keys[j]) {
                CL_KeyEvent(port, kbdKeyMap[key], 0);
                break;
            }
            if (key == keys[j]) {
                break;
            }
        }
    }
    sp = keys;
    for (;;) {
        key = *sp++;
        if (!key) {
            break;
        }
        for (j = 0; ; j++) {
            if (!st[j]) {
                key = kbdKeyMap[key];
                CL_KeyEvent(port, key, 255);
                break;
            }
            if (key == st[j]) {
                break;
            }
        }
    }
    st[0] = keys[0];
    st[1] = keys[1];
    st[2] = keys[2];
    st[3] = keys[3];
}

void DC_MouseEvents(int port, Uint32 pa)
{
    int *st;
    mouseBtn_t *btn;
    mouse_t *m;
    Uint32 i;
    int wheel;

    st = &portStates[port].buttons;
    btn = pdMouseGetButton(pa);
    for (i = 0; i < 3; i++) {
        if (btn->press & mouseKeyMap[i].mask) {
            CL_KeyEvent(port, mouseKeyMap[i].key, 255);
        } else if (btn->release & mouseKeyMap[i].mask) {
            CL_KeyEvent(port, mouseKeyMap[i].key, 0);
        }
    }
    m = pdMouseGetAxis(pa);
    wheel = m->z;
    CL_JoystickEvent(port, m->x, m->y);
    if (wheel < 0 && !st[0]) {
        CL_KeyEvent(port, 212, 255);
        st[0] = 212;
    } else if (wheel >= 0 && st[0]) {
        CL_KeyEvent(port, 212, 0);
        st[0] = 0;
    }
    if (wheel > 0 && !st[1]) {
        CL_KeyEvent(port, 213, 255);
        st[1] = 213;
    } else if (wheel <= 0 && st[1]) {
        CL_KeyEvent(port, 213, 0);
        st[1] = 0;
    }
}

void DC_PollPeripherals(void)
{
    const PDS_PERIPHERAL *p;
    Uint32 pa;
    int port;

    for (port = 0; port < 4; port++) {
        pa = maplePorts[port];
        p = pdGetPeripheral(pa);
        if (p->info->function & 1) {
            DC_PadEvents(port, p);
        } else if (p->info->function & 0x200) {
            DC_MouseEvents(port, pa);
        } else if (p->info->function & 0x40) {
            DC_KeyboardEvents(port, pa);
        }
    }
}

int DC_GetDeviceType(int port)
{
    const PDS_PERIPHERAL *p;
    Uint32 func;

    p = pdGetPeripheral(maplePorts[port]);
    func = p->info->function;
    if (func & 1) {
        if (strstr(p->info->product_name, "PantherDC")) {
            return 4;
        }
        return 1;
    }
    if (func & 0x200) {
        return 3;
    } else if (func & 0x40) {
        return 2;
    }
    return 0;
}

void DC_InitInput(void)
{
    pdKbdInit();
    pdMouseInit();
}
