/* DC-only SELECT DEVICE menu: each device icon moves to a player quadrant and locks in. */
#define NULL ((void *)0)

typedef struct {
    int *handle;
    char *name;
} shaderDef_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    int pad0[3];
    void (*init)(void);
    void (*draw)(void);
    int (*key)(int local, int key);
    int pad1[5];
} menu_t;

typedef struct {
    int pad[10];
} font_t;

typedef struct {
    int shader;
    int x;
    int y;
    int startX;
    int endX;
    int startY;
    int endY;
    int startTime;
    int port;
    int slot;
    int locked;
} device_t;

extern clientStatic_t cls;
extern int uiSound_move;
extern int uiSound_buzz;
extern int uiShader_device_outline;
extern int uiShader_device_texture;
extern int uiShader_device_joy;
extern int uiShader_device_key;
extern int uiShader_device_mouse;
extern int uiShader_dreamcastlogo;
extern int uiShader_device_panther;
extern int uiShader_player_nums[4];
extern int uiShader_button_a;
extern int uiShader_button_b;
extern int playerColors[4][2];
extern font_t fontProp_120x150;
extern font_t fontBig_160x160;
extern font_t fontBigGlow_160x160;

char *va(char *format, ...);
void Cvar_SetValue(const char *var_name, float value);
double sin(double x);
void *memset(void *d, int c, unsigned long n);
void RE_StretchPic(float x, float y, float w, float h, float s1, float t1, float s2, float t2, int color, int shader);
void UI2_DrawPicNoClip(int x, int y, int w, int h, int color, int shader);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
void UI2_DrawString(int x, int y, font_t *font, int color, int style, const char *str);
int UI2_LerpColor(int color1, int color2, float frac);
void UI2_PlaySound(int sfx);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *menu, int flags);
void UI2_RegisterShaders(shaderDef_t *defs);
void UI2_DrawCharacterBackdrop(void);
void GameType_Open(void);
void Key_SetLocalNum(int port, int slot);
int DC_GetDeviceType(int port);

static void Device_Init(void);
static void Device_Draw(void);
static int Device_Key(int local, int key);

int deviceReadyCount;
int deviceSlotLocked[4];
static int numSlots;
static int numDevices;
static device_t devices[4];
static int startTime;

static shaderDef_t deviceShaders[] = {
    { &uiShader_device_outline, "ui/device_outline" },
    { &uiShader_device_texture, "ui/device_texture" },
    { &uiShader_device_joy, "ui/device_joy" },
    { &uiShader_device_key, "ui/device_key" },
    { &uiShader_device_mouse, "ui/device_mouse" },
    { &uiShader_device_panther, "ui/device_panther" },
    { &uiShader_player_nums[0], "ui/player_num01" },
    { &uiShader_player_nums[1], "ui/player_num02" },
    { &uiShader_player_nums[2], "ui/player_num03" },
    { &uiShader_player_nums[3], "ui/player_num04" },
    { &uiShader_button_a, "ui/button_a" },
    { &uiShader_button_b, "ui/button_b" },
    { &uiShader_dreamcastlogo, "dreamcastlogo" },
    { NULL, NULL }
};

static menu_t deviceMenu = {
    { 0, 0, 0 }, Device_Init, Device_Draw, Device_Key, { 0, 0, 0, 0, 0 }
};

