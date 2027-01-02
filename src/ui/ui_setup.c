/* DC setup hub: a carousel of five icons (player, controls, sound, VMU, exit). */
#define NULL ((void *)0)

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *item, int key);
    int unknown24;
    void (*draw)(void *item, int focus);
} item_t;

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
    int (*key)(void *m, int key);
    int unknown24;
    int cursor;
    int unknown32[2];
    int depth;
} menu_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int width;
    int height;
    int *shader;
} icon_t;

typedef struct {
    int unknown0;
} font_t;

typedef struct {
    char pad0[156];
    int frametime;
    int realtime;
} clientStatic_t;

extern clientStatic_t cls;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_back_layer02;
extern int uiShader_back_layer03;
extern int uiShader_setup_control;
extern int uiShader_setup_player;
extern int uiShader_setup_speaker;
extern int uiShader_setup_exit;
extern int uiShader_setup_vmu;
extern int uiShader_setup_arrow_left;
extern int uiShader_setup_arrow_right;
extern font_t fontProp_81x60;

double sin(double x);
double cos(double x);
char *va(char *format, ...);
void PlayerSetup_Open(int player, int a);
void Controls_Open(int player);
void SoundMenu_Open(void);
void Vmu_OpenPorts(int player, int a);
void UI2_PopMenu(int a, int b);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
int UI2_LerpColor(int from, int to, float frac);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_DrawWeaponBackdrop(void);
void UI2_DrawTitle(char *title);
void UI2_DrawBracketFrame(int a, int b, int c, int d, int e, int f, char *text);
void UI2_DrawMenu(menu_t *m);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_PushMenu(menu_t *m, int a);

static shaderinfo_t setupShaders[12];
static item_t setupPlayerItem;
static item_t setupControlsItem;
static item_t setupSoundItem;
static item_t setupVmuItem;
static item_t setupExitItem;
static helpbox_t setupHelpBox;
static menu_t setupRootMenu;
static char *setupLabels[5];
static char *setupHelpText[5];
static icon_t setupIcons[5];
static int setupDrawOrder[5];

static int setupTeam;
static float setupRotation;
static int setupPlayer;

static int Setup_ItemKey(item_t *item, int key)
{
    int next;
    char *help;

    if (setupRotation) {
        return -1;
    }
    next = -1;
    help = NULL;
    switch (item->id) {
    case 100:
        if (key == 103) {
            help = setupHelpText[4];
            next = 104;
        } else if (key == 104) {
            help = setupHelpText[1];
            next = 101;
        } else if (key == 100) {
            PlayerSetup_Open(setupPlayer, setupTeam);
        }
        break;
    case 101:
        if (key == 103) {
            help = setupHelpText[0];
            next = 100;
        } else if (key == 104) {
            help = setupHelpText[2];
            next = 102;
        } else if (key == 100) {
            Controls_Open(setupPlayer);
        }
        break;
    case 102:
        if (key == 103) {
            help = setupHelpText[1];
            next = 101;
        } else if (key == 104) {
            help = setupHelpText[3];
            next = 103;
        } else if (key == 100) {
            SoundMenu_Open();
        }
        break;
    case 103:
        if (key == 103) {
            help = setupHelpText[2];
            next = 102;
        } else if (key == 104) {
            help = setupHelpText[4];
            next = 104;
        } else if (key == 100) {
            Vmu_OpenPorts(setupPlayer, 49);
        }
        break;
    case 104:
        if (key == 103) {
            help = setupHelpText[3];
            next = 103;
        } else if (key == 104) {
            help = setupHelpText[0];
            next = 100;
        } else if (key == 100) {
            UI2_PopMenu(0, -1);
        }
        break;
    }
    if (key == 103) {
        setupRotation = 1.2566358447f;
    } else if (key == 104) {
        setupRotation = -1.2566358447f;
    }
    if (help) {
        setupHelpBox.text = help;
        UI2_InitHelpBox(&setupHelpBox);
    }
    return next;
}

