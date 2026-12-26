/* DC VMU menus: the VMU check screen, the port select menu and the save/settings slot menu. */
#define NULL ((void *)0)

typedef struct {
    char pad[28];
    float value;
    int integer;
} cvar_t;

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int height;
    int unknown20[3];
    char *text;
    int unknown36;
    int lines;
    int unknown44[4];
} helpbox_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(int local, int key);
    int unknown24;
    int cursor;
    int timer;
    int unknown36;
    int depth;
} menu_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int unknown0;
} font_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    int id;
    int formatted;
    int unknown8;
    int error;
    int done;
    int total;
    int busy;
    char pad28[36];
    unsigned short freeBlocks;
    char pad66[18];
} vmuInfo_t;

typedef struct {
    char info[16];
    char scores[256];
    char awards[64];
    int cheats;
} vmuSave_t;

typedef struct {
    char name[16];
    char binds[2048];
} vmuConfig_t;

typedef struct {
    int magic;
    int checksum;
    vmuSave_t saves[5];
    vmuConfig_t configs[4];
} vmuData_t;

extern clientStatic_t g_8c232be0;
extern vmuData_t *g_8c2e2504;
extern vmuInfo_t *g_8c2e2508;
extern int g_8c2e250c;
extern cvar_t *g_8c2d468c;
extern cvar_t *s_volume;
extern cvar_t *s_musicVolume;
extern cvar_t *s_stereo;
extern int g_8c525a9c;
extern int g_8c525aa0;
extern int g_8c525b04;
extern int g_8c525b08;
extern int g_8c525b24;
extern int g_8c525b28;
extern int g_8c525b34;
extern int g_8c525b3c;
extern int g_8c525c28[4];
extern int g_8c525c38;
extern int g_8c525c3c;
extern int g_8c525c40;
extern int g_8c525c48;
extern int g_8c525c74;
extern int g_8c525c78;
extern font_t g_8c10d0f0;
extern font_t g_8c10d280;
extern font_t g_8c10d3c0;
extern font_t g_8c10d550;
extern font_t g_8c10d578;

char *va(char *format, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
int sprintf(char *s, const char *format, ...);
void *memset(void *d, int c, unsigned long n);
unsigned long strlen(const char *s);
int atoi(const char *s);
double sin(double x);
int Q_strncmp(const char *s1, const char *s2, int n);
int Info_Validate(const char *s);
char *Cvar_VariableString(const char *name);
int Cvar_VariableIntegerValue(const char *name);
void Cvar_VariableStringBuffer(const char *name, char *buf, int size);
void Cvar_Set(const char *name, const char *value);
void Cvar_SetValue(const char *name, float value);
char *fn_8c06bdd4(const char *in, int size, char *out);
char *fn_8c0752d0(int player, char *out);
int Key_GetBinding(int player, int key);
void Key_SetBinding(int player, int key, int bind);
int fn_8c04c2d0(int player, int key);
void fn_8c054018(float volume, float music, int stereo);
int fn_8c053482(int port);
int fn_8c0532e0(void);
int fn_8c0534f0(int port);
int fn_8c053538(int port);
void fn_8c0536b8(void);
void fn_8c0537cc(void);
int fn_8c09e974(int skill);
void fn_8c09e6f2(void);
void fn_8c0a8732(int mode, void (*func)(void), int arg);
void fn_8c0ae612(int sfx);
void fn_8c0ae69c(int a, int b);
void fn_8c0ae7a0(menu_t *m, int a);
void fn_8c0ae940(shaderinfo_t *shaders);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
void fn_8c0af296(int x, int y, int w, int h, int color, int shader);
void fn_8c0af2bc(int x, int y, int w, int h, int color, int shader);
void fn_8c0af4e6(int x, int y, int w, int h, int color);
int fn_8c0aed34(int color1, int color2, float frac);
void fn_8c0ada14(helpbox_t *box);
void fn_8c0adac8(helpbox_t *box);
void fn_8c0adee0(char *title);
void fn_8c0ae408(int a, int b, int c, int d, int e, int f, char *text);
void fn_8c0b65a4(void);
void fn_8c0b46b4(char *text, int a, int b, int c, void (*func)(int result));

static void Vmu_CheckDraw(void);
static int Vmu_CheckKey(int local, int key);
static void Vmu_SlotDraw(void);
static int Vmu_SlotKey(int local, int key);
static void Vmu_PortFrame(void);
static void Vmu_PortDraw(void);
static int Vmu_PortKey(int local, int key);

int g_8c51ecd4;
static int vmuMode;
static int vmuPlayer;
static int vmuId;
static int vmuSlot;
static int vmuStatus;
static int vmuTime;
static int vmuConfirmId;
static int vmuCount;

static shaderinfo_t vmuCheckShaders[] = {
    { &g_8c525b34, "ui/vmu/vmu01" },
    { &g_8c525b3c, "ui/vmu/vmu03" },
    { &g_8c525a9c, "ui/startup" },
    { NULL, NULL }
};

static shaderinfo_t vmuShaders[] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525c28[0], "ui/vmu/porta" },
    { &g_8c525c28[1], "ui/vmu/portb" },
    { &g_8c525c28[2], "ui/vmu/portc" },
    { &g_8c525c28[3], "ui/vmu/portd" },
    { &g_8c525b34, "ui/vmu/vmu01" },
    { &g_8c525b3c, "ui/vmu/vmu03" },
    { &g_8c525c38, "ui/button_a" },
    { &g_8c525c3c, "ui/button_b" },
    { &g_8c525c40, "ui/button_x" },
    { &g_8c525c48, "ui/button_y2" },
    { NULL, NULL }
};