static int Device_Move(device_t *dev, int dir)
{
    int index;
    int slot;
    int oldSlot;
    int i;
    int j;
    int count;
    int shader;
    int y;
    int x;

    index = dev - devices;
    oldSlot = dev->slot;

    if (dir) {
        slot = dev->slot;
        if (slot == -1) {
            switch (index) {
            case 0:
                if (dir == 3 || dir == 1) {
                    slot = 0;
                } else if (dir == 4) {
                    slot = 1;
                } else if (dir == 2) {
                    slot = 2;
                }
                break;
            case 1:
                if (dir == 4 || dir == 1) {
                    slot = 1;
                } else if (dir == 3) {
                    slot = 0;
                } else if (dir == 2) {
                    slot = 3;
                }
                break;
            case 2:
                if (dir == 3 || dir == 2) {
                    slot = 2;
                } else if (dir == 4) {
                    slot = 3;
                } else if (dir == 1) {
                    slot = 0;
                }
                break;
            case 3:
                if (dir == 4 || dir == 2) {
                    slot = 3;
                } else if (dir == 3) {
                    slot = 2;
                } else if (dir == 1) {
                    slot = 1;
                }
                break;
            }
        } else {
            if (dir == 3) {
                if (!(slot & 1)) {
                    return 0;
                }
                slot &= ~1;
            } else if (dir == 4) {
                if (slot & 1) {
                    return 0;
                }
                slot |= 1;
            }
            if (dir == 1) {
                if (!(slot & 2)) {
                    return 0;
                }
                slot &= ~2;
            } else if (dir == 2) {
                if (slot & 2) {
                    return 0;
                }
                slot |= 2;
            }
        }

        for (i = 0; i < 2; i++) {
            if (slot > numSlots - 1 || deviceSlotLocked[slot]) {
                goto next;
            }
            shader = 0;
            count = 0;
            for (j = 0; j < numDevices; j++) {
                if (devices[j].slot == slot) {
                    shader = devices[j].shader;
                    count++;
                }
            }
            if (count < 2 && shader != dev->shader) {
                break;
            }
next:
            if (dir == 4 || dir == 3) {
                slot ^= 2;
            } else {
                slot ^= 1;
            }
        }
        if (i >= 2) {
            slot = -1;
        }
        dev->slot = slot;
    } else {
        dev->locked = 0;
        dev->slot = -1;
    }

    switch (dev->slot) {
    case -1:
        switch (index) {
        case 0:
            x = 277;
            y = 181;
            break;
        case 1:
            x = 362;
            y = 181;
            break;
        case 2:
            x = 277;
            y = 298;
            break;
        case 3:
            x = 362;
            y = 298;
            break;
        }
        break;
    case 0:
        x = 167;
        y = 120;
        break;
    case 1:
        x = 472;
        y = 120;
        break;
    case 2:
        x = 167;
        y = 360;
        break;
    case 3:
        x = 472;
        y = 360;
        break;
    }

    dev->startTime = cls.realtime;
    dev->endX = x;
    dev->endY = y;
    dev->startX = dev->x;
    dev->startY = dev->y;

    if (dev->slot != oldSlot) {
        return uiSound_move;
    }
    return 0;
}

static int Device_Select(device_t *dev)
{
    int slot;
    int i;

    slot = dev->slot;
    if (slot < 0) {
        return uiSound_buzz;
    }
    if (deviceSlotLocked[slot]) {
        return 0;
    }
    for (i = 0, dev = devices; i < numDevices; i++, dev++) {
        if (dev->slot == slot) {
            dev->locked = 1;
        }
    }
    deviceSlotLocked[slot] = 1;
    return uiSound_move;
}

static int Device_Unselect(device_t *dev)
{
    int slot;
    int i;

    slot = dev->slot;
    if (slot < 0) {
        return uiSound_buzz;
    }
    for (i = 0, dev = devices; i < numDevices; i++, dev++) {
        if (dev->slot == slot) {
            Device_Move(dev, 0);
        }
    }
    deviceSlotLocked[slot] = 0;
    return uiSound_move;
}

