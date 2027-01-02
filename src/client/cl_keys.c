/* cl_keys.c; DC key states are per local player, in cls.locals[]; localMap gives each
   controller's player. Stick movement becomes key events only while keyCatchers is nonzero. */
#ifdef __GNUC__
/* Host build only: CL_KeyEvent keeps an unused buffer to match the original's stack frame. */
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define CA_ACTIVE 9
#define MAX_KEYS 256

#define K_ESCAPE 27
#define K_CAPSLOCK 128
#define K_SHIFT 137
#define K_KP_NUMLOCK 180
#define K_DC_START 204

#define KEYCATCH_CONSOLE 1
#define KEYCATCH_UI 2
#define KEYCATCH_MESSAGE 4

typedef int qboolean;

typedef struct {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct {
    int binding;
    void (*func)(int localNum, int down);
    int down;
} qkey_t;

typedef struct {
    int localNum;
    int state;
    char pad8[8];
    qkey_t keys[MAX_KEYS];
    int anykeydown;
    int capslock;
    int numlock;
    int in_left;
    int in_right;
    int in_forward;
    int in_back;
    int in_lookup;
    int in_lookdown;
    int in_moveleft;
    int in_moveright;
    int in_strafe;
    int in_speed;
    int in_up;
    int in_down;
    int in_attack;
    int in_use;
    int in_gesture;
    int joyx;
    int joyy;
    int menux;
    int menuy;
    char pad3176[8];
    cvar_t *triggerSens;
    cvar_t *lrSens;
    cvar_t *trigger199Sens;
    cvar_t *trigger198Sens;
    char pad3200[64];
} localClient_t;

typedef struct {
    int keyCatchers;
    int activeLocal;
    char pad8[2240];
    int localServer;
    int demoplaying;
    char pad2256[0x9e77c - 2256];
    int localMap[4];
    char pad[4];
    localClient_t locals[4];
} clientStatic_t;

typedef struct {
    char *name;
    int keynum;
} keyname_t;

extern clientStatic_t cls;
extern void (*keyBindingFuncs[])(int localNum, int down);

unsigned long strlen(const char *s);
int Q_stricmp(const char *a, const char *b);
void CL_DemoCompleted(void);
qboolean Cbuf_IsEmpty(void);
void Message_Key(int local, int key);
void Console_Key(int local, int key);
void Con_ToggleConsole_f(int local);
void UI_KeyEvent(int local, int ch, int key);
void UI_SetActiveMenu(int a, int b);

keyname_t keynames[] = {
    {"TAB", 9},
    {"ENTER", 13},
    {"ESCAPE", 27},
    {"SPACE", 32},
    {"BACKSPACE", 127},
    {"UPARROW", 131},
    {"DOWNARROW", 132},
    {"LEFTARROW", 133},
    {"RIGHTARROW", 134},
    {"ALT", 135},
    {"CTRL", 136},
    {"SHIFT", 137},
    {"CAPSLOCK", 128},
    {"SCROLLLOCK", 144},
    {"PRINTSCREEN", 145},
    {"S1", 146},
    {"S2", 147},
    {"S3", 148},
    {"F1", 149},
    {"F2", 150},
    {"F3", 151},
    {"F4", 152},
    {"F5", 153},
    {"F6", 154},
    {"F7", 155},
    {"F8", 156},
    {"F9", 157},
    {"F10", 158},
    {"F11", 159},
    {"F12", 160},
    {"INS", 138},
    {"DEL", 139},
    {"PGDN", 140},
    {"PGUP", 141},
    {"HOME", 142},
    {"END", 143},
    {"PAD_UP", 183},
    {"PAD_DOWN", 184},
    {"PAD_LEFT", 185},
    {"PAD_RIGHT", 186},
    {"PAD_UP2", 187},
    {"PAD_DOWN2", 188},
    {"PAD_LEFT2", 189},
    {"PAD_RIGHT2", 190},
    {"BUTTON_A", 191},
    {"BUTTON_B", 192},
    {"BUTTON_C", 193},
    {"BUTTON_D", 194},
    {"BUTTON_X", 195},
    {"BUTTON_Y", 196},
    {"BUTTON_Z", 197},
    {"JOYSTICK_UP", 200},
    {"JOYSTICK_DOWN", 201},
    {"JOYSTICK_LEFT", 202},
    {"JOYSTICK_RIGHT", 203},
    {"TRIGGER_LEFT", 198},
    {"TRIGGER_RIGHT", 199},
    {"KP_HOME", 165},
    {"KP_UPARROW", 166},
    {"KP_PGUP", 167},
    {"KP_LEFTARROW", 168},
    {"KP_5", 169},
    {"KP_RIGHTARROW", 170},
    {"KP_END", 171},
    {"KP_DOWNARROW", 172},
    {"KP_PGDN", 173},
    {"KP_ENTER", 174},
    {"KP_INS", 175},
    {"KP_DEL", 176},
    {"KP_SLASH", 177},
    {"KP_MINUS", 178},
    {"KP_PLUS", 179},
    {"KP_NUMLOCK", 180},
    {"KP_STAR", 181},
    {"PAUSE", 130},
    {"SEMICOLON", 59},
    {"MOUSE1", 205},
    {"MOUSE2", 206},
    {"MOUSE3", 207},
    {"WHEELUP", 212},
    {"WHEELDOWN", 213},
    {NULL, 0}
};

int shiftKeys[][2] = {
    {33, 33}, {34, 34}, {35, 35}, {36, 36}, {37, 37}, {38, 38}, {39, 34}, {40, 40}, {41, 41}, {42, 42}, {43, 43}, {44, 60}, {45, 95}, {46, 62}, {47, 63}, {48, 41}, {49, 33}, {50, 64}, {51, 35}, {52, 36}, {53, 37}, {54, 94}, {55, 38}, {56, 42}, {57, 40}, {58, 58}, {59, 58}, {60, 60}, {61, 43}, {62, 62}, {63, 63}, {64, 64}, {65, 65}, {66, 66}, {67, 67}, {68, 68}, {69, 69}, {70, 70}, {71, 71}, {72, 72}, {73, 73}, {74, 74}, {75, 75}, {76, 76}, {77, 77}, {78, 78}, {79, 79}, {80, 80}, {81, 81}, {82, 82}, {83, 83}, {84, 84}, {85, 85}, {86, 86}, {87, 87}, {88, 88}, {89, 89}, {90, 90}, {91, 123}, {92, 124}, {93, 125}, {94, 94}, {95, 95}, {96, 126}, {97, 65}, {98, 66}, {99, 67}, {100, 68}, {101, 69}, {102, 70}, {103, 71}, {104, 72}, {105, 73}, {106, 74}, {107, 75}, {108, 76}, {109, 77}, {110, 78}, {111, 79}, {112, 80}, {113, 81}, {114, 82}, {115, 83}, {116, 84}, {117, 85}, {118, 86}, {119, 87}, {120, 88}, {121, 89}, {122, 90}, {123, 123}, {124, 124}, {125, 125}, {126, 126}
};

int numpadKeys[][2] = {
    {165, 55}, {166, 56}, {167, 57}, {168, 52}, {169, 53}, {170, 54}, {171, 49}, {172, 50}, {173, 51}, {174, 174}, {175, 48}, {176, 46}, {47, 47}, {45, 45}, {43, 43}, {180, 180}, {42, 42}
};

int Key_IsDown(int localNum, int keynum) {
    if (keynum < 0 || keynum >= MAX_KEYS) {
        return 0;
    }
    return cls.locals[localNum].keys[keynum].down;
}

int Key_StringToKeynum(char *str) {
    keyname_t *kn;
    int n1, n2;

    if (!str || !str[0]) {
        return -1;
    }
    if (!str[1]) {
        return str[0];
    }

    if (str[0] == '0' && str[1] == 'x' && strlen(str) == 4) {
        n1 = str[2];
        if (n1 >= '0' && n1 <= '9') {
            n1 -= '0';
        } else if (n1 >= 'a' && n1 <= 'f') {
            n1 = n1 - 'a' + 10;
        } else {
            n1 = 0;
        }

        n2 = str[3];
        if (n2 >= '0' && n2 <= '9') {
            n2 -= '0';
        } else if (n2 >= 'a' && n2 <= 'f') {
            n2 = n2 - 'a' + 10;
        } else {
            n2 = 0;
        }

        return n1 * 16 + n2;
    }

    for (kn = keynames; kn->name; kn++) {
        if (!Q_stricmp(str, kn->name)) {
            return kn->keynum;
        }
    }

    return -1;
}

void Key_SetBinding(int localNum, int keynum, int binding) {
    qkey_t *key;

    if (keynum == -1) {
        return;
    }
    key = &cls.locals[localNum].keys[keynum];
    key->binding = binding;
    key->func = keyBindingFuncs[binding];
}

int Key_GetBinding(int localNum, int keynum) {
    if (keynum == -1) {
        return 0;
    }
    return cls.locals[localNum].keys[keynum].binding;
}

void CL_KeyEvent(int controller, int key, int down);

void Key_ClearStates(void) {
    int i, k;
    localClient_t *lc;

    for (lc = cls.locals, i = 0; i < 4; i++, lc++) {
        for (k = 0; k < MAX_KEYS; k++) {
            if (lc->keys[k].down) {
                /* Original bug: i is a local player, but CL_KeyEvent takes a controller. */
                CL_KeyEvent(i, k, qfalse);
            }
        }
        lc->anykeydown = 0;
        lc->capslock = 0;
        lc->numlock = 0;
        lc->in_left = 0;
        lc->in_right = 0;
        lc->in_forward = 0;
        lc->in_back = 0;
        lc->in_lookup = 0;
        lc->in_lookdown = 0;
        lc->in_moveleft = 0;
        lc->in_moveright = 0;
        lc->in_strafe = 0;
        lc->in_speed = 0;
        lc->in_up = 0;
        lc->in_down = 0;
        lc->in_attack = 0;
        lc->in_use = 0;
        lc->joyx = 0;
        lc->joyy = 0;
    }
}

void Key_SetLocalNum(int controller, int localNum) {
    cls.localMap[controller] = localNum;
}

void CL_KeyEvent(int controller, int key, int down) {
    int localNum;
    localClient_t *lc;
    int shift;
    int ch;
    void (*func)(int localNum, int down);
    char unused[128];

    if (cls.demoplaying && down && cls.locals[0].state == CA_ACTIVE) {
        CL_DemoCompleted();
        return;
    }

    localNum = cls.localMap[controller];
    if (localNum < 0) {
        return;
    }
    lc = &cls.locals[localNum];

    if (down) {
        if (key >= 198 && key <= 203) {
            if (cls.keyCatchers) {
                if (down < 63 || lc->keys[key].down) {
                    return;
                }
            } else if (key == 202 || key == 203) {
                down *= lc->triggerSens->value;
            } else if (key == 200 || key == 201) {
                down *= lc->lrSens->value;
            } else if (key == 198) {
                down *= lc->trigger198Sens->value;
            } else {
                down *= lc->trigger199Sens->value;
            }
        }

        if (!lc->keys[key].down) {
            lc->anykeydown++;
        }
        lc->keys[key].down = down;

        if (key == K_CAPSLOCK) {
            lc->capslock ^= 1;
        } else if (key == K_KP_NUMLOCK) {
            lc->numlock ^= 1;
        }

        if (key == '`' || key == 160) {
            Con_ToggleConsole_f(localNum);
            return;
        }
    } else {
        lc->keys[key].down = 0;
        lc->anykeydown--;
        if (lc->anykeydown < 0) {
            lc->anykeydown = 0;
        }
        if (lc->state != CA_ACTIVE) {
            return;
        }
        func = lc->keys[key].func;
        if (func) {
            func(localNum, 0);
        }
        return;
    }

    if (cls.keyCatchers) {
        if (key >= 33 && key <= 126) {
            if (key >= 'a' && key <= 'z') {
                shift = (lc->keys[K_SHIFT].down > 0) ^
                        lc->capslock;
            } else {
                shift = lc->keys[K_SHIFT].down > 0;
            }
            ch = shiftKeys[key - 33][shift];
        } else if (key > 164 && key < 182) {
            ch = numpadKeys[key - 165][lc->numlock];
        } else {
            ch = key;
        }

        if (cls.keyCatchers & KEYCATCH_CONSOLE) {
            Console_Key(localNum, ch);
        } else if (cls.keyCatchers & KEYCATCH_UI) {
            UI_KeyEvent(localNum, ch, key);
        } else if (cls.keyCatchers & KEYCATCH_MESSAGE) {
            Message_Key(localNum, ch);
        }
    } else if (lc->state == CA_ACTIVE) {
        if (key == K_ESCAPE || key == K_DC_START) {
            if (Cbuf_IsEmpty()) {
                cls.activeLocal = localNum;
                UI_SetActiveMenu(2, 1 << localNum);
            }
        } else {
            func = lc->keys[key].func;
            if (func) {
                func(localNum, down);
            }
        }
    }
}

void CL_JoystickEvent(int controller, int dx, int dy) {
    int localNum;
    localClient_t *lc;

    localNum = cls.localMap[controller];
    if (localNum < 0) {
        return;
    }
    lc = &cls.locals[localNum];

    if (!cls.keyCatchers) {
        lc->joyx += dx;
        lc->joyy += dy;
    } else {
        lc->menux += dx;
        lc->menuy += dy;

        if (lc->menux > 60) {
            CL_KeyEvent(controller, 211, 255);
            CL_KeyEvent(controller, 211, 0);
            lc->menux = 0;
        } else if (lc->menux < -60) {
            CL_KeyEvent(controller, 210, 255);
            CL_KeyEvent(controller, 210, 0);
            lc->menux = 0;
        }

        if (lc->menuy > 60) {
            CL_KeyEvent(controller, 209, 255);
            CL_KeyEvent(controller, 209, 0);
            lc->menuy = 0;
        } else if (lc->menuy < -60) {
            CL_KeyEvent(controller, 208, 255);
            CL_KeyEvent(controller, 208, 0);
            lc->menuy = 0;
        }
    }
}
