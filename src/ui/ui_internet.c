/* ui_internet.c; the DC internet account screen: dial-up and LAN settings, dial summary and save prompts. */
#define NULL ((void *)0)
#define strcmp _builtin_strcmp

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *item, int key);
    int (*key)(void *m, void *item, int down, int key);
    void (*draw)(void *item, int focus);
} item_t;

typedef struct {
    item_t item;
    int width;
    int height;
    int *shader;
    int *focusShader;
} button_t;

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
    int (*key)(void *item, int key);
    int unknown24;
    int cursor;
    int time;
    int unknown36;
    int depth;
} menu_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int unknown0[3];
    float scale;
    int unknown16[5];
    int height;
} font_t;

typedef struct {
    char *label;
    char *hint;
    int flags;
    font_t *font;
    int color;
    int color2;
    int maxchars;
    int width;
    int cursor;
    int scroll;
    int changed;
    int blink;
    short buffer[64];
} field_t;

typedef struct {
    char *label;
    int value;
} toggle_t;

typedef struct {
    int type;
    int id;
    void *data;
} entry_t;

typedef struct {
    char pad0[156];
    int frametime;
    int realtime;
} clientStatic_t;

typedef struct {
    char callwait[16];
    char outside[16];
    char longdist[32];
    char area[32];
    unsigned char pulse;
    unsigned char dialarea;
    char user[28];
    char pass[16];
    char phone[40];
    char unknown182[80];
    char dns1[16];
    char dns2[16];
    char lanuser[32];
    char lanpass[32];
    char landns1[16];
    char landns2[16];
    char ip[16];
    char mask[16];
    char gateway[16];
} dialinfo_t;

extern clientStatic_t cls;
extern int uiShader_white;
extern int uiSound_move;
extern font_t fontProp_59x44;
extern font_t fontProp_81x60;
extern font_t fontFixed_100x100;
extern font_t fontFixed_200x200;
extern int uiShader_seganet_center0;
extern int uiShader_seganet_center1;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_button3_left0;
extern int uiShader_button3_left1;
extern int uiShader_button3_right0;
extern int uiShader_button3_right1;
extern int uiShader_back_layer02;
extern int uiShader_back_layer03;
extern int uiShader_bracket1_layer;
extern int uiShader_bracket2_layer;
extern int uiShader_bracket1;
extern int uiShader_bracket2;

char *va(char *format, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
unsigned long strlen(const char *s);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, unsigned long n);
void *Com_Memcpy(void *dst, const void *src, int n);
int Q_FilterString(const char *in, int size, int flags, char *out);
int NET_ParseIP(const char *s, int *addr);
int NET_UsingLan(void);
int IMF_GetAccountStatus(int account);
int IMF_ReadConfig(int account, dialinfo_t *info);
int IMF_WriteConfig(int account, dialinfo_t *info);
void IMF_Init(void);
void IMF_Shutdown(void);
void SegaNet_Menu(void);
void MField_SetText(field_t *field, int a, char *text);
void MField_Draw(int x, int y, field_t *field, int cursor);
int MField_Key(field_t *field, int down, int key);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_DrawTitle(char *title);
void UI2_DrawMenu(menu_t *m);
void UI2_SetCursorToId(menu_t *m, int id);
int UI2_DefaultKey(menu_t *m, void *item, int key);
void UI2_DrawBracketBox(int x, int y, int w, int h, int a, int b);
void UI2_DrawBracketFrame(int a, int b, int c, int d, int e, int f, char *text);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
unsigned int UI2_LerpColor(unsigned int from, unsigned int to, float frac);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
void UI2_DrawPicGradientH(int x, int y, int w, int h, unsigned int color1, unsigned int color2, int shader);
void UI2_SetClipRect(int x, int y, int w, int h);
void UI2_ColorCharsToText(short *field, int a, int b, int c, char *out);
void Connect_Open(void);
void Confirm_Open(char *text1, char *text2, int mode, int arg, void (*action)(int id, int arg));
void UI2_DrawCharacterBackdrop(void);
double sin(double x);

dialinfo_t internetDialInfo;
int internetAccount;
static int internetListTop;
static int internetListCursor;
static int internetListScroll;
static int internetListCount;
static entry_t *internetListEntries;
static int internetLanMode;

static int Internet_AccountKey(void *m, void *item, int down, int key);
static void Internet_AccountDraw(item_t *item, int focus);
static int Internet_ListKey(void *m, void *item, int down, int key);
static void Internet_ListDraw(item_t *item, int focus);
static void Internet_ButtonDraw(button_t *b, int focus);
static int Internet_ItemCallback(item_t *item, int key);
static void Internet_Draw(void);
static int Internet_Key(void *item, int key);
static void Internet_Init(void);