static helpbox_t vmuHelp = { 102, 100, 0, 415, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };

static menu_t vmuCheckMenu = { 0, 0, NULL, NULL, Vmu_CheckDraw, Vmu_CheckKey, 0, 0, 0, 0, 0 };
static menu_t vmuSlotMenu = { 0, 0, NULL, NULL, Vmu_SlotDraw, Vmu_SlotKey, 0, 0, 0, 0, 0 };
static menu_t vmuPortMenu = { 0, 0, NULL, Vmu_PortFrame, Vmu_PortDraw, Vmu_PortKey, 0, 0, 0, 0, 0 };

static void Vmu_CheckDone(void)
{
    fn_8c0ae69c(1, -1);
    fn_8c0537cc();
}

static void Vmu_CheckTimeout(void)
{
    if (vmuCheckMenu.timer && g_8c232be0.realtime - vmuCheckMenu.timer > 4000) {
        fn_8c0a8732(1, Vmu_CheckDone, 0);
        fn_8c0ae612(g_8c525c78);
        vmuCheckMenu.timer = 0;
    }
}

static void Vmu_CheckDraw(void)
{
    int state;
    int count;
    int i;
    int freeBlocks;
    int found;
    int color;
    int shader;
    vmuInfo_t *info;

    state = -1;
    if (vmuCheckMenu.timer) {
        count = 33 - (g_8c232be0.realtime - vmuCheckMenu.timer) / 1000;
    } else {
        count = 0;
    }
    if (count < 0) {
        count = 0;
        Vmu_CheckTimeout();
    }
    if (count <= 30) {
        found = 0;
        freeBlocks = 0;
        info = g_8c2e2508;
        for (i = 0; i < 8; i++, info++) {
            if (!fn_8c053482(i)) {
                found = 1;
                freeBlocks = info->freeBlocks;
                break;
            } else if (info->id && info->formatted && info->freeBlocks >= g_8c2e250c / 512) {
                freeBlocks = info->freeBlocks;
                break;
            }
        }
        if (freeBlocks || found) {
            if (count > 3) {
                vmuCheckMenu.timer = g_8c232be0.realtime - 30000;
                if (!vmuCheckMenu.timer) {
                    vmuCheckMenu.timer = 1;
                }
                vmuCount = count;
            }
            state = 1;
        } else {
            state = 0;
        }
        if (count != vmuCount) {
            fn_8c0ae612(g_8c525c74);
            vmuCount = count;
        }
    }

    fn_8c0af296(0, 0, 640, 480, -1, g_8c525a9c);
    if (state < 0) {
        shader = g_8c525b34;
        color = 0xffffffa0;
    } else if (state == 0) {
        shader = g_8c525b3c;
        color = 0xffffff60;
    } else {
        shader = g_8c525b3c;
        color = 0xffffffa0;
    }
    fn_8c0af296(220, 128, 201, 225, color, shader);
    fn_8c0aef24(320, 55, &g_8c10d578, 0xc05900ff, 8, "VMU");
    fn_8c0aef24(320, 55, &g_8c10d550, 255, 8, "VMU");

    if (state < 0) {
        fn_8c0aef24(320, 220, &g_8c10d3c0, 0xa0a0a0ff, 9, "LOOKING FOR VMU...");
    } else if (state == 0) {
        fn_8c0aef24(320, 140, &g_8c10d3c0, 0xa0a0a0ff, 9, "THERE IS NO VMU CONNECTED");
        fn_8c0aef24(320, 175, &g_8c10d3c0, 0xa0a0a0ff, 9, va("WITH AT LEAST %d FREE BLOCKS.", g_8c2e250c / 512));
        fn_8c0aef24(320, 225, &g_8c10d3c0, 0xa0a0a0ff, 9, va("%d FREE BLOCKS ARE REQUIRED", g_8c2e250c / 512));
        fn_8c0aef24(320, 260, &g_8c10d3c0, 0xa0a0a0ff, 9, "FOR SAVING.");
    } else {
        fn_8c0aef24(320, 160, &g_8c10d3c0, 0xa0a0a0ff, 9, "VMU FOUND.");
        if (!found) {
            fn_8c0aef24(320, 225, &g_8c10d3c0, 0xa0a0a0ff, 9, va("%d FREE BLOCKS REQUIRED.", g_8c2e250c / 512));
        } else {
            fn_8c0aef24(320, 225, &g_8c10d3c0, 0xa0a0a0ff, 9, "GAME FILE FOUND.");
        }
        fn_8c0aef24(320, 260, &g_8c10d3c0, 0xa0a0a0ff, 9, va("%d FREE BLOCKS AVAILABLE.", freeBlocks));
    }

    if (count <= 30) {
        if (count > 0) {
            fn_8c0aef24(320, 330, &g_8c10d280, 0xa0a0a0ff, 9, va("%d", count));
        }
        fn_8c0aef24(320, 420, &g_8c10d3c0, 0xff7700ff, 25, "PRESS ANY KEY");
    }
}

