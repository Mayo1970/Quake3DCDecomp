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

extern clientStatic_t cls;
extern vmuData_t *vmuSaveData;
extern vmuInfo_t *vmuDrives;
extern int vmuFileSize;
extern cvar_t *cl_cheats;
extern cvar_t *s_volume;
extern cvar_t *s_musicVolume;
extern cvar_t *s_stereo;
extern int uiShader_startup;
extern int uiShader_white;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_back_layer02;
extern int uiShader_back_layer03;
extern int uiShader_vmu01;
extern int uiShader_vmu03;
extern int uiShader_vmu_ports[4];
extern int uiShader_button_a;
extern int uiShader_button_b;
extern int uiShader_button_x;
extern int uiShader_button_y2;
extern int uiSound_move;
extern int uiSound_out;
extern font_t fontProp_67x50;
extern font_t fontProp_80x150;
extern font_t fontProp_60x100;
extern font_t fontBig_200x200;
extern font_t fontBigGlow_200x200;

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
char *Q_CleanStrCopy(const char *in, int size, char *out);
char *Cvar_PackPlayerVars(int player, char *out);
int Key_GetBinding(int player, int key);
void Key_SetBinding(int player, int key, int bind);
int Key_IsDown(int player, int key);
void DC_SetVolumes(float volume, float music, int stereo);
int DC_VmuCheckFile(int port);
int DC_VmuChecksum(void);
int DC_VmuLoad(int port);
int DC_VmuSave(int port);
void DC_VmuInit(void);
void DC_VmuShutdown(void);
int UI_GetHighestTier(int skill);
void UI_SPLevelMenu(void);
void Fade_Start(int mode, void (*func)(void), int arg);
void UI2_PlaySound(int sfx);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
void UI2_DrawPicNoClip(int x, int y, int w, int h, int color, int shader);
void UI2_DrawRect(int x, int y, int w, int h, int color);
int UI2_LerpColor(int color1, int color2, float frac);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_DrawHelpBox(helpbox_t *box);
void UI2_DrawTitle(char *title);
void UI2_DrawBracketFrame(int a, int b, int c, int d, int e, int f, char *text);
void UI2_DrawWeaponBackdrop(void);
void Confirm_Open(char *text, int a, int b, int c, void (*func)(int result));

static void Vmu_CheckDraw(void);
static int Vmu_CheckKey(int local, int key);
static void Vmu_SlotDraw(void);
static int Vmu_SlotKey(int local, int key);
static void Vmu_PortFrame(void);
static void Vmu_PortDraw(void);
static int Vmu_PortKey(int local, int key);

int vmuSelectedDrive;
static int vmuMode;
static int vmuPlayer;
static int vmuId;
static int vmuSlot;
static int vmuStatus;
static int vmuTime;
static int vmuConfirmId;
static int vmuCount;

static shaderinfo_t vmuCheckShaders[] = {
    { &uiShader_vmu01, "ui/vmu/vmu01" },
    { &uiShader_vmu03, "ui/vmu/vmu03" },
    { &uiShader_startup, "ui/startup" },
    { NULL, NULL }
};

static shaderinfo_t vmuShaders[] = {
    { &uiShader_back_layer02, "ui/back_layer02" },
    { &uiShader_back_layer03, "ui/back_layer03" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_vmu_ports[0], "ui/vmu/porta" },
    { &uiShader_vmu_ports[1], "ui/vmu/portb" },
    { &uiShader_vmu_ports[2], "ui/vmu/portc" },
    { &uiShader_vmu_ports[3], "ui/vmu/portd" },
    { &uiShader_vmu01, "ui/vmu/vmu01" },
    { &uiShader_vmu03, "ui/vmu/vmu03" },
    { &uiShader_button_a, "ui/button_a" },
    { &uiShader_button_b, "ui/button_b" },
    { &uiShader_button_x, "ui/button_x" },
    { &uiShader_button_y2, "ui/button_y2" },
    { NULL, NULL }
};

static helpbox_t vmuHelp = { 102, 100, 0, 415, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };

