/* ui_sound.c; the DC sound setup menu (music and effects volume, stereo), not the 1.17 one. In game it slides
   in over the pause screen and adds the CD track slider. */
#ifdef __GNUC__
/* Host build only: initializers here omit trailing zero fields. */
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
#define NULL ((void *)0)

typedef struct {
    char pad[32];
    int integer;
} cvar_t;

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
    item_t generic;
    int width;
    int unknown36;
    float maxvalue;
    float step;
    float curvalue;
} slider_t;

typedef struct {
    item_t generic;
    int curvalue;
} radio_t;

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
    int unknown0;
} font_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    char pad[0x17c];
    int track;
} cgs_t;

extern cvar_t *cl_paused;
extern clientStatic_t cls;
extern cgs_t cgs;
extern int uiShader_white;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_back_layer02;
extern int uiShader_back_layer03;
extern int uiShader_setup_bar;
extern int uiShader_setup_thumb;
extern menu_t *menuStack[];
extern font_t fontProp_67x50;
extern font_t fontFixed_200x200;

void Cvar_SetValue(const char *name, float value);
float Cvar_VariableValue(const char *name);
char *va(char *format, ...);
void DC_SetVolumes(float volume, float music, int stereo);
int DC_GetCDTrack(void);
void DC_QueueCDTrack(int track);
void UI2_PopMenu(int a, int b);
void ListMenu_Pop(void);
void ListMenu_Push(int a);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
int UI2_LerpColor(int from, int to, float frac);
void UI2_DrawTextButton(int x, int y, int size, int color, int focus, char *text);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_DrawHelpBox(helpbox_t *box);
void UI2_DrawWeaponBackdrop(void);
void UI2_DrawTitle(char *title);
void UI2_DrawBracketFrame(int a, int b, int c, int d, int e, int f, char *text);
void UI2_DrawMenu(menu_t *m);
void UI2_DrawPopupFrame(int x, int y, int w, int h, char *text);
int UI2_DefaultKey(menu_t *m, void *item, int key);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_PushMenu(menu_t *m, int a);
void UI2_SetCursorToId(menu_t *m, int id);

static slider_t soundTrackSlider;
static slider_t soundMusicSlider;
static slider_t soundEffectsSlider;
static radio_t soundStereoRadio;
static item_t soundDoneItem;
static helpbox_t soundHelpBox;
static menu_t soundMenu;
static char *soundHelpText[4];

static int soundMenuSlideTime;
static int soundMenuSlideX;

static void SoundMenu_Apply(void)
{
    Cvar_SetValue("s_musicvolume", soundMusicSlider.curvalue);
    Cvar_SetValue("s_volume", soundEffectsSlider.curvalue);
    Cvar_SetValue("s_stereo", soundStereoRadio.curvalue);
    DC_SetVolumes(soundEffectsSlider.curvalue, soundMusicSlider.curvalue, soundStereoRadio.curvalue);
}

static void SoundMenu_Close(void)
{
    int t;

    if (!cl_paused->integer) {
        UI2_PopMenu(0, -1);
        return;
    }
    t = DC_GetCDTrack();
    if (t != (int)soundTrackSlider.curvalue) {
        cgs.track = soundTrackSlider.curvalue + 1;
        DC_QueueCDTrack(soundTrackSlider.curvalue);
    }
    ListMenu_Pop();
    soundMenuSlideTime = -cls.realtime;
}

static void SoundMenu_DrawSlider(slider_t *s, int focus)
{
    char *text;
    int color;
    int style;
    int x;
    int y;
    float frac;

    if (s->generic.id == 101) {
        text = "MUSIC";
    } else if (s->generic.id == 102) {
        text = "EFFECTS";
    } else {
        if (!cl_paused->integer) {
            return;
        }
        if (!s->curvalue) {
            text = "TRACK --";
        } else {
            text = va("TRACK %d", (int)s->curvalue);
        }
    }
    if (focus) {
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 0x707070ff;
        style = 8;
    }
    UI2_DrawString(soundMenuSlideX + 320, s->generic.y - 20, &fontProp_67x50, color, style, text);

    x = s->generic.x + soundMenuSlideX;
    y = s->generic.y;
    frac = s->curvalue / s->maxvalue;

    if (s->generic.id != 100) {
        color = UI2_LerpColor(0xff000020, 0x00ff0070, frac);
    } else {
        color = 0xff30;
    }
    UI2_DrawPic(x + 10, y + 4, 225, 12, color, uiShader_white);
    UI2_DrawPic(x, y, 245, 21, -1, uiShader_setup_bar);
    UI2_DrawPic(x + 21 + frac * 195, y - 2, 9, 25, -1, uiShader_setup_thumb);
}