static int Vmu_CheckKey(int local, int key)
{
    (void)local;
    if (key) {
        Vmu_CheckTimeout();
    }
    return 0;
}

static void Vmu_Save(void)
{
    char buf[64];
    char *p;
    vmuSave_t *save;
    int i;
    int bind;
    int skill;
    int tier;
    int sum;
    char *q;

    if (vmuMode & 1) {
        p = (char *)&g_8c2e2504->configs[vmuSlot];
        memset(p, 0, sizeof(vmuConfig_t));
        fn_8c06bdd4(Cvar_VariableString(va("name%d", vmuPlayer)), 11, p);
        q = p + 16;
        p = fn_8c0752d0(vmuPlayer, q);
        for (i = 0; i < 256; i++) {
            bind = Key_GetBinding(vmuPlayer, i);
            if (!bind) {
                continue;
            }
            p += sprintf(p, "k%d", i) + 1;
            p += sprintf(p, "%d", bind) + 1;
        }
        *p++ = -1;
        *p++ = -1;
        *p = 0;
    } else {
        save = &g_8c2e2504->saves[vmuSlot];
        memset(save, 0, sizeof(vmuSave_t));
        skill = Cvar_VariableIntegerValue("g_spskill");
        tier = fn_8c09e974(skill);
        Com_sprintf(save->info, 16, "skill %d tier %d", skill, tier);
        sprintf(buf, "g_spscores%d", skill);
        Cvar_VariableStringBuffer(buf, save->scores, 256);
        Cvar_VariableStringBuffer("g_spawards", save->awards, 64);
        save->cheats = g_8c2d468c->integer;
    }
    vmuStatus = 2;
    sum = fn_8c0532e0();
    if (sum != g_8c2e2504->checksum) {
        fn_8c053538(g_8c51ecd4);
        vmuTime = 0;
    } else {
        vmuTime = g_8c232be0.realtime + 1500;
    }
}