static void Setup_Draw(void)
{
    float fx;
    float a;
    int color;
    float w;
    float h;
    int *p;
    float scale;
    float y;
    int i;
    float base;
    float x;
    float fy;
    float c;
    float z;

    UI2_DrawWeaponBackdrop();
    UI2_DrawBracketFrame(85, 95, 89, 290, 470, 90, "SETUP");
    UI2_DrawTitle(va("PLAYER %d", setupPlayer + 1));
    if (setupRotation > 0) {
        setupRotation -= cls.frametime * 0.003f;
        if (setupRotation < 0) {
            setupRotation = 0;
        }
    } else if (setupRotation < 0) {
        setupRotation += cls.frametime * 0.003f;
        if (setupRotation > 0) {
            setupRotation = 0;
        }
    }
    base = setupRootMenu.cursor * 72 * 0.0174532765f + setupRotation + 1.5707949995f;
    for (p = setupDrawOrder; p < &setupDrawOrder[5]; p++) {
        i = (setupRootMenu.cursor + *p) % 5;
        a = i * 72 * 0.0174532765f - base;
        c = cos(a) * 200;
        z = sin(a) * 200 + 500;
        w = setupIcons[i].width;
        h = setupIcons[i].height;
        scale = 1.0f / z;
        fx = scale * (c - w / 2);
        fy = h / 2 * scale;
        h = h * scale;
        w = w * scale;
        h *= 320;
        w = w * 320;
        x = 320 + 320 * fx;
        y = 220 - fy * 240;
        color = UI2_LerpColor(0, -1, scale * 270);
        UI2_DrawPic(x, y, w, h, color, *setupIcons[i].shader);
    }
    if (!setupRotation) {
        c = sin(cls.realtime * 0.0133333331f) * 0.15f + 0.85f;
        color = UI2_LerpColor(0, 0xff770070, c);
        UI2_DrawPic(201, 186, 38, 107, color, uiShader_setup_arrow_left);
        UI2_DrawPic(401, 186, 38, 107, color, uiShader_setup_arrow_right);
        UI2_DrawString(320, 350, &fontProp_81x60, 0xff7700ff, 24, setupLabels[setupRootMenu.cursor]);
    }
    UI2_DrawMenu(&setupRootMenu);
}

static void Setup_Activate(void)
{
    UI2_InitHelpBox(&setupHelpBox);
    setupRotation = 0;
}

static shaderinfo_t setupShaders[12] = {
    { &uiShader_back_layer02, "ui/back_layer02" },
    { &uiShader_back_layer03, "ui/back_layer03" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_setup_control, "ui/setup/control" },
    { &uiShader_setup_player, "ui/setup/player" },
    { &uiShader_setup_speaker, "ui/setup/speaker" },
    { &uiShader_setup_exit, "ui/setup/exit" },
    { &uiShader_setup_vmu, "ui/setup/vmu" },
    { &uiShader_setup_arrow_left, "ui/setup/arrow_left" },
    { &uiShader_setup_arrow_right, "ui/setup/arrow_right" },
    { NULL, NULL }
};

static item_t setupPlayerItem = { 105, 100, 0, 0, 0, (int (*)(void *, int))Setup_ItemKey, 0, NULL };
static item_t setupControlsItem = { 105, 101, 0, 0, 0, (int (*)(void *, int))Setup_ItemKey, 0, NULL };
static item_t setupSoundItem = { 105, 102, 0, 0, 0, (int (*)(void *, int))Setup_ItemKey, 0, NULL };
static item_t setupVmuItem = { 105, 103, 0, 0, 0, (int (*)(void *, int))Setup_ItemKey, 0, NULL };
static item_t setupExitItem = { 105, 104, 0, 0, 0, (int (*)(void *, int))Setup_ItemKey, 0, NULL };
static helpbox_t setupHelpBox = { 102, 105, 0, 415, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *setupRootItems[] = { &setupPlayerItem, &setupControlsItem, &setupSoundItem, &setupVmuItem,
    &setupExitItem, &setupHelpBox, NULL };
static menu_t setupRootMenu = { 1, 6, setupRootItems, Setup_Activate, Setup_Draw, 0, 0, 0, { 0, 0 }, 0 };
static char *setupLabels[5] = { "PLAYER", "CONTROLS", "SOUND", "VMU", "EXIT" };
static char *setupHelpText[5] = {
    "^/PRESS ^1\023^/ OR ENTER TO SETUP YOUR CHARACTER'S ATTRIBUTES. ",
    "^/PRESS ^1\023^/ OR ENTER TO CUSTOMIZE YOUR CONTROLLER AND KEYBOARD SETTINGS. ",
    "^/PRESS ^1\023^/ OR ENTER TO SET THE AUDIO VOLUMES. ",
    "^/PRESS ^1\023^/ OR ENTER TO SAVE OR LOAD YOUR SETTINGS. ",
    "^/PRESS ^1\023^/ OR ENTER TO EXIT THE SETUP MENU. "
};
static icon_t setupIcons[5] = {
    { 87, 178, &uiShader_setup_player },
    { 135, 142, &uiShader_setup_control },
    { 125, 153, &uiShader_setup_speaker },
    { 125, 140, &uiShader_setup_vmu },
    { 154, 143, &uiShader_setup_exit }
};
static int setupDrawOrder[5] = { 2, 3, 1, 4, 0 };

void Setup_Open(int player, int a)
{
    setupPlayer = player;
    setupTeam = a;
    UI2_RegisterShaders(setupShaders);
    setupHelpBox.text = setupHelpText[0];
    UI2_PushMenu(&setupRootMenu, 0);
}