static void Device_DrawPort(int port)
{
    int i;
    int found;
    int color;

    found = 0;
    for (i = 0; i < numDevices; i++) {
        if (devices[i].slot == port) {
            found = 1;
            break;
        }
    }

    if (port > numSlots - 1) {
        color = 0x20202000;
    } else {
        color = playerColors[port][found];
    }

    switch (port) {
    case 0:
        RE_StretchPic(32, 33, 271, 174, 0, 0, 1, 1, color | 128, uiShader_device_texture);
        RE_StretchPic(32, 33, 271, 174, 0, 0, 1, 1, color | 255, uiShader_device_outline);
        UI2_DrawPicNoClip(122, 75, 90, 90, color | 160, uiShader_player_nums[0]);
        if (found) {
            if (!deviceSlotLocked[0]) {
                UI2_DrawPicNoClip(116, 42, 103, 34, -1, uiShader_button_a);
            }
            UI2_DrawPicNoClip(116, 164, 103, 34, -1, uiShader_button_b);
        }
        break;
    case 1:
        RE_StretchPic(337, 33, 271, 174, 1, 0, 0, 1, color | 128, uiShader_device_texture);
        RE_StretchPic(337, 33, 271, 174, 1, 0, 0, 1, color | 255, uiShader_device_outline);
        UI2_DrawPicNoClip(427, 75, 90, 90, color | 160, uiShader_player_nums[1]);
        if (found) {
            if (!deviceSlotLocked[1]) {
                UI2_DrawPicNoClip(421, 42, 103, 34, -1, uiShader_button_a);
            }
            UI2_DrawPicNoClip(421, 164, 103, 34, -1, uiShader_button_b);
        }
        break;
    case 2:
        RE_StretchPic(32, 273, 271, 174, 0, 1, 1, 0, color | 128, uiShader_device_texture);
        RE_StretchPic(32, 273, 271, 174, 0, 1, 1, 0, color | 255, uiShader_device_outline);
        UI2_DrawPicNoClip(122, 315, 90, 90, color | 160, uiShader_player_nums[2]);
        if (found) {
            if (!deviceSlotLocked[2]) {
                UI2_DrawPicNoClip(116, 282, 103, 34, -1, uiShader_button_a);
            }
            UI2_DrawPicNoClip(116, 404, 103, 34, -1, uiShader_button_b);
        }
        break;
    case 3:
        RE_StretchPic(337, 273, 271, 174, 1, 1, 0, 0, color | 128, uiShader_device_texture);
        RE_StretchPic(337, 273, 271, 174, 1, 1, 0, 0, color | 255, uiShader_device_outline);
        UI2_DrawPicNoClip(427, 315, 90, 90, color | 160, uiShader_player_nums[3]);
        if (found) {
            if (!deviceSlotLocked[3]) {
                UI2_DrawPicNoClip(421, 282, 103, 34, -1, uiShader_button_a);
            }
            UI2_DrawPicNoClip(421, 404, 103, 34, -1, uiShader_button_b);
        }
        break;
    }
}

static void Device_Update(void)
{
    int i;
    int count;
    int type;
    int pos;
    int color;
    float frac;
    device_t *dev;

    count = 0;
    for (i = 0; i < 4; i++) {
        type = DC_GetDeviceType(i);
        switch (type) {
        case 2:
            type = uiShader_device_key;
            break;
        case 1:
            type = uiShader_device_joy;
            break;
        case 3:
            type = uiShader_device_mouse;
            break;
        case 4:
            type = uiShader_device_panther;
            break;
        default:
            continue;
        }
        devices[count].shader = type;
        devices[count].port = i;
        count++;
    }

    if (numDevices != count) {
        if (numDevices >= 0) {
            UI2_PlaySound(uiSound_move);
        }
        numDevices = count;
        numSlots = count;
        startTime = 0;
        for (i = 0; i < count; i++) {
            Device_Move(&devices[i], 0);
            devices[i].startTime = 1;
        }
        for (i = 0; i < 4; i++) {
            deviceSlotLocked[i] = 0;
        }
        for (i = 0; i < 4; i++) {
            Key_SetLocalNum(i, -1);
        }
        for (i = 0; i < count; i++) {
            Key_SetLocalNum(devices[i].port, i);
        }
    }

    dev = devices;
    for (i = 0; i < numDevices; i++, dev++) {
        if (dev->startTime) {
            frac = (cls.realtime - dev->startTime) * 0.005f;
            if (frac > 1 || dev->locked) {
                frac = 1;
                dev->startTime = 0;
            }
            dev->x = dev->startX + frac * (dev->endX - dev->startX);
            dev->y = dev->startY + frac * (dev->endY - dev->startY);
        }

        pos = -1;
        if (dev->x < 256) {
            if (dev->y < 176) {
                pos = 0;
            } else if (dev->y > 304) {
                pos = 2;
            }
        } else if (dev->x > 384) {
            if (dev->y < 176) {
                pos = 1;
            } else if (dev->y > 304) {
                pos = 3;
            }
        }

        if (pos == -1 || dev->slot == -1) {
            color = 0xc0c0c0ff;
        } else {
            color = playerColors[pos][1] | 255;
        }
        if (!dev->locked) {
            color = UI2_LerpColor(0x808080ff, color, 0.5 + 0.5 * sin(cls.realtime * (1.0f / 75)));
        }
        UI2_DrawPic(dev->x - 32, dev->y - 32, 64, 64, color, dev->shader);
    }
}