static void Vmu_Load(void)
{
    char *p;
    char *end;
    char *name;
    char *value;
    int len;
    vmuConfig_t *cfg;
    int i;
    int key;
    int bind;
    vmuSave_t *save;
    int skill;

    if (vmuMode & 1) {
        cfg = &g_8c2e2504->configs[vmuSlot];
        p = cfg->binds;
        end = p + 2048;
        while (p < end) {
            name = p;
            p += strlen(name) + 1;
            if (!name[0] || ((unsigned char)name[0] == 255 && (unsigned char)name[1] == 255 && !name[2])) {
                break;
            }
            value = p;
            p += strlen(p) + 1;
            len = strlen(name);
            if (len > 1) {
                if (name[len - 1] == '0') {
                    name[len - 1] = '0' + vmuPlayer;
                }
            }
            Cvar_Set(name, value);
        }
        for (i = 0; i < 256; i++) {
            Key_SetBinding(vmuPlayer, i, 0);
        }
        while (p < end) {
            name = p;
            p += strlen(name) + 1;
            if (!name[0] || ((unsigned char)name[0] == 255 && (unsigned char)name[1] == 255 && !name[2])) {
                break;
            }
            value = p;
            p += strlen(p) + 1;
            if (*name != 'k') {
                break;
            }
            key = atoi(name + 1);
            if (key < 0 || key >= 256) {
                break;
            }
            bind = atoi(value);
            if (bind < 0 || bind >= 34) {
                break;
            }
            Key_SetBinding(vmuPlayer, key, bind);
        }
        fn_8c054018(s_volume->value, s_musicVolume->value, s_stereo->integer);
    } else {
        save = &g_8c2e2504->saves[vmuSlot];
        if (!Q_strncmp(save->info, "skill ", 6)) {
            skill = save->info[6] - '0';
            if (!(skill < 1 || skill > 5) && Info_Validate(save->scores) && Info_Validate(save->awards)) {
                Cvar_SetValue("g_spskill", skill);
                Cvar_Set(va("g_spscores%d", skill), save->scores);
                Cvar_Set("g_spawards", save->awards);
                Cvar_SetValue("cl_cheats", save->cheats);
            }
        }
    }
    vmuStatus = 1;
    vmuTime = g_8c232be0.realtime + 1500;
}

static void Vmu_Confirm(int result)
{
    if (result == 101 && vmuConfirmId == vmuId) {
        Vmu_Save();
    }
}