static menu_t vmuCheckMenu = { 0, 0, NULL, NULL, Vmu_CheckDraw, Vmu_CheckKey, 0, 0, 0, 0, 0 };
static menu_t vmuSlotMenu = { 0, 0, NULL, NULL, Vmu_SlotDraw, Vmu_SlotKey, 0, 0, 0, 0, 0 };
static menu_t vmuPortMenu = { 0, 0, NULL, Vmu_PortFrame, Vmu_PortDraw, Vmu_PortKey, 0, 0, 0, 0, 0 };

static void Vmu_CheckDone(void)
{
    UI2_PopMenu(1, -1);
    DC_VmuShutdown();
}

static void Vmu_CheckTimeout(void)
{
    if (vmuCheckMenu.timer && cls.realtime - vmuCheckMenu.timer > 4000) {
        Fade_Start(1, Vmu_CheckDone, 0);
        UI2_PlaySound(uiSound_out);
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
        count = 33 - (cls.realtime - vmuCheckMenu.timer) / 1000;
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
        info = vmuDrives;
        for (i = 0; i < 8; i++, info++) {
            if (!DC_VmuCheckFile(i)) {
                found = 1;
                freeBlocks = info->freeBlocks;
                break;
            } else if (info->id && info->formatted && info->freeBlocks >= vmuFileSize / 512) {
                freeBlocks = info->freeBlocks;
                break;
            }
        }
        if (freeBlocks || found) {
            if (count > 3) {
                vmuCheckMenu.timer = cls.realtime - 30000;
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
            UI2_PlaySound(uiSound_move);
            vmuCount = count;
        }
    }

    UI2_DrawPic(0, 0, 640, 480, -1, uiShader_startup);
    if (state < 0) {
        shader = uiShader_vmu01;
        color = 0xffffffa0;
    } else if (state == 0) {
        shader = uiShader_vmu03;
        color = 0xffffff60;
    } else {
        shader = uiShader_vmu03;
        color = 0xffffffa0;
    }
    UI2_DrawPic(220, 128, 201, 225, color, shader);
    UI2_DrawString(320, 55, &fontBigGlow_200x200, 0xc05900ff, 8, "VMU");
    UI2_DrawString(320, 55, &fontBig_200x200, 255, 8, "VMU");

    if (state < 0) {
        UI2_DrawString(320, 220, &fontProp_60x100, 0xa0a0a0ff, 9, "LOOKING FOR VMU...");
    } else if (state == 0) {
        UI2_DrawString(320, 140, &fontProp_60x100, 0xa0a0a0ff, 9, "THERE IS NO VMU CONNECTED");
        UI2_DrawString(320, 175, &fontProp_60x100, 0xa0a0a0ff, 9, va("WITH AT LEAST %d FREE BLOCKS.",
            vmuFileSize / 512));
        UI2_DrawString(320, 225, &fontProp_60x100, 0xa0a0a0ff, 9, va("%d FREE BLOCKS ARE REQUIRED", vmuFileSize / 512));
        UI2_DrawString(320, 260, &fontProp_60x100, 0xa0a0a0ff, 9, "FOR SAVING.");
    } else {
        UI2_DrawString(320, 160, &fontProp_60x100, 0xa0a0a0ff, 9, "VMU FOUND.");
        if (!found) {
            UI2_DrawString(320, 225, &fontProp_60x100, 0xa0a0a0ff, 9, va("%d FREE BLOCKS REQUIRED.",
                vmuFileSize / 512));
        } else {
            UI2_DrawString(320, 225, &fontProp_60x100, 0xa0a0a0ff, 9, "GAME FILE FOUND.");
        }
        UI2_DrawString(320, 260, &fontProp_60x100, 0xa0a0a0ff, 9, va("%d FREE BLOCKS AVAILABLE.", freeBlocks));
    }

    if (count <= 30) {
        if (count > 0) {
            UI2_DrawString(320, 330, &fontProp_80x150, 0xa0a0a0ff, 9, va("%d", count));
        }
        UI2_DrawString(320, 420, &fontProp_60x100, 0xff7700ff, 25, "PRESS ANY KEY");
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
        p = (char *)&vmuSaveData->configs[vmuSlot];
        memset(p, 0, sizeof(vmuConfig_t));
        Q_CleanStrCopy(Cvar_VariableString(va("name%d", vmuPlayer)), 11, p);
        q = p + 16;
        p = Cvar_PackPlayerVars(vmuPlayer, q);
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
        save = &vmuSaveData->saves[vmuSlot];
        memset(save, 0, sizeof(vmuSave_t));
        skill = Cvar_VariableIntegerValue("g_spskill");
        tier = UI_GetHighestTier(skill);
        Com_sprintf(save->info, 16, "skill %d tier %d", skill, tier);
        sprintf(buf, "g_spscores%d", skill);
        Cvar_VariableStringBuffer(buf, save->scores, 256);
        Cvar_VariableStringBuffer("g_spawards", save->awards, 64);
        save->cheats = cl_cheats->integer;
    }
    vmuStatus = 2;
    sum = DC_VmuChecksum();
    if (sum != vmuSaveData->checksum) {
        DC_VmuSave(vmuSelectedDrive);
        vmuTime = 0;
    } else {
        vmuTime = cls.realtime + 1500;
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
        cfg = &vmuSaveData->configs[vmuSlot];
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
        DC_SetVolumes(s_volume->value, s_musicVolume->value, s_stereo->integer);
    } else {
        save = &vmuSaveData->saves[vmuSlot];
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
    vmuTime = cls.realtime + 1500;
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

    info = &vmuDrives[vmuSelectedDrive];
    if (!info->id) {
        shader = uiShader_vmu01;
        color = -1;
        iconColor = 0x80808080;
        line1 = "PLEASE INSERT VMU";
        line2 = "LOOKING FOR VMU";
        vmuStatus = 0;
        vmuTime = 0;
    } else if (!info->formatted) {
        shader = uiShader_vmu03;
        color = -1;
        iconColor = 0xff7700ff;
        line1 = "VMU NOT FORMATTED";
        line2 = "PLEASE FORMAT VMU";
        vmuStatus = 0;
        vmuTime = 0;
    } else if (info->error) {
        shader = uiShader_vmu03;
        color = 0xff6060ff;
        iconColor = 0xff7700ff;
        if (info->error == -252) {
            line1 = "VMU FULL";
            line2 = va("%d BLOCKS NEEDED", vmuFileSize / 512);
        } else {
            line1 = "VMU ERROR";
            line2 = "PLEASE RE-INSERT";
        }
        vmuStatus = 0;
        vmuTime = 0;
    } else if (info->busy) {
        shader = uiShader_vmu03;
        color = 0xffffff40;
        iconColor = 0xff770080;
        line1 = "VMU BUSY";
        line2 = "DO NOT REMOVE!";
        if (vmuStatus) {
            vmuTime = cls.realtime + 1500;
        }
    } else {
        shader = uiShader_vmu03;
        color = -1;
        iconColor = 0xff7700ff;
        line1 = NULL;
        line2 = NULL;
    }

    if (!line1 && vmuId != info->id) {
        vmuId = info->id;
        DC_VmuLoad(vmuSelectedDrive);
        vmuSlot = 0;
    }
    valid = !line1 && vmuSaveData->magic == 0x226842e3;

    UI2_DrawPic(90, 177, 112, 125, color, shader);
    UI2_DrawPic(114, 207, 64, 64, iconColor, uiShader_vmu_ports[vmuSelectedDrive / 2]);

    if (info->busy) {
        if (info->total > 0) {
            frac = (float)info->done / info->total;
        } else {
            frac = 1;
        }
        UI2_DrawPic(110, 306, 82, 8, 0xa0a0a0ff, uiShader_white);
        UI2_DrawPic(111, 307, 80, 6, 0x262626ff, uiShader_white);
        UI2_DrawPic(111, 307, frac * 80, 6, 0x0070d8ff, uiShader_white);
    }

    hasData = 0;
    for (i = 0, y = 170; i < 5; i++, y += 30) {
        UI2_DrawRect(230, y - 6, 305, 24, 0x0070d8ff);
        if (valid) {
            if (vmuMode & 1) {
                name = vmuSaveData->configs[i].name;
            } else {
                name = vmuSaveData->saves[i].info;
            }
            if (i == vmuSlot) {
                UI2_DrawPic(230, y - 6, 305, 24, 0x0070d8ff, uiShader_white);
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
            UI2_DrawString(235, y, &fontProp_67x50, textColor, 2, name);
        }
    }

    if (line1 != NULL) {
        if (cls.realtime & 512) {
            line = line1;
        } else {
            line = line2;
        }
        UI2_DrawString(320, 140, &fontProp_67x50, 0xff7700ff, 24, line);
    } else if (vmuStatus && vmuTime && vmuTime - cls.realtime < 1500) {
        if (vmuStatus == 1) {
            line = "DATA LOADED";
        } else {
            line = "DATA SAVED";
        }
        UI2_DrawString(320, 140, &fontProp_67x50, 0x0070d8ff, 24, line);
    }

    if (!info->busy && !vmuStatus) {
        tint = -1;
    } else {
        tint = 0xffffff30;
    }
    UI2_DrawPicNoClip(160, 340, 103, 34, tint, uiShader_button_b);
    if ((vmuMode & 16) && hasData && !vmuStatus) {
        tint = -1;
    } else {
        tint = 0xffffff30;
    }
    UI2_DrawPicNoClip(285, 340, 103, 34, tint, uiShader_button_x);
    if ((vmuMode & 32) && valid && !vmuStatus) {
        tint = -1;
    } else {
        tint = 0xffffff30;
    }
    UI2_DrawPicNoClip(400, 340, 103, 34, tint, uiShader_button_y2);

    if (vmuTime && cls.realtime > vmuTime) {
        UI2_PopMenu(1, -1);
    }
}

static void Vmu_SlotDraw(void)
{
    char *title;

    UI2_DrawWeaponBackdrop();
    UI2_DrawTitle(va("PLAYER %d", vmuPlayer + 1));
    if (vmuMode & 1) {
        title = "SETTINGS";
    } else {
        title = "SAVED GAMES";
    }
    UI2_DrawBracketFrame(50, 90, 89, 300, 540, 90, title);
    Vmu_DrawSlots();
    UI2_DrawHelpBox(&vmuHelp);
}

static int Vmu_SlotKey(int local, int key)
{
    vmuInfo_t *info;
    int ok;
    int busy;
    int sound;
    char *name;

    (void)local;
    info = &vmuDrives[vmuSelectedDrive];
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
            sound = uiSound_move;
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
            sound = uiSound_move;
        }
        break;
    case 195:
    case 120:
    case 88:
        if (ok && (vmuMode & 16)) {
            if (vmuMode & 1) {
                name = vmuSaveData->configs[vmuSlot].name;
            } else {
                name = vmuSaveData->saves[vmuSlot].info;
            }
            if (*name) {
                Vmu_Load();
                sound = uiSound_move;
            }
        }
        break;
    case 196:
    case 121:
    case 89:
        if (ok && (vmuMode & 32)) {
            vmuConfirmId = vmuId;
            if (vmuMode & 1) {
                name = vmuSaveData->configs[vmuSlot].name;
            } else {
                name = vmuSaveData->saves[vmuSlot].info;
            }
            if (!*name) {
                if (vmuConfirmId == vmuId) {
                    Vmu_Save();
                }
            } else {
                Confirm_Open("ARE YOU SURE?", 0, 1, 0, Vmu_Confirm);
            }
        }
        break;
    case 207:
    case 192:
    case 27:
    case 98:
    case 66:
        UI2_PopMenu(1, -1);
        break;
    }
    return sound;
}

static void Vmu_Exit(void)
{
    DC_VmuShutdown();
    if ((vmuMode & 2) && vmuStatus == 1) {
        UI2_PopMenu(5, -1);
        UI_SPLevelMenu();
    } else {
        UI2_PopMenu(0, -1);
    }
}

static int Vmu_NextPort(int dir)
{
    int i;
    int port;

    port = vmuSelectedDrive;
    for (i = 0; i < 8; i++) {
        port = (dir + port + 8) % 8;
        if (port == vmuSelectedDrive) {
            break;
        }
        if (vmuDrives[port].id) {
            vmuSelectedDrive = port;
            return uiSound_move;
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

    if (vmuSelectedDrive >= 0) {
        if (!vmuDrives[vmuSelectedDrive].id) {
            vmuSelectedDrive = -1;
            Vmu_NextPort(1);
        }
    } else {
        Vmu_NextPort(1);
    }

    x = 170;
    y = 240;
    for (i = 0; i < 4; i++, x += 100) {
        if (!vmuDrives[i * 2].id) {
            w = 80;
            h = 90;
            shader = uiShader_vmu01;
            color = -1;
        } else if (vmuSelectedDrive == i * 2) {
            w = 95;
            h = 107;
            shader = uiShader_vmu03;
            color = UI2_LerpColor(0xffffff00, 0xffffffff, 0.75 + 0.25 * sin(cls.realtime * (1.0f / 75)));
        } else {
            w = 80;
            h = 90;
            shader = uiShader_vmu03;
            color = 0xffffff40;
        }
        UI2_DrawPic(x - w / 2, y - h - 5, w, h, color, shader);

        if (!vmuDrives[i * 2 + 1].id) {
            w = 80;
            h = 90;
            shader = uiShader_vmu01;
            color = -1;
        } else if (vmuSelectedDrive == i * 2 + 1) {
            w = 95;
            h = 107;
            shader = uiShader_vmu03;
            color = UI2_LerpColor(0xffffff00, 0xffffffff, 0.75 + 0.25 * sin(cls.realtime * (1.0f / 75)));
        } else {
            w = 80;
            h = 90;
            shader = uiShader_vmu03;
            color = 0xffffff40;
        }
        UI2_DrawPic(x - w / 2, y + 5, w, h, color, shader);

        if (vmuSelectedDrive >= 0 && vmuSelectedDrive / 2 == i) {
            color = 0xff7700ff;
        } else {
            color = 0x80808080;
        }
        UI2_DrawPic(x - 32, 208, 64, 64, color, uiShader_vmu_ports[i]);
    }

    UI2_DrawPicNoClip(200, 345, 103, 34, -1, uiShader_button_b);
    if (vmuSelectedDrive >= 0) {
        tint = -1;
    } else {
        tint = 0xffffff30;
    }
    UI2_DrawPicNoClip(340, 345, 103, 34, tint, uiShader_button_a);
}

static void Vmu_PortDraw(void)
{
    UI2_DrawWeaponBackdrop();
    UI2_DrawTitle(va("PLAYER %d", vmuPlayer + 1));
    UI2_DrawBracketFrame(65, 90, 89, 300, 510, 90, "VMU");
    Vmu_DrawPorts();
    UI2_DrawHelpBox(&vmuHelp);
}

static void Vmu_OpenSlots(void);

static int Vmu_PortKey(int local, int key)
{
    int sound;

    sound = 0;
    switch (key) {
    case 9:
        if (Key_IsDown(local, 137)) {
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
        if (vmuSelectedDrive >= 0) {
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
        vmuSelectedDrive = -1;
        Vmu_Exit();
        break;
    }
    return sound;
}

static void Vmu_PortFrame(void)
{
    Vmu_Exit();
}

void Vmu_OpenCheck(void)
{
    UI2_RegisterShaders(vmuCheckShaders);
    DC_VmuInit();
    UI2_PushMenu(&vmuCheckMenu, 1);
    Fade_Start(2, NULL, 0);
}

static void Vmu_OpenSlots(void)
{
    vmuId = 0;
    vmuSlot = 0;
    vmuStatus = 0;
    vmuTime = 0;
    UI2_PushMenu(&vmuSlotMenu, 0);
    if (vmuMode & 1) {
        vmuHelp.text = "^/SELECT A CONFIGURATION TO LOAD OR SAVE. ";
    } else {
        vmuHelp.text = "^/SELECT A SLOT TO LOAD OR SAVE YOUR GAME. ";
    }
    UI2_InitHelpBox(&vmuHelp);
}

void Vmu_OpenPorts(int player, int mode)
{
    vmuPlayer = player;
    vmuMode = mode;
    vmuSelectedDrive = -1;
    UI2_RegisterShaders(vmuShaders);
    UI2_PushMenu(&vmuPortMenu, 4);
    vmuHelp.text = "^/PLUG IN OR SELECT A VMU TO USE. ";
    UI2_InitHelpBox(&vmuHelp);
    DC_VmuInit();
}