static void SoundMenu_DrawStereo(void *item, int focus)
{
    int color;
    int style;

    (void)item;
    if (focus) {
        color = 0xff7700ff;
        style = 18;
    } else {
        color = 0x707070ff;
        style = 2;
    }
    if (soundStereoRadio.curvalue) {
        UI2_DrawString(soundMenuSlideX + 246, soundStereoRadio.generic.y, &fontProp_67x50, color, style, "STEREO");
        UI2_DrawString(soundMenuSlideX + 211, soundStereoRadio.generic.y - 10, &fontFixed_200x200, color, style,
            "\016     \015");
    } else {
        UI2_DrawString(soundMenuSlideX + 270, soundStereoRadio.generic.y, &fontProp_67x50, color, style, "MONO");
        UI2_DrawString(soundMenuSlideX + 235, soundStereoRadio.generic.y - 10, &fontFixed_200x200, color, style,
            "\016    ");
    }
}

static void SoundMenu_DrawDone(void *item, int focus)
{
    (void)item;
    UI2_DrawTextButton(soundDoneItem.x + soundMenuSlideX, soundDoneItem.y, 6, 0x202020ff, focus, " DONE ");
}

static int SoundMenu_ItemKey(item_t *item, int key)
{
    int next;
    char *help;

    next = -1;
    help = NULL;
    switch (item->id) {
    case 100:
        if (key == 101) {
            next = 104;
        } else if (key == 102) {
            next = 101;
        }
        break;
    case 101:
        if (key == 101) {
            if (!cl_paused->integer) {
                help = soundHelpText[3];
                next = 104;
            } else {
                next = 100;
            }
        } else if (key == 102) {
            help = soundHelpText[1];
            next = 102;
        } else if (key == 100) {
            SoundMenu_Apply();
        }
        break;
    case 102:
        if (key == 101) {
            help = soundHelpText[0];
            next = 101;
        } else if (key == 102) {
            help = soundHelpText[2];
            next = 103;
        } else if (key == 100) {
            SoundMenu_Apply();
        }
        break;
    case 103:
        if (key == 101) {
            help = soundHelpText[1];
            next = 102;
        } else if (key == 102) {
            help = soundHelpText[3];
            next = 104;
        } else if (key == 100) {
            SoundMenu_Apply();
        }
        break;
    case 104:
        if (key == 101) {
            help = soundHelpText[2];
            next = 103;
        } else if (key == 102) {
            if (!cl_paused->integer) {
                help = soundHelpText[0];
                next = 101;
            } else {
                next = 100;
            }
        } else if (key == 100) {
            SoundMenu_Close();
        }
        break;
    }
    if (help) {
        soundHelpBox.text = help;
        UI2_InitHelpBox(&soundHelpBox);
    }
    return next;
}

static void SoundMenu_Draw(void)
{
    float t;

    if (!cl_paused->integer) {
        UI2_DrawWeaponBackdrop();
        UI2_DrawTitle("SETUP");
        UI2_DrawBracketFrame(85, 100, 89, 280, 470, 90, "SOUND");
        UI2_DrawMenu(&soundMenu);
        UI2_DrawHelpBox(&soundHelpBox);
    } else {
        menuStack[soundMenu.depth - 1]->draw();
        if (soundMenuSlideTime > 0) {
            t = (cls.realtime - soundMenuSlideTime) * 0.003f;
            if (t > 1.0f) {
                t = 1.0f;
                soundMenuSlideTime = 0;
            }
        } else if (soundMenuSlideTime < 0) {
            t = 1 - (cls.realtime + soundMenuSlideTime) * 0.003f;
            if (t < 0) {
                soundMenuSlideTime = 0;
                UI2_PopMenu(1, -1);
                return;
            }
        } else {
            t = 1.0f;
        }
        soundMenuSlideX = 485 - t * 485;
        UI2_DrawPopupFrame(soundMenuSlideX + 155, 110, 330, 260, "SOUND");
        UI2_DrawMenu(&soundMenu);
    }
}