static void Vmu_DrawSlots(void)
{
    vmuInfo_t *info;
    int valid;
    char *line1;
    char *line2;
    int hasData;
    int shader;
    unsigned int color;
    unsigned int iconColor;
    unsigned int textColor;
    char *line;
    int tint;
    float frac;
    char *name;
    int i;
    int y;

    info = &g_8c2e2508[g_8c51ecd4];
    if (!info->id) {
        shader = g_8c525b34;
        color = -1;
        iconColor = 0x80808080;
        line1 = "PLEASE INSERT VMU";
        line2 = "LOOKING FOR VMU";
        vmuStatus = 0;
        vmuTime = 0;
    } else if (!info->formatted) {
        shader = g_8c525b3c;
        color = -1;
        iconColor = 0xff7700ff;
        line1 = "VMU NOT FORMATTED";
        line2 = "PLEASE FORMAT VMU";
        vmuStatus = 0;
        vmuTime = 0;
    } else if (info->error) {
        shader = g_8c525b3c;
        color = 0xff6060ff;
        iconColor = 0xff7700ff;
        if (info->error == -252) {
            line1 = "VMU FULL";
            line2 = va("%d BLOCKS NEEDED", g_8c2e250c / 512);
        } else {
            line1 = "VMU ERROR";
            line2 = "PLEASE RE-INSERT";
        }
        vmuStatus = 0;
        vmuTime = 0;
    } else if (info->busy) {
        shader = g_8c525b3c;
        color = 0xffffff40;
        iconColor = 0xff770080;
        line1 = "VMU BUSY";
        line2 = "DO NOT REMOVE!";
        if (vmuStatus) {
            vmuTime = g_8c232be0.realtime + 1500;
        }
    } else {
        shader = g_8c525b3c;
        color = -1;
        iconColor = 0xff7700ff;
        line1 = NULL;
        line2 = NULL;
    }

    if (!line1 && vmuId != info->id) {
        vmuId = info->id;
        fn_8c0534f0(g_8c51ecd4);
        vmuSlot = 0;
    }
    valid = !line1 && g_8c2e2504->magic == 0x226842e3;

    fn_8c0af296(90, 177, 112, 125, color, shader);
    fn_8c0af296(114, 207, 64, 64, iconColor, g_8c525c28[g_8c51ecd4 / 2]);

    if (info->busy) {
        if (info->total > 0) {
            frac = (float)info->done / info->total;
        } else {
            frac = 1;
        }
        fn_8c0af296(110, 306, 82, 8, 0xa0a0a0ff, g_8c525aa0);
        fn_8c0af296(111, 307, 80, 6, 0x262626ff, g_8c525aa0);
        fn_8c0af296(111, 307, frac * 80, 6, 0x0070d8ff, g_8c525aa0);
    }

    hasData = 0;
    for (i = 0, y = 170; i < 5; i++, y += 30) {
        fn_8c0af4e6(230, y - 6, 305, 24, 0x0070d8ff);
        if (valid) {
            if (vmuMode & 1) {
                name = g_8c2e2504->configs[i].name;
            } else {
                name = g_8c2e2504->saves[i].info;
            }
            if (i == vmuSlot) {
                fn_8c0af296(230, y - 6, 305, 24, 0x0070d8ff, g_8c525aa0);
                textColor = 255;
                if (*name) {
                    hasData = 1;
                }
            } else {
                textColor = 0x0070d8ff;
            }
            if (!*name) {
                name = "EMPTY";
            }
            fn_8c0aef24(235, y, &g_8c10d0f0, textColor, 2, name);
        }
    }

    if (line1 != NULL) {
        if (g_8c232be0.realtime & 512) {
            line = line1;
        } else {
            line = line2;
        }
        fn_8c0aef24(320, 140, &g_8c10d0f0, 0xff7700ff, 24, line);
    } else if (vmuStatus && vmuTime && vmuTime - g_8c232be0.realtime < 1500) {
        if (vmuStatus == 1) {
            line = "DATA LOADED";
        } else {
            line = "DATA SAVED";
        }
        fn_8c0aef24(320, 140, &g_8c10d0f0, 0x0070d8ff, 24, line);
    }

    if (!info->busy && !vmuStatus) {
        tint = -1;
    } else {
        tint = 0xffffff30;
    }
    fn_8c0af2bc(160, 340, 103, 34, tint, g_8c525c3c);
    if ((vmuMode & 16) && hasData && !vmuStatus) {
        tint = -1;
    } else {
        tint = 0xffffff30;
    }
    fn_8c0af2bc(285, 340, 103, 34, tint, g_8c525c40);
    if ((vmuMode & 32) && valid && !vmuStatus) {
        tint = -1;
    } else {
        tint = 0xffffff30;
    }
    fn_8c0af2bc(400, 340, 103, 34, tint, g_8c525c48);

    if (vmuTime && g_8c232be0.realtime > vmuTime) {
        fn_8c0ae69c(1, -1);
    }
}

static void Vmu_SlotDraw(void)
{
    char *title;

    fn_8c0b65a4();
    fn_8c0adee0(va("PLAYER %d", vmuPlayer + 1));
    if (vmuMode & 1) {
        title = "SETTINGS";
    } else {
        title = "SAVED GAMES";
    }
    fn_8c0ae408(50, 90, 89, 300, 540, 90, title);
    Vmu_DrawSlots();
    fn_8c0adac8(&vmuHelp);
}