static shaderinfo_t internetShaders[] = {
    { &uiShader_back_layer02, "ui/back_layer02" },
    { &uiShader_back_layer03, "ui/back_layer03" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_bracket1, "bracket1" },
    { &uiShader_bracket2, "bracket2" },
    { &uiShader_bracket1_layer, "ui/bracket1_layer" },
    { &uiShader_bracket2_layer, "ui/bracket2_layer" },
    { &uiShader_button3_left0, "button3_left0" },
    { &uiShader_button3_left1, "button3_left1" },
    { &uiShader_button3_right0, "button3_right0" },
    { &uiShader_button3_right1, "button3_right1" },
    { &uiShader_seganet_center0, "seganet_center0" },
    { &uiShader_seganet_center1, "seganet_center1" },
    { NULL, NULL }
};
static char *internetHelp[] = {
    "^/ENTER THE PHONE NUMBER INCLUDING AREA CODE OF YOUR INTERNET SERVICE PROVIDER TO BE DIALED. EXAMPLE: \"800-123-4567\". ",
    "^/ENTER THE USER NAME FOR YOUR INTERNET ACCOUNT. EXAMPLE: \"GAMER@SEGA.NET\". ",
    "^/ENTER THE PASSWORD FOR YOUR INTERNET ACCOUNT. ",
    "^/RETURN TO THE PREVIOUS MENU. ",
    "^/START CONNECTING TO THE INTERNET. ",
    "^/OPTIONAL: ENTER THE PRIMARY DNS FOR YOUR INTERNET ACCOUNT. IF IN DOUBT, USE \"0.0.0.0\". CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE SECONDARY DNS FOR YOUR INTERNET ACCOUNT. IF IN DOUBT, USE \"0.0.0.0\". CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/GET 50 FREE HOURS ONLINE FROM SEGANET.  THE GAMER'S ISP CHOICE. ",
    "^/USE \x02\x03 TO SELECT AN ALTERNATE DIAL-UP ACCOUNT. ",
    "^/OPTIONAL: ENTER THE CODES YOUR PHONE NEEDS TO GET AN OUTSIDE LINE. RESIDENTIAL PHONES DO NOT NEED THIS. EXAMPLE: \"9\". ",
    "^/OPTIONAL: ENTER THE CODES TO DISABLE CALL WAITING. IF YOU DO NOT HAVE CALL WAITING YOU DO NOT NEED THIS. EXAMPLE: \"*70\". ",
    "^/OPTIONAL: ENTER THE CODES FOR LONG DISTANCE CALLING. EXAMPLE: \"1\". ",
    "^/OPTIONAL: ENTER YOUR LOCAL AREA CODE. EXAMPLE: \"123\". ",
    "^/USE \x02\x03 TO TURN ON OR OFF. SET TO ON IF YOUR LOCAL AREA CODE YOU ENTERED SHOULD BE DIALED AS PART OF THE PHONE NUMBER. SOME AREAS REQUIRE AN AREA CODE FOR LOCAL CALLS. ",
    "^/USE \x02\x03 TO TURN ON OR OFF. SET TO ON IF YOUR PHONE LINE REQUIRES THE OLDER PULSE DIALING METHOD. ",
    "^/THIS IS THE DIALING STRING THE MODEM WILL USE TO CONNECT. ",
    "^/ENTER THE USER NAME FOR YOUR ACCOUNT IF USING PPP OVER ETHERNET. THIS NAME IS PROVIDED BY YOUR INTERNET PROVIDER (FOR THIS SUPPORTED PROTOCOL ONLY). CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/ENTER THE PASSWORD FOR YOUR ACCOUNT IF USING PPP OVER ETHERNET. THIS PASSWORD IS PROVIDED BY YOUR INTERNET PROVIDER (FOR THIS SUPPORTED PROTOCOL ONLY). CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE INTERNET ADDRESS OF YOUR DREAMCAST. IF IN DOUBT, USE \"0.0.0.0\". AN ADDRESS IS PROVIDED BY SOME INTERNET PROVIDERS OR AUTOMATICALLY ASSIGNED BY DHCP ON CONNECTION. CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE SUBNET MASK OF YOUR INTERNET ADDRESS. IF IN DOUBT, USE \"255.255.255.0\". THIS ADDRESS IS PROVIDED BY SOME INTERNET PROVIDERS. CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE ADDRESS TO A ROUTER ON YOUR NETWORK. IF IN DOUBT, USE \"0.0.0.0\". THIS ADDRESS IS PROVIDED BY SOME INTERNET PROVIDERS. CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE ADDRESS OF A PRIMARY NAME SERVER. IF IN DOUBT, USE \"0.0.0.0\". THIS ADDRESS IS PROVIDED BY SOME INTERNET PROVIDERS. CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE ADDRESS OF A SECONDARY NAME SERVER. IF IN DOUBT, USE \"0.0.0.0\". THIS ADDRESS IS PROVIDED BY SOME INTERNET PROVIDERS. CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
};
static field_t internetUserField = { "USER NAME:", "", 0x2, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t internetPassField = { "PASSWORD:", "", 0x40, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t internetIpField = { "IP ADDRESS:", "", 0x40002, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t internetMaskField = { "SUBNET MASK:", "", 0x40002, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 64, 26,
    0, 0, 0, 0, { 0 } };
static field_t internetGatewayField = { "GATEWAY:", "", 0x40002, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t internetDns1Field = { "PRIMARY DNS:", "", 0x40002, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 64, 26,
    0, 0, 0, 0, { 0 } };
static field_t internetDns2Field = { "SECONDARY DNS:", "", 0x40002, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 64,
    26, 0, 0, 0, 0, { 0 } };
static field_t internetOutsideField = { "OUTSIDE LINE PREFIX:", "", 0x20002, &fontFixed_100x100, 0x707070ff,
    0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t internetCallWaitField = { "CALL WAITING PREFIX:", "", 0x20002, &fontFixed_100x100, 0x707070ff,
    0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t internetLongDistField = { "LONG DISTANCE PREFIX:", "", 0x20002, &fontFixed_100x100, 0x707070ff,
    0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t internetAreaField = { "LOCAL AREA CODE:", "", 0x10002, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t internetPhoneField = { "PHONE NUMBER:", "", 0x2, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 64, 26, 0,
    0, 0, 0, { 0 } };
static toggle_t internetDialAreaToggle = { "DIAL LOCAL AREA CODE:", 0 };
static toggle_t internetPulseToggle = { "PULSE DIALING:", 0 };
static field_t internetSummaryField = { "SUMMARY DIAL: (READ-ONLY)", NULL, 0x802, &fontFixed_100x100, 0x707070ff,
    0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static entry_t internetDialEntries[] = {
    { 103, 1, &internetUserField },
    { 103, 2, &internetPassField },
    { 103, 5, &internetDns1Field },
    { 103, 6, &internetDns2Field },
    { 103, 9, &internetOutsideField },
    { 103, 10, &internetCallWaitField },
    { 103, 11, &internetLongDistField },
    { 103, 12, &internetAreaField },
    { 103, 0, &internetPhoneField },
    { 107, 13, &internetDialAreaToggle },
    { 107, 14, &internetPulseToggle },
    { 103, 15, &internetSummaryField },
};
static entry_t internetLanEntries[] = {
    { 103, 16, &internetUserField },
    { 103, 17, &internetPassField },
    { 103, 18, &internetIpField },
    { 103, 19, &internetMaskField },
    { 103, 20, &internetGatewayField },
    { 103, 21, &internetDns1Field },
    { 103, 22, &internetDns2Field },
};
static item_t internetAccountItem = { 105, 100, 0, 110, 0, (int (*)(void *, int))Internet_ItemCallback, Internet_AccountKey, (void (*)(void *, int))Internet_AccountDraw };
static item_t internetListItem = { 105, 101, 0, 155, 0, (int (*)(void *, int))Internet_ItemCallback, Internet_ListKey,
    (void (*)(void *, int))Internet_ListDraw };
static button_t internetBackButton = { { 104, 102, 75, 375, 1, (int (*)(void *, int))Internet_ItemCallback, NULL,
    (void (*)(void *, int))Internet_ButtonDraw }, 171, 72, &uiShader_button3_left0, &uiShader_button3_left1 };
static button_t internetSeganetButton = { { 104, 103, 210, 362, 1, (int (*)(void *, int))Internet_ItemCallback, NULL,
    (void (*)(void *, int))Internet_ButtonDraw }, 219, 94, &uiShader_seganet_center0, &uiShader_seganet_center1 };
static button_t internetConnectButton = { { 104, 104, 394, 375, 1, (int (*)(void *, int))Internet_ItemCallback, NULL,
    (void (*)(void *, int))Internet_ButtonDraw }, 171, 72, &uiShader_button3_right0, &uiShader_button3_right1 };
static helpbox_t internetHelpBox = { 102, 105, 0, 345, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *internetItems[] = { &internetAccountItem, &internetListItem, &internetBackButton, &internetSeganetButton,
    &internetConnectButton, &internetHelpBox };
static menu_t internetMenu = { 1, 6, internetItems, Internet_Init, Internet_Draw, Internet_Key, 0, 0, 0, 0, 0 };

void Internet_BuildDialSummary(void)
{
    char buf[64];
    char phone[64];
    char area[64];
    char *p;
    int left;
    int len;
    int areaLen;
    int phoneLen;

    buf[0] = 0;
    left = sizeof(buf);
    p = buf;
    if (internetOutsideField.buffer[0]) {
        UI2_ColorCharsToText(internetOutsideField.buffer, 64, 64, 0, p);
        len = strlen(p);
        if (len && p[len - 1] != ',') {
            p[len] = ',';
            p[len + 1] = 0;
            len++;
        }
        left -= len;
        p += len;
    }
    if (internetCallWaitField.buffer[0]) {
        UI2_ColorCharsToText(internetCallWaitField.buffer, left, left, 0, p);
        len = strlen(p);
        left -= len;
        p += len;
    }
    Q_FilterString(buf, 64, 2, buf);
    UI2_ColorCharsToText(internetAreaField.buffer, 64, 64, 0, area);
    UI2_ColorCharsToText(internetPhoneField.buffer, 64, 64, 0, phone);
    areaLen = Q_FilterString(area, 64, 3, area);
    phoneLen = Q_FilterString(phone, 64, 3, phone);
    if (phoneLen <= 7) {
        Com_sprintf(phone, 64, va("%s%s", area, phone));
        phoneLen = strlen(phone);
    }
    if (areaLen && !strncmp(area, phone, areaLen)) {
        if (phoneLen >= areaLen) {
            Q_strncpyz(phone, phone + areaLen, phoneLen - areaLen + 1);
        }
        if (internetDialAreaToggle.value) {
            Q_strncpyz(p, area, left);
            len = strlen(p);
            left -= len;
            p += len;
        }
    } else if (internetLongDistField.buffer[0]) {
        UI2_ColorCharsToText(internetLongDistField.buffer, left, left, 0, p);
        len = strlen(p);
        left -= len;
        p += len;
    }
    Q_strncpyz(p, phone, left);
    len = strlen(p);
    p += len;
    MField_SetText(&internetSummaryField, 0, buf);
}

void Internet_LoadAccount(int account)
{
    dialinfo_t info; /* unused, but the disc reserves its stack */

    (void)sizeof(info);
    IMF_ReadConfig(account, &internetDialInfo);
    if (!internetLanMode) {
        internetCallWaitField.maxchars = 16;
        MField_SetText(&internetCallWaitField, 0, internetDialInfo.callwait);
        internetOutsideField.maxchars = 16;
        MField_SetText(&internetOutsideField, 0, internetDialInfo.outside);
        internetLongDistField.maxchars = 32;
        MField_SetText(&internetLongDistField, 0, internetDialInfo.longdist);
        internetAreaField.maxchars = 32;
        MField_SetText(&internetAreaField, 0, internetDialInfo.area);
        internetPulseToggle.value = internetDialInfo.pulse;
        internetDialAreaToggle.value = internetDialInfo.dialarea;
        internetPhoneField.maxchars = 40;
        MField_SetText(&internetPhoneField, 0, internetDialInfo.phone);
        internetUserField.maxchars = 28;
        MField_SetText(&internetUserField, 0, internetDialInfo.user);
        internetPassField.maxchars = 16;
        MField_SetText(&internetPassField, 0, internetDialInfo.pass);
        internetDns1Field.maxchars = 16;
        MField_SetText(&internetDns1Field, 0, internetDialInfo.dns1);
        internetDns2Field.maxchars = 16;
        MField_SetText(&internetDns2Field, 0, internetDialInfo.dns2);
        Internet_BuildDialSummary();
    } else {
        internetUserField.maxchars = 32;
        MField_SetText(&internetUserField, 0, internetDialInfo.lanuser);
        internetPassField.maxchars = 32;
        MField_SetText(&internetPassField, 0, internetDialInfo.lanpass);
        internetIpField.maxchars = 16;
        MField_SetText(&internetIpField, 0, internetDialInfo.ip);
        internetMaskField.maxchars = 16;
        MField_SetText(&internetMaskField, 0, internetDialInfo.mask);
        internetGatewayField.maxchars = 16;
        MField_SetText(&internetGatewayField, 0, internetDialInfo.gateway);
        internetDns1Field.maxchars = 16;
        MField_SetText(&internetDns1Field, 0, internetDialInfo.landns1);
        internetDns2Field.maxchars = 16;
        MField_SetText(&internetDns2Field, 0, internetDialInfo.landns2);
    }
}

void Internet_SaveAccount(int account)
{
    IMF_WriteConfig(account, &internetDialInfo);
}

static int Internet_CollectChanges(void)
{
    dialinfo_t old;
    dialinfo_t info;
    char number[64];
    char area[4];
    char rest[8];
    char *text;
    int changed;
    int len;

    IMF_ReadConfig(internetAccount, &old);
    Com_Memcpy(&info, &old, sizeof(info));
    changed = 0;
    if (!internetLanMode) {
        if (internetCallWaitField.changed) {
            UI2_ColorCharsToText(internetCallWaitField.buffer, 16, 16, 0, info.callwait);
            if (strcmp(old.callwait, info.callwait)) {
                changed = 1;
            }
        }
        if (internetOutsideField.changed) {
            UI2_ColorCharsToText(internetOutsideField.buffer, 16, 16, 0, info.outside);
            if (strcmp(old.outside, info.outside)) {
                changed = 1;
            }
        }
        if (internetLongDistField.changed) {
            UI2_ColorCharsToText(internetLongDistField.buffer, 32, 32, 0, info.longdist);
            if (strcmp(old.longdist, info.longdist)) {
                changed = 1;
            }
        }
        if (internetAreaField.changed) {
            UI2_ColorCharsToText(internetAreaField.buffer, 32, 32, 0, info.area);
            if (strcmp(old.area, info.area)) {
                changed = 1;
            }
        }
        info.pulse = internetPulseToggle.value;
        if (old.pulse != info.pulse) {
            changed = 1;
        }
        info.dialarea = internetDialAreaToggle.value;
        if (old.dialarea != info.dialarea) {
            changed = 1;
        }
        if (internetPhoneField.changed) {
            UI2_ColorCharsToText(internetPhoneField.buffer, 40, 40, 0, info.phone);
            if (strcmp(old.phone, info.phone)) {
                changed = 1;
                Q_FilterString(info.phone, 64, 3, number);
                len = strlen(number);
                if (len == 10) {
                    Q_strncpyz(area, number, 4);
                    Q_strncpyz(rest, number + 3, 8);
                    text = va("(%s)%s", area, rest);
                } else if (len == 7 && strlen(info.area) == 3) {
                    text = va("(%s)%s", info.area, number);
                } else {
                    text = info.phone;
                }
                Q_strncpyz(info.phone, text, 40);
            }
        }
        if (internetUserField.changed) {
            UI2_ColorCharsToText(internetUserField.buffer, 28, 28, 0, info.user);
            if (strcmp(old.user, info.user)) {
                changed = 1;
            }
        }
        if (internetPassField.changed) {
            UI2_ColorCharsToText(internetPassField.buffer, 16, 16, 0, info.pass);
            if (strcmp(old.pass, info.pass)) {
                changed = 1;
            }
        }
        if (internetDns1Field.changed) {
            UI2_ColorCharsToText(internetDns1Field.buffer, 16, 16, 0, info.dns1);
            if (strcmp(old.dns1, info.dns1)) {
                changed = 1;
            }
        }
        if (internetDns2Field.changed) {
            UI2_ColorCharsToText(internetDns2Field.buffer, 16, 16, 0, info.dns2);
            if (strcmp(old.dns2, info.dns2)) {
                changed = 1;
            }
        }
    } else {
        if (internetUserField.changed) {
            UI2_ColorCharsToText(internetUserField.buffer, 32, 32, 0, info.lanuser);
            if (strcmp(old.lanuser, info.lanuser)) {
                changed = 1;
            }
        }
        if (internetPassField.changed) {
            UI2_ColorCharsToText(internetPassField.buffer, 32, 32, 0, info.lanpass);
            if (strcmp(old.lanpass, info.lanpass)) {
                changed = 1;
            }
        }
        if (internetIpField.changed) {
            UI2_ColorCharsToText(internetIpField.buffer, 16, 16, 0, info.ip);
            if (strcmp(old.ip, info.ip)) {
                changed = 1;
            }
        }
        if (internetMaskField.changed) {
            UI2_ColorCharsToText(internetMaskField.buffer, 16, 16, 0, info.mask);
            if (strcmp(old.mask, info.mask)) {
                changed = 1;
            }
        }
        if (internetGatewayField.changed) {
            UI2_ColorCharsToText(internetGatewayField.buffer, 16, 16, 0, info.gateway);
            if (strcmp(old.gateway, info.gateway)) {
                changed = 1;
            }
        }
        if (internetDns1Field.changed) {
            UI2_ColorCharsToText(internetDns1Field.buffer, 16, 16, 0, info.landns1);
            if (strcmp(old.landns1, info.landns1)) {
                changed = 1;
            }
        }
        if (internetDns2Field.changed) {
            UI2_ColorCharsToText(internetDns2Field.buffer, 16, 16, 0, info.landns2);
            if (strcmp(old.landns2, info.landns2)) {
                changed = 1;
            }
        }
    }
    if (changed) {
        Com_Memcpy(&internetDialInfo, &info, sizeof(info));
    } else {
        Com_Memcpy(&internetDialInfo, &old, sizeof(old));
    }
    return changed;
}

void Internet_ConfirmAction(int id, int arg)
{
    char *text;

    if (id == 103) {
        return;
    }
    if (arg < 0) {
        if (id == 101) {
            text = "SAVE CHANGES.";
            arg -= 10000;
        } else {
            text = "LOSE CHANGES.";
        }
        Confirm_Open(text, "ARE YOU SURE?", 1, -arg, Internet_ConfirmAction);
        return;
    }
    if (id == 100) {
        return;
    }
    if (id == 101 && arg > 10000) {
        Internet_SaveAccount(internetAccount);
        arg -= 10000;
    }
    switch (arg) {
    case 102:
        IMF_Shutdown();
        UI2_PopMenu(0, -1);
        break;
    case 103:
        SegaNet_Menu();
        break;
    case 104:
        IMF_Shutdown();
        Connect_Open();
        break;
    case 100:
        if (!internetAccount) {
            internetAccount = 1;
        } else if (internetAccount == 1) {
            internetAccount = 0;
        }
        Internet_LoadAccount(internetAccount);
        UI2_PlaySound(uiSound_move);
        break;
    }
}

static int Internet_Validate(void)
{
    char *title;
    char *text;
    int addr;

    title = NULL;
    if (!internetLanMode) {
        if (!internetDialInfo.user[0]) {
            title = "MISSING";
            text = "USER NAME!";
        } else if (!internetDialInfo.pass[0]) {
            title = "MISSING";
            text = "PASSWORD!";
        } else if (internetDialInfo.dns1[0] && !NET_ParseIP(internetDialInfo.dns1, &addr)) {
            title = "INVALID";
            text = "PRIMARY DNS!";
        } else if (internetDialInfo.dns2[0] && !NET_ParseIP(internetDialInfo.dns2, &addr)) {
            title = "INVALID";
            text = "SECONDARY DNS!";
        } else {
            Internet_BuildDialSummary();
            if (!internetSummaryField.buffer[0]) {
                title = "NOTHING TO";
                text = "DIAL!";
            }
        }
    } else {
        if (internetDialInfo.ip[0] && !NET_ParseIP(internetDialInfo.ip, &addr)) {
            title = "INVALID";
            text = "IP ADDRESS!";
        } else if (internetDialInfo.mask[0] && !NET_ParseIP(internetDialInfo.mask, &addr)) {
            title = "INVALID";
            text = "SUBNET MASK!";
        } else if (internetDialInfo.gateway[0] && !NET_ParseIP(internetDialInfo.gateway, &addr)) {
            title = "INVALID";
            text = "GATEWAY!";
        } else if (internetDialInfo.landns1[0] && !NET_ParseIP(internetDialInfo.landns1, &addr)) {
            title = "INVALID";
            text = "PRIMARY DNS!";
        } else if (internetDialInfo.landns2[0] && !NET_ParseIP(internetDialInfo.landns2, &addr)) {
            title = "INVALID";
            text = "SECONDARY DNS!";
        }
    }
    if (title) {
        Confirm_Open(title, text, 0, 0, NULL);
        return 0;
    }
    return 1;
}

void Internet_RequestAction(int id)
{
    int changed;

    changed = Internet_CollectChanges();
    if (id == 104 && !Internet_Validate()) {
        return;
    }
    if (changed) {
        Confirm_Open("SAVE CHANGES?", NULL, 1, -id, Internet_ConfirmAction);
    } else {
        Internet_ConfirmAction(101, id);
    }
}

void Internet_UpdateHelp(void)
{
    char *text;

    text = internetHelp[internetListEntries[internetListCursor].id];
    if (text && internetHelpBox.text != text) {
        internetHelpBox.text = text;
        UI2_InitHelpBox(&internetHelpBox);
    }
}

int Internet_ToggleKey(toggle_t *t, int down, int key)
{
    (void)down;
    switch (key) {
    case 202:
    case 203:
    case 205:
    case 210:
    case 211:
    case 185:
    case 133:
    case 168:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
    case 174:
        t->value = !t->value;
        UI2_PlaySound(uiSound_move);
        return 1;
    }
    return 0;
}

static int Internet_AccountKey(void *m, void *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)down;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        Internet_RequestAction(100);
        ret = 1;
        break;
    }
    return ret;
}

static void Internet_AccountDraw(item_t *item, int focus)
{
    unsigned int color;
    int style;
    int y;
    char *text;

    y = item->y;
    if (focus) {
        UI2_DrawString(320, y - 11, &fontFixed_200x200, 0x7080d0ff, 24, "\x02            \x03");
        color = 0x7080d0ff;
        style = 24;
    } else {
        color = 0x7080d0c0;
        style = 8;
    }
    if (!internetLanMode) {
        text = va("DIAL ACCOUNT %d", internetAccount + 1);
    } else {
        text = "LAN ACCOUNT";
    }
    UI2_DrawString(320, y, &fontProp_81x60, color, style, text);
}

static int Internet_ListKey(void *m, void *item, int down, int key)
{
    int ret;
    entry_t *e;
    int top;

    (void)m;
    (void)item;
    ret = 0;
    switch (key) {
    case 208:
    case 183:
    case 200:
    case 131:
    case 166:
    case 212:
        if (!internetListScroll) {
            if (internetListCursor > 0) {
            } else {
                break;
            }
            internetListCursor--;
            UI2_PlaySound(uiSound_move);
            if (internetListTop > internetListCursor) {
                internetListTop = internetListCursor;
                internetListScroll = -55;
            }
            Internet_UpdateHelp();
        }
        ret = 1;
        break;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
    case 13:
    case 174:
        if (!internetListScroll) {
            if (internetListCursor < internetListCount - 1) {
            internetListCursor++;
            UI2_PlaySound(uiSound_move);
            top = internetListCursor - 2;
            if (internetListTop < top) {
                internetListTop = top;
                internetListScroll = 55;
            }
            Internet_UpdateHelp();
            } else {
                break;
            }
        }
        ret = 1;
        break;
    default:
        e = &internetListEntries[internetListCursor];
        if (e->type == 103) {
            ret = MField_Key(e->data, down, key);
        } else if (e->type == 107) {
            ret = Internet_ToggleKey(e->data, down, key);
        }
        break;
    }
    return ret;
}

static void Internet_ListDraw(item_t *item, int focus)
{
    unsigned int color;
    int cursor;
    char *label;
    float y;
    int i;
    int n;
    int style;
    entry_t *e;

    if (internetListTop) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(100, 138, 220, 4, color & 0xffffff00, color, uiShader_white);
    UI2_DrawPicGradientH(320, 138, 220, 4, color, color & 0xffffff00, uiShader_white);
    if (internetListTop + 3 < internetListCount) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(100, 326, 220, 4, color & 0xffffff00, color, uiShader_white);
    UI2_DrawPicGradientH(320, 326, 220, 4, color, color & 0xffffff00, uiShader_white);
    if (internetListScroll > 0) {
        internetListScroll -= cls.frametime * 0.001f * 150;
        if (internetListScroll < 0) {
            internetListScroll = 0;
        }
    } else if (internetListScroll < 0) {
        internetListScroll += cls.frametime * 0.001f * 150;
        if (internetListScroll > 0) {
            internetListScroll = 0;
        }
    }
    if (internetListScroll) {
        UI2_SetClipRect(0, 142, 640, 184);
    }
    y = item->y + internetListScroll - 55;
    for (i = -1; i < 4; i++, y += 55.0f) {
        if (!internetListScroll && (i < 0 || i > 2)) {
            continue;
        }
        n = internetListTop + i;
        if (n >= internetListCount) {
            break;
        }
        if (n < 0) {
            continue;
        }
        if (n == internetListCursor && !internetListScroll && focus) {
            color = 0xff7700ff;
            style = 16;
            cursor = 1;
            UI2_DrawPicGradientH(80, (int)(y + -2.0f), 80, 21, 0xff770000, 0xff770050, uiShader_white);
            UI2_DrawPicGradientH(160, (int)(y + -2.0f), 250, 21, 0xff770050, 0xff770000, uiShader_white);
        } else {
            color = 0x707070ff;
            style = 0;
            cursor = 0;
        }
        e = &internetListEntries[n];
        switch (e->type) {
        case 103:
            label = ((field_t *)e->data)->label;
            break;
        case 107:
            label = ((toggle_t *)e->data)->label;
            break;
        }
        UI2_DrawString(111, y, &fontFixed_100x100, color, style | 2, label);
        switch (e->type) {
        case 103:
            UI2_DrawBracketBox(84, (int)(y + 21.0f), 31, 26, 470, 8368);
            MField_Draw(111, (int)(y + 25.0f), e->data, cursor);
            break;
        case 107:
            UI2_DrawBracketBox(84, (int)(y + 21.0f), 31, 26, 125, 8368);
            if (!((toggle_t *)e->data)->value) {
                UI2_DrawString(111, (int)(y + 25.0f), &fontFixed_100x100, -1, 2, "\x8d");
                UI2_DrawString(131, (int)(y + 25.0f), &fontFixed_100x100, color, 2, "OFF");
            } else {
                UI2_DrawString(111, (int)(y + 25.0f), &fontFixed_100x100, -1, 2, "\x8c");
                UI2_DrawString(131, (int)(y + 25.0f), &fontFixed_100x100, color, 2, "ON");
            }
            break;
        }
    }
    if (internetListScroll) {
        UI2_SetClipRect(0, 0, 0, 0);
    }
}

static void Internet_ButtonDraw(button_t *b, int focus)
{
    unsigned int glow;
    int style = 0;
    unsigned int color;
    char *text;

    if (b->item.flags & 8) {
        return;
    }
    if (focus) {
        glow = UI2_LerpColor(0x808080ff, -1, sin(cls.realtime * 0.013333333f) * 0.5f + 0.5f);
        UI2_DrawPic(b->item.x, b->item.y, b->width, b->height, glow, *b->focusShader);
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 0x000000ff;
        style = 8;
    }
    UI2_DrawPic(b->item.x, b->item.y, b->width, b->height, -1, *b->shader);
    if (b == &internetBackButton) {
        UI2_DrawString(b->item.x + 84, b->item.y + 30, &fontProp_59x44, color, style, "BACK");
    } else if (b == &internetConnectButton) {
        if (!internetLanMode) {
            text = "DIAL";
        } else {
            text = "NEXT";
        }
        UI2_DrawString(b->item.x + 96, b->item.y + 30, &fontProp_59x44, color, style, text);
    }
}

static int Internet_ItemCallback(item_t *item, int key)
{
    char *text;
    int ret;

    ret = -1;
    text = NULL;
    switch (item->id) {
    case 100:
        if (key == 101) {
            text = internetHelp[4];
            ret = 104;
        } else if (key == 102) {
            internetListCursor = internetListTop;
            Internet_UpdateHelp();
            ret = 101;
        }
        break;
    case 101:
        if (key == 101) {
            if (internetAccountItem.flags & 4) {
                text = internetHelp[4];
                ret = 104;
            } else {
                text = internetHelp[8];
                ret = 100;
            }
        } else if (key == 102 || key == 100) {
            text = internetHelp[4];
            ret = 104;
        }
        break;
    case 102:
        if (key == 101) {
            internetListCursor = internetListTop + 2;
            Internet_UpdateHelp();
            ret = 101;
        } else if (key == 102) {
            if (internetAccountItem.flags & 4) {
                internetListCursor = internetListTop;
                Internet_UpdateHelp();
                ret = 101;
            } else {
                text = internetHelp[8];
                ret = 100;
            }
        } else if (key == 103) {
            text = internetHelp[4];
            ret = 104;
        } else if (key == 104) {
            if (internetSeganetButton.item.flags & 4) {
                text = internetHelp[4];
                ret = 104;
            } else {
                text = internetHelp[7];
                ret = 103;
            }
        } else if (key == 100) {
            Internet_RequestAction(102);
        }
        break;
    case 103:
        if (key == 101) {
            internetListCursor = internetListTop + 2;
            Internet_UpdateHelp();
            ret = 101;
        } else if (key == 102) {
            text = internetHelp[8];
            ret = 100;
        } else if (key == 103) {
            text = internetHelp[3];
            ret = 102;
        } else if (key == 104) {
            text = internetHelp[4];
            ret = 104;
        } else if (key == 100) {
            Internet_RequestAction(103);
        }
        break;
    case 104:
        if (key == 101) {
            internetListCursor = internetListTop + 2;
            Internet_UpdateHelp();
            ret = 101;
        } else if (key == 102) {
            if (internetAccountItem.flags & 4) {
                internetListCursor = internetListTop;
                Internet_UpdateHelp();
                ret = 101;
            } else {
                text = internetHelp[8];
                ret = 100;
            }
        } else if (key == 103) {
            if (internetSeganetButton.item.flags & 4) {
                text = internetHelp[3];
                ret = 102;
            } else {
                text = internetHelp[7];
                ret = 103;
            }
        } else if (key == 104) {
            text = internetHelp[3];
            ret = 102;
        } else if (key == 100) {
            Internet_RequestAction(104);
        }
        break;
    }
    if (text) {
        internetHelpBox.text = text;
        UI2_InitHelpBox(&internetHelpBox);
    }
    return ret;
}

static void Internet_Draw(void)
{
    UI2_DrawCharacterBackdrop();
    UI2_DrawBracketFrame(15, 90, 89, 360, 610, 0xaf38, NULL);
    UI2_DrawTitle("INTERNET");
    UI2_DrawMenu(&internetMenu);
}

static int Internet_Key(void *item, int key)
{
    int ret;

    switch (key) {
    case 207:
    case 192:
    case 27:
        Internet_RequestAction(102);
        return 0;
    }
    ret = UI2_DefaultKey(&internetMenu, item, key);
    if (key && !internetLanMode && internetListEntries[internetListCursor].data != &internetSummaryField) {
        Internet_BuildDialSummary();
    }
    return ret;
}

static void Internet_Init(void)
{
    internetListCursor = 0;
    internetListTop = 0;
    internetListScroll = 0;
    IMF_Init();
    Internet_LoadAccount(internetAccount);
    if (internetLanMode == 1) {
        UI2_SetCursorToId(&internetMenu, 104);
        internetHelpBox.text = internetHelp[4];
        UI2_InitHelpBox(&internetHelpBox);
    } else {
        UI2_SetCursorToId(&internetMenu, 101);
        Internet_UpdateHelp();
    }
}

void Internet_Open(void)
{
    int first;
    int second;
    int account;

    UI2_RegisterShaders(internetShaders);
    IMF_Init();
    internetLanMode = NET_UsingLan();
    if (internetLanMode == 1) {
        internetSeganetButton.item.flags |= 12;
        internetAccountItem.flags |= 4;
        internetListCount = 7;
        internetListEntries = internetLanEntries;
        account = 100;
    } else {
        internetSeganetButton.item.flags &= ~12;
        internetAccountItem.flags &= ~4;
        internetListCount = 12;
        internetListEntries = internetDialEntries;
        first = IMF_GetAccountStatus(0);
        second = IMF_GetAccountStatus(1);
        account = 0;
        if (first == 1) {
            account = 1;
        } else if (second == 1) {
            account = 2;
        } else if (first) {
            account = 1;
        } else if (second) {
            account = 2;
        }
    }
    if (account) {
        internetAccount = account - 1;
        UI2_PushMenu(&internetMenu, 0);
    } else {
        UI2_PushMenu(&internetMenu, 5);
        SegaNet_Menu();
    }
}