static int SoundMenu_Key(void *item, int key)
{
    if (soundMenuSlideTime) {
        return 0;
    }
    switch (key) {
    case 204:
        if (!cl_paused->integer) {
            break;
        }
        /* fall through */
    case 207:
    case 192:
    case 27:
        SoundMenu_Close();
        return 0;
    }
    return UI2_DefaultKey(&soundMenu, item, key);
}

static shaderinfo_t soundMenuShaders[] = {
    { &uiShader_back_layer02, "ui/back_layer02" },
    { &uiShader_back_layer03, "ui/back_layer03" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_setup_bar, "ui/setup/bar" },
    { &uiShader_setup_thumb, "ui/setup/thumb" },
    { NULL, NULL }
};

static slider_t soundTrackSlider = { { 106, 100, 197, 0, 0, (int (*)(void *, int))SoundMenu_ItemKey, 0,
    (void (*)(void *, int))SoundMenu_DrawSlider }, 245, 0, 14.0f, 1.0f, 0 };
static slider_t soundMusicSlider = { { 106, 101, 197, 0, 0, (int (*)(void *, int))SoundMenu_ItemKey, 0,
    (void (*)(void *, int))SoundMenu_DrawSlider }, 245, 0, 1.0f, 0.05f, 0 };
static slider_t soundEffectsSlider = { { 106, 102, 197, 0, 0, (int (*)(void *, int))SoundMenu_ItemKey, 0,
    (void (*)(void *, int))SoundMenu_DrawSlider }, 245, 0, 1.0f, 0.05f, 0 };
static radio_t soundStereoRadio = { { 107, 103, 0, 0, 0, (int (*)(void *, int))SoundMenu_ItemKey, 0,
    SoundMenu_DrawStereo }, 0 };
static item_t soundDoneItem = { 105, 104, 320, 0, 0, (int (*)(void *, int))SoundMenu_ItemKey, 0, SoundMenu_DrawDone };
static helpbox_t soundHelpBox = { 102, 105, 0, 415, 16, { 0, 0, 0 }, NULL, 0, 26 };
static void *soundMenuItems[] = { &soundTrackSlider, &soundMusicSlider, &soundEffectsSlider, &soundStereoRadio,
    &soundDoneItem };
static menu_t soundMenu = { 1, 5, soundMenuItems, 0, SoundMenu_Draw, SoundMenu_Key };
static char *soundHelpText[4] = {
    "^/USE \002\003 TO ADJUST THE MUSIC VOLUME. ",
    "^/USE \002\003 TO ADJUST THE SOUND EFFECTS VOLUME. ",
    "^/USE \002\003 TO SET THE DESIRED AUDIO MODE. ",
    "^/PRESS ^1\023^/ OR ENTER TO RETURN TO THE PREVIOUS MENU. "
};

void SoundMenu_Open(void)
{
    int id;

    soundHelpBox.text = soundHelpText[0];
    UI2_InitHelpBox(&soundHelpBox);
    soundMusicSlider.curvalue = Cvar_VariableValue("s_musicvolume");
    soundEffectsSlider.curvalue = Cvar_VariableValue("s_volume");
    soundStereoRadio.curvalue = Cvar_VariableValue("s_stereo");
    soundTrackSlider.curvalue = DC_GetCDTrack();
    if (!cl_paused->integer) {
        UI2_RegisterShaders(soundMenuShaders);
        soundMenuSlideTime = 0;
        soundMenuSlideX = 0;
        soundMusicSlider.generic.y = 170;
        soundEffectsSlider.generic.y = 235;
        soundStereoRadio.generic.y = 295;
        soundDoneItem.y = 340;
    } else {
        soundTrackSlider.generic.y = 150;
        soundMusicSlider.generic.y = 205;
        soundEffectsSlider.generic.y = 260;
        soundStereoRadio.generic.y = 310;
        soundDoneItem.y = 355;
        ListMenu_Push(0);
        soundMenuSlideTime = cls.realtime;
    }
    UI2_PushMenu(&soundMenu, 0);
    if (!cl_paused->integer) {
        id = 101;
    } else {
        id = 100;
    }
    UI2_SetCursorToId(&soundMenu, id);
}