static int Vmu_SlotKey(int local, int key)
{
    vmuInfo_t *info;
    int ok;
    int busy;
    int sound;
    char *name;

    (void)local;
    info = &g_8c2e2508[g_8c51ecd4];
    ok = info->id && !info->error && info->formatted;
    busy = (ok && info->busy) || vmuStatus;
    if (busy) {
        return 0;
    }

    sound = 0;
    switch (key) {
    case 208:
    case 200:
    case 183:
    case 166:
    case 131:
    case 212:
        if (ok) {
            vmuSlot = (vmuSlot + 4) % 5;
            sound = g_8c525c74;
        }
        break;
    case 209:
    case 201:
    case 184:
    case 172:
    case 132:
    case 213:
        if (ok) {
            vmuSlot = (vmuSlot + 1) % 5;
            sound = g_8c525c74;
        }
        break;
    case 195:
    case 120:
    case 88:
        if (ok && (vmuMode & 16)) {
            if (vmuMode & 1) {
                name = g_8c2e2504->configs[vmuSlot].name;
            } else {
                name = g_8c2e2504->saves[vmuSlot].info;
            }
            if (*name) {
                Vmu_Load();
                sound = g_8c525c74;
            }
        }
        break;
    case 196:
    case 121:
    case 89:
        if (ok && (vmuMode & 32)) {
            vmuConfirmId = vmuId;
            if (vmuMode & 1) {
                name = g_8c2e2504->configs[vmuSlot].name;
            } else {
                name = g_8c2e2504->saves[vmuSlot].info;
            }
            if (!*name) {
                if (vmuConfirmId == vmuId) {
                    Vmu_Save();
                }
            } else {
                fn_8c0b46b4("ARE YOU SURE?", 0, 1, 0, Vmu_Confirm);
            }
        }
        break;
    case 207:
    case 192:
    case 27:
    case 98:
    case 66:
        fn_8c0ae69c(1, -1);
        break;
    }
    return sound;
}

static void Vmu_Exit(void)
{
    fn_8c0537cc();
    if ((vmuMode & 2) && vmuStatus == 1) {
        fn_8c0ae69c(5, -1);
        fn_8c09e6f2();
    } else {
        fn_8c0ae69c(0, -1);
    }
}

static int Vmu_NextPort(int dir)
{
    int i;
    int port;

    port = g_8c51ecd4;
    for (i = 0; i < 8; i++) {
        port = (dir + port + 8) % 8;
        if (port == g_8c51ecd4) {
            break;
        }
        if (g_8c2e2508[port].id) {
            g_8c51ecd4 = port;
            return g_8c525c74;
        }
    }
    return 0;
}

static void Vmu_DrawPorts(void)
{
    int i;
    int x;
    int y;
    int w;
    int h;
    int color;
    int shader;
    int tint;

    if (g_8c51ecd4 >= 0) {
        if (!g_8c2e2508[g_8c51ecd4].id) {
            g_8c51ecd4 = -1;
            Vmu_NextPort(1);
        }
    } else {
        Vmu_NextPort(1);
    }

    x = 170;
    y = 240;
    for (i = 0; i < 4; i++, x += 100) {
        if (!g_8c2e2508[i * 2].id) {
            w = 80;
            h = 90;
            shader = g_8c525b34;
            color = -1;
        } else if (g_8c51ecd4 == i * 2) {
            w = 95;
            h = 107;
            shader = g_8c525b3c;
            color = fn_8c0aed34(0xffffff00, 0xffffffff, 0.75 + 0.25 * sin(g_8c232be0.realtime * (1.0f / 75)));
        } else {
            w = 80;
            h = 90;
            shader = g_8c525b3c;
            color = 0xffffff40;
        }
        fn_8c0af296(x - w / 2, y - h - 5, w, h, color, shader);

        if (!g_8c2e2508[i * 2 + 1].id) {
            w = 80;
            h = 90;
            shader = g_8c525b34;
            color = -1;
        } else if (g_8c51ecd4 == i * 2 + 1) {
            w = 95;
            h = 107;
            shader = g_8c525b3c;
            color = fn_8c0aed34(0xffffff00, 0xffffffff, 0.75 + 0.25 * sin(g_8c232be0.realtime * (1.0f / 75)));
        } else {
            w = 80;
            h = 90;
            shader = g_8c525b3c;
            color = 0xffffff40;
        }
        fn_8c0af296(x - w / 2, y + 5, w, h, color, shader);

        if (g_8c51ecd4 >= 0 && g_8c51ecd4 / 2 == i) {
            color = 0xff7700ff;
        } else {
            color = 0x80808080;
        }
        fn_8c0af296(x - 32, 208, 64, 64, color, g_8c525c28[i]);
    }

    fn_8c0af2bc(200, 345, 103, 34, -1, g_8c525c3c);
    if (g_8c51ecd4 >= 0) {
        tint = -1;
    } else {
        tint = 0xffffff30;
    }
    fn_8c0af2bc(340, 345, 103, 34, tint, g_8c525c38);
}

