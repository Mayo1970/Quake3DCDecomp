/* DC-only CENTER DISPLAY screen: the arrows move the picture offset, and START fades the screen out and exits. */
/* `clear` is a local, not a literal 0, because the disc's code holds it in a register for the gradient calls. */
#define NULL ((void *)0)

typedef int sfxHandle_t;
typedef int qhandle_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    int pad0[3];
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(int down, int key);
    int pad1[4];
    int depth;
} menu_t;

typedef struct {
    int pad[10];
} font_t;

extern clientStatic_t cls;
extern int displayCenterX;
extern int displayCenterY;
extern int centerFadeTime;
extern qhandle_t uiShader_white;
extern menu_t *menuStack[];
extern sfxHandle_t uiSound_move;
extern font_t fontProp_80x80;
extern font_t fontProp_60x60;
extern font_t fontFixed_300x300;

void UI2_DrawString(int x, int y, font_t *font, int color, int style, const char *str);
void UI2_DrawPic(int x, int y, int w, int h, int color, qhandle_t shader);
void UI2_DrawPicGradientH(int x, int y, int w, int h, int color1, int color2, qhandle_t shader);
void UI2_DrawPicGradientV(int x, int y, int w, int h, int color1, int color2, qhandle_t shader);
void UI2_PushMenu(menu_t *menu, int flags);
void UI2_PopMenu(int a, int b);
void ListMenu_Pop(void);
void DC_SetDisplayCenter(int x, int y);
void ListMenu_Push(int a);

static void UI_CenterDisplay_Draw(void);
static int UI_CenterDisplay_Key(int down, int key);

static menu_t centerMenu = {
    {0, 0, 0}, NULL, UI_CenterDisplay_Draw, UI_CenterDisplay_Key, {0}, 0
};

static void UI_CenterDisplay_Draw(void)
{
    float alpha;
    int color;
    int clear;

    menuStack[centerMenu.depth - 1]->draw();
    clear = 0;

    if (centerFadeTime > 0) {
        alpha = (cls.realtime - centerFadeTime) * 0.006f;
        if (alpha > 1) {
            alpha = 1;
            centerFadeTime = clear;
        }
    } else if (centerFadeTime < 0) {
        alpha = 1 - (cls.realtime + centerFadeTime) * 0.006f;
        if (alpha < 0) {
            ListMenu_Pop();
            UI2_PopMenu(1, -1);
            return;
        }
    } else {
        alpha = 1;
    }

    UI2_DrawPic(0, 0, 640, 480, (int)(alpha * 192) | 0x10101800, uiShader_white);

    color = (int)(alpha * 255) | 0x66ff00;
    UI2_DrawString(320, 214, &fontProp_80x80, color, 8, "CENTER DISPLAY");
    UI2_DrawString(320, 245, &fontProp_60x60, color, 8, "PRESS START TO EXIT");

    UI2_DrawPicGradientH(160, 32, 160, 2, clear, 0xc0c0c0ff, uiShader_white);
    UI2_DrawPicGradientH(320, 32, 160, 2, 0xc0c0c0ff, clear, uiShader_white);
    UI2_DrawPicGradientH(160, 446, 160, 2, clear, 0xc0c0c0ff, uiShader_white);
    UI2_DrawPicGradientH(320, 446, 160, 2, 0xc0c0c0ff, clear, uiShader_white);
    UI2_DrawPicGradientV(32, 120, 2, 120, clear, 0xc0c0c0ff, uiShader_white);
    UI2_DrawPicGradientV(32, 240, 2, 120, 0xc0c0c0ff, clear, uiShader_white);
    UI2_DrawPicGradientV(606, 120, 2, 120, clear, 0xc0c0c0ff, uiShader_white);
    UI2_DrawPicGradientV(606, 240, 2, 120, 0xc0c0c0ff, clear, uiShader_white);

    color = (int)(alpha * 255) | 0xff770000;
    UI2_DrawString(32, 213, &fontFixed_300x300, color, 18, "\x02");
    UI2_DrawString(608, 213, &fontFixed_300x300, color, 20, "\x03");
    UI2_DrawString(320, 28, &fontFixed_300x300, color, 24, "\x0b");
    UI2_DrawString(320, 406, &fontFixed_300x300, color, 24, "\x0c");
}

static int UI_CenterDisplay_Key(int down, int key)
{
    int sound;

    (void)down;
    sound = 0;

    switch (key) {
    case 208:
    case 200:
    case 183:
    case 166:
    case 131:
    case 212:
        if (displayCenterY > -32) {
            displayCenterY--;
            if (displayCenterY < -32) {
                displayCenterY = -32;
            }
            DC_SetDisplayCenter(displayCenterX, displayCenterY);
            sound = uiSound_move;
        }
        break;
    case 209:
    case 201:
    case 184:
    case 172:
    case 132:
    case 213:
        if (displayCenterY < 32) {
            displayCenterY++;
            if (displayCenterY > 32) {
                displayCenterY = 32;
            }
            DC_SetDisplayCenter(displayCenterX, displayCenterY);
            sound = uiSound_move;
        }
        break;
    case 210:
    case 202:
    case 185:
    case 168:
    case 133:
        if (displayCenterX > -32) {
            displayCenterX--;
            if (displayCenterX < -32) {
                displayCenterX = -32;
            }
            DC_SetDisplayCenter(displayCenterX, displayCenterY);
            sound = uiSound_move;
        }
        break;
    case 211:
    case 203:
    case 186:
    case 170:
    case 134:
        if (displayCenterX < 32) {
            displayCenterX++;
            if (displayCenterX > 32) {
                displayCenterX = 32;
            }
            DC_SetDisplayCenter(displayCenterX, displayCenterY);
            sound = uiSound_move;
        }
        break;
    case 205:
    case 207:
    case 204:
    case 191:
    case 192:
    case 27:
    case 13:
        if (!centerFadeTime) {
            centerFadeTime = -cls.realtime;
        }
        break;
    }
    return sound;
}

void CenterDisplay_Open(void)
{
    ListMenu_Push(0);
    UI2_PushMenu(&centerMenu, 0);
    centerFadeTime = cls.realtime;
}