static void Device_DrawReady(void)
{
    int port;
    int i;
    int ready;
    int color;
    int style;
    int x;
    int y;

    ready = 0;
    for (port = 0; port < 4; port++) {
        for (i = 0; i < numDevices; i++) {
            if (devices[i].slot != port) {
                continue;
            }
            if (deviceSlotLocked[port]) {
                if (ready >= 0) {
                    ready++;
                }
                color = 0xffffffa0;
                style = 8;
            } else {
                color = 0xffffff60;
                ready = -1;
                style = 24;
            }
            switch (port) {
            case 0:
                x = 167;
                y = 102;
                break;
            case 1:
                x = 472;
                y = 102;
                break;
            case 2:
                x = 167;
                y = 342;
                break;
            case 3:
                x = 472;
                y = 342;
                break;
            }
            UI2_DrawString(x, y, &fontProp_120x150, color, style, "READY");
            break;
        }
    }

    if (ready > 0 && !startTime) {
        deviceReadyCount = ready;
        startTime = cls.realtime + 500;
        for (i = 0; i < 4; i++) {
            Key_SetLocalNum(i, -1);
            Cvar_SetValue(va("port%d", i), -1);
        }
        for (i = 0; i < numDevices; i++) {
            Key_SetLocalNum(devices[i].port, devices[i].slot);
            Cvar_SetValue(va("port%d", devices[i].port), devices[i].slot);
        }
    }
}

static int Device_Key(int local, int key)
{
    device_t *dev;
    int sound;
    int i;

    if (startTime) {
        return 0;
    }

    dev = &devices[local];
    sound = 0;

    switch (key) {
    case 208:
    case 200:
    case 183:
    case 166:
    case 131:
    case 212:
        if (!dev->locked) {
            sound = Device_Move(dev, 1);
        }
        break;
    case 209:
    case 201:
    case 184:
    case 172:
    case 132:
    case 213:
        if (!dev->locked) {
            sound = Device_Move(dev, 2);
        }
        break;
    case 210:
    case 202:
    case 185:
    case 168:
    case 133:
        if (!dev->locked) {
            sound = Device_Move(dev, 3);
        }
        break;
    case 211:
    case 203:
    case 186:
    case 170:
    case 134:
        if (!dev->locked) {
            sound = Device_Move(dev, 4);
        }
        break;
    case 191:
    case 97:
    case 65:
    case 174:
    case 13:
    case 205:
        sound = Device_Select(dev);
        break;
    case 192:
    case 98:
    case 66:
    case 127:
    case 27:
    case 207:
        sound = Device_Unselect(dev);
        for (i = 0, dev = devices; i < numDevices; i++, dev++) {
            if (dev->startTime || dev->slot >= 0) {
                break;
            }
        }
        if (i >= numDevices) {
            for (i = 0; i < 4; i++) {
                Key_SetLocalNum(i, 0);
                Cvar_SetValue(va("port%d", i), 0);
            }
            UI2_PopMenu(0, -1);
            sound = 0;
        }
        break;
    }
    return sound;
}

static void Device_Draw(void)
{
    int i;
    char *title;

    UI2_DrawCharacterBackdrop();
    UI2_DrawPic(246, 166, 148, 148, -1, uiShader_dreamcastlogo);
    title = "SELECT DEVICE";
    UI2_DrawString(320, 216, &fontBigGlow_160x160, 0xc05900ff, 8, title);
    UI2_DrawString(320, 216, &fontBig_160x160, 255, 8, title);

    for (i = 0; i < 4; i++) {
        Device_DrawPort(i);
    }
    Device_Update();
    Device_DrawReady();

    if (startTime && startTime < cls.realtime) {
        GameType_Open();
    }
}

static void Device_Init(void)
{
    int i;

    numDevices = -1;
    memset(devices, 0, sizeof(devices));
    for (i = 0; i < 4; i++) {
        deviceSlotLocked[i] = 0;
    }
}

void Device_Menu(void)
{
    UI2_RegisterShaders(deviceShaders);
    UI2_PushMenu(&deviceMenu, 0);
}