static void Vmu_PortDraw(void)
{
    fn_8c0b65a4();
    fn_8c0adee0(va("PLAYER %d", vmuPlayer + 1));
    fn_8c0ae408(65, 90, 89, 300, 510, 90, "VMU");
    Vmu_DrawPorts();
    fn_8c0adac8(&vmuHelp);
}

static void Vmu_OpenSlots(void);

static int Vmu_PortKey(int local, int key)
{
    int sound;

    sound = 0;
    switch (key) {
    case 9:
        if (fn_8c04c2d0(local, 137)) {
            sound = Vmu_NextPort(-1);
        } else {
            sound = Vmu_NextPort(1);
        }
        break;
    case 208:
    case 200:
    case 183:
    case 166:
    case 131:
    case 210:
    case 202:
    case 185:
    case 168:
    case 133:
    case 212:
        sound = Vmu_NextPort(-1);
        break;
    case 209:
    case 201:
    case 184:
    case 172:
    case 132:
    case 211:
    case 203:
    case 186:
    case 170:
    case 134:
    case 213:
        sound = Vmu_NextPort(1);
        break;
    case 191:
    case 97:
    case 65:
    case 174:
    case 13:
    case 205:
        if (g_8c51ecd4 >= 0) {
            if (vmuMode & 3) {
                Vmu_OpenSlots();
            } else {
                Vmu_Exit();
            }
        }
        break;
    case 207:
    case 192:
    case 27:
    case 98:
    case 66:
        g_8c51ecd4 = -1;
        Vmu_Exit();
        break;
    }
    return sound;
}

static void Vmu_PortFrame(void)
{
    Vmu_Exit();
}

void fn_8c09bf7c(void)
{
    fn_8c0ae940(vmuCheckShaders);
    fn_8c0536b8();
    fn_8c0ae7a0(&vmuCheckMenu, 1);
    fn_8c0a8732(2, NULL, 0);
}

static void Vmu_OpenSlots(void)
{
    vmuId = 0;
    vmuSlot = 0;
    vmuStatus = 0;
    vmuTime = 0;
    fn_8c0ae7a0(&vmuSlotMenu, 0);
    if (vmuMode & 1) {
        vmuHelp.text = "^/SELECT A CONFIGURATION TO LOAD OR SAVE. ";
    } else {
        vmuHelp.text = "^/SELECT A SLOT TO LOAD OR SAVE YOUR GAME. ";
    }
    fn_8c0ada14(&vmuHelp);
}

void fn_8c09bfdc(int player, int mode)
{
    vmuPlayer = player;
    vmuMode = mode;
    g_8c51ecd4 = -1;
    fn_8c0ae940(vmuShaders);
    fn_8c0ae7a0(&vmuPortMenu, 4);
    vmuHelp.text = "^/PLUG IN OR SELECT A VMU TO USE. ";
    fn_8c0ada14(&vmuHelp);
    fn_8c0536b8();
}
