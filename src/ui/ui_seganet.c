/* ui_seganet.c; the DC SegaNet sign-up: offer dialogs, registration form, access numbers, dial-up and account save. */
#ifdef __GNUC__
/* Host build only: the offer terms in segaNetMessages exceed the 509 characters C90 guarantees. */
#pragma GCC diagnostic ignored "-Woverlength-strings"
#endif
#define NULL ((void *)0)
#define strcpy _builtin_strcpy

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
    int unknown36[2];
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

extern clientStatic_t cls;
extern int uiShader_white;
extern int menuStackDepth;
extern int uiSound_move;
extern int uiShader_dreamcastlogo;
extern int internetAccount;
extern font_t fontProp_60x60;
extern font_t fontProp_60x100;
extern font_t fontFixed_100x100;
extern font_t fontFixed_120x120;
extern font_t fontFixed_100x140;
extern font_t fontFixed_300x300;

typedef struct {
    char user[17];
    char pass[16];
    char birth[11];
    char first[24];
    char last[24];
    char addr[32];
    char addr2[32];
    char city[24];
    char state[3];
    char zip[16];
    char email[28];
    char area[4];
    char phone[8];
    char callwait[16];
    char longdist[16];
    char outside[16];
    char dialarea;
    char pulse;
} reginfo_t;

typedef struct {
    char callwait[16];
    char outside[16];
    char longdist[32];
    char area[32];
    char pulse;
    char dialarea;
    char user[28];
    char pass[16];
    char phone[40];
    char unknown182[256];
} dialinfo_t;

typedef struct {
    char *text;
    int len;
} regfield_t;

typedef struct {
    regfield_t fields[16];
    regfield_t outside[4];
    int unknown160;
    char dialarea;
    char pulse;
} regrequest_t;

char *va(char *format, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *Q_strupr(char *s);
char *CopyString(const char *in);
void *memset(void *s, int c, unsigned long n);
char *strcpy(char *d, const char *s);
char *strchr(const char *s, int c);
char *strstr(const char *s, const char *f);
unsigned long strlen(const char *s);
int _slow_strcmp1(const char *a, const char *b);
int atoi(const char *s);
char *Q_WrapText(const char *in, int size, int width, char *out);
int Q_FilterString(const char *in, int size, int flags, char *out);
int IMF_ReadConfig(int account, dialinfo_t *info);
int IMF_WriteConfig(int account, dialinfo_t *info);
void *IMF_Malloc(int size);
void IMF_Free(void *p);
char *IMF_CopyString(const char *s);
void IMF_Restart(void);
int NG_SignupStart(regrequest_t *req);
int NG_SignupPoll(unsigned char **out);
void MField_SetText(field_t *field, int a, char *text);
void MField_Draw(int x, int y, field_t *field, int cursor);
int MField_Key(field_t *field, int down, int key);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_DrawTitle(char *title);
void UI2_DrawMenu(menu_t *m);
int UI2_MoveCursor(menu_t *m, int id);
void UI2_SetCursorToId(menu_t *m, int id);
int UI2_DefaultKey(menu_t *m, void *item, int key);
void UI2_DrawTextButton(int x, int y, int size, int color, int focus, char *text);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
void UI2_DrawPicGradientH(int x, int y, int w, int h, unsigned int color1, unsigned int color2, int shader);
void UI2_SetClipRect(int x, int y, int w, int h);
void UI2_ColorCharsToText(short *field, int a, int b, int c, char *out);
void Confirm_Open(char *text1, char *text2, int mode, int arg, void (*action)(int id, int arg));

static void (*segaNetMessageAction)(int id, int arg);
static char *segaNetMessageString;
static int segaNetMessageArg;
static int segaNetMessageLines;
static int segaNetMessageScroll;
static int segaNetMessageOffset;
static menu_t segaNetRootMenu;
static int segaNetStackDepth;
static int segaNetAgreed;
static int segaNetFormTop;
static int segaNetFormCursor;
static int segaNetFormScroll;
static int uiShader_seganet5;
static int uiShader_seganet7b;
static int uiShader_seganet_front;
static reginfo_t segaNetInfo;
static unsigned char *segaNetReply;
static char *segaNetErrorText;
static int segaNetNumbersTop;
static int segaNetNumbersCursor;
static int segaNetNumbersScroll;
static char **segaNetNumbers;
static char **segaNetNumberNames;
static int segaNetNumberCount;
static char segaNetAccount1Name[27];
static char segaNetAccount2Name[29];

static void SegaNet_MessageAction(int id, int arg);
static void SegaNet_ConfirmSaveAction(int id, int arg);
static void SegaNet_DrawButton(void *ptr, int focus);
static int SegaNet_MessageBodyKey(void *m, void *item, int down, int key);
static void SegaNet_MessageBodyDraw(item_t *item, int focus);
static int SegaNet_MessageCallback(item_t *item, int key);
static void SegaNet_MessageDraw(void);
static int SegaNet_MessageKey(void *item, int key);
static void SegaNet_SaveInit(void);
static int SegaNet_SaveCallback(item_t *item, int key);
static void SegaNet_SaveDraw(void);
static int SegaNet_SaveKey(void *item, int key);
static void SegaNet_NumbersInit(void);
static int SegaNet_NumbersListKey(void *m, void *item, int down, int key);
static void SegaNet_NumbersListDraw(item_t *item, int focus);
static int SegaNet_NumbersCallback(item_t *item, int key);
static void SegaNet_NumbersDraw(void);
static int SegaNet_NumbersKey(void *item, int key);
static int SegaNet_DialCallback(item_t *item, int key);
static void SegaNet_DialDraw(void);
static int SegaNet_DialKey(void *item, int key);
static int SegaNet_FormListKey(void *m, void *item, int down, int key);
static void SegaNet_FormListDraw(item_t *item, int focus);
static int SegaNet_FormCallback(item_t *item, int key);
static void SegaNet_FormDraw(void);
static int SegaNet_FormKey(void *item, int key);
static void SegaNet_ShowSaveMenu(void);
static void SegaNet_ShowNumbersMenu(void);
static void SegaNet_StartDial(void);
void SegaNet_ShowMessage(int mode, int buttons, int arg, void (*action)(int id, int arg));
static void SegaNet_ShowForm(void);

static shaderinfo_t segaNetShaders[] = {
    { &uiShader_seganet5, "ui/seganet/seganet5" },
    { &uiShader_seganet7b, "ui/seganet/seganet7b" },
    { &uiShader_seganet_front, "seganet_front" },
    { &uiShader_dreamcastlogo, "dreamcastlogo" },
    { NULL, NULL }
};
static char *segaNetMessages[] = {
    "Would you like to get 50\nfree hours on SegaNet?\n\nTest drive the high-speed\nonline gaming network built\nand optimized for PC and\nconsole gamers!",
    "On SegaNet, you can get\naccess to exclusive content,\nthriving communities, and\nsuper-fast gameplay!\n\nAre you sure you want to\npass on this FREE offer?",
    "Simply fill in the requested\ninformation to proceed.\nOnce entered, a toll-free\nnumber will be dialed to\ncomplete your registration.",
    "You must be 18 years or\nolder to accept this offer.\n\nIt is your responsibility to\ncheck with your local phone\ncompany to find out if the\nlocal access numbers in\nyour area are toll-free.\n\nPlease review SegaNet's\nOnline Privacy Policy at\nhttp://www.sega.net\nbefore submitting your\ninformation.\n\nYou agree to allow SegaNet\nto scan and read the serial\nnumber within your Dreamcast\nconsole.\n\nSegaNet is not available in\nAlaska, Hawaii, and Canada\nat this time.\n\nOffer is good for one fifty-\nhour trial per Dreamcast\nconsole and is subject to\nSegaNet's Terms of Service\nat http://www.sega.net",
    "ALERT!\nYour username must be\nat least 5 characters\nusing only \"a-z, 0-9\".",
    "ALERT!\nYour password must be\nat least 6 characters\nusing only \"a-z, 0-9\".",
    "ALERT!\nYou must confirm your\npassword.",
    "ALERT!\nYour confirmed password\nmust match your password.",
    "ALERT!\nYou must enter a birthdate\nin the form \"mm-dd-yyyy\".",
    "ALERT!\nYou must enter a first name.",
    "ALERT!\nYou must enter a last name.",
    "ALERT!\nYou must enter an address.",
    "ALERT!\nYou must enter a city.",
    "ALERT!\nYou must enter a 2 digit\nstate abbreviation.",
    "ALERT!\nYou must enter a zip code.",
    "ALERT!\nYou must enter a local\narea code.",
    "ALERT!\nYou must enter a\nphone number.",
    "ALERT!\nYou must enter valid\ndialing prefix codes to\ndial an 800-***-**** number.\nMost areas require a long\ndistance prefix of \"1\".",
    "ALERT!\nSegaNet is not available\nin your area.",
    "MODEM ERROR!\nNo Carrier.\nCheck that your Dreamcast\nmodem is plugged into a\nworking telephone jack.\nTry Again.",
    "MODEM ERROR!\nNo Dial Tone.\nCheck that your Dreamcast\nmodem is plugged into a\nworking telephone jack.\nTry Again.",
    "SEGANET ERROR!\nNo respone from access line.\nPlease try again later.",
    "SEGANET ERROR!\nNo response from server.\nPlease try again later.",
    "SEGANET ERROR!\nAccess line busy.\nPlease try again later.",
    "SEGANET ERROR!\nConnection Failed.\nCheck that your Dreamcast\nmodem is plugged into a\nworking telephone jack.\nPlease Try Again.",
};
static char *segaNetHelp[] = {
    "^/ENTER YOUR USER NAME. 5 CHARACTERS MINIMUM. \"A-Z,0-9\" ONLY. EXAMPLE: \"ROCKETMAN\". ",
    "^/ENTER YOUR PASSWORD. 6 CHARACTERS MINIMUM. \"A-Z,0-9\" ONLY. ",
    "^/CONFIRM YOUR PASSWORD. ",
    "^/ENTER YOUR BIRTHDATE.  EXAMPLE: \"11-25-1966\". YOU MUST BE 18 YEARS OR OLDER TO ACCEPT THIS OFFER. ",
    "^/ENTER YOUR FIRST NAME. ",
    "^/ENTER YOUR LAST NAME. ",
    "^/ENTER ANY ADDRESS INFORMATION. ",
    "^/ENTER ANY ADDITIONAL ADDRESS INFORMATION. ",
    "^/ENTER YOUR CITY. ",
    "^/ENTER YOUR 2 DIGIT STATE ABBREVIATION. EXAMPLE: \"CA\" SEGANET IS NOT AVAILABLE IN ALASKA, HAWAII OR CANADA. ",
    "^/ENTER YOUR ZIP CODE. ",
    "^/ENTER YOUR EMAIL ADDRESS. EXAMPLE: \"EMAILNAME@SOMEISP.COM\" ",
    "^/ENTER YOUR LOCAL AREA CODE. EXAMPLE: \"123\". ",
    "^/ENTER YOUR HOME PHONE NUMBER.  EXAMPLE: \"1234567\" ",
    "^/ENTER THE CODES YOUR PHONE NEEDS TO GET AN OUTSIDE LINE. RESIDENTIAL PHONES DO NOT NEED THIS. EXAMPLE: \"9\". ",
    "^/ENTER THE CODES TO DISABLE CALL WAITING. IF YOU DO NOT HAVE CALL WAITING YOU DO NOT NEED THIS. EXAMPLE \"*70\". ",
    "^/ENTER THE CODES FOR LONG DISTANCE CALLING. EXAMPLE \"1\". ",
    "^/USE \x02\x03 TO TURN ON OR OFF. SET TO ON IF THE LOCAL AREA CODE YOU ENTERED SHOULD BE DIALED AS PART OF THE PHONE NUMBER. SOME AREAS REQUIRE AN AREA CODE FOR LOCAL CALLS. ",
    "^/USE \x02\x03 TO TURN ON OR OFF. SET TO ON IF YOUR PHONE LINE REQUIRES THE OLDER PULSE DIALING METHOD. ",
    "^/CANCEL REGISTRATION FOR 50 FREE HOURS FROM SEGANET. ",
    "^/COMPLETE YOUR REGISTRATION FOR 50 FREE HOURS FROM SEGANET. ",
    "^/PRESS ^1\x13^/ OR ENTER TO SELECT AN ACCESS NUMBER. ",
    "^/SAVE YOUR NEW ACCOUNT TO DIAL ACCOUNT 1. ",
    "^/SAVE YOUR NEW ACCOUNT TO DIAL ACCOUNT 2. ",
    "^/THIS IS THE DIALING STRING THE MODEM WILL USE TO DIAL THE SEGANET TOLL FREE ACCESS NUMBER. ",
};
static field_t segaNetUserField = { "CHOOSE YOUR USER NAME:", "", 0x3002, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff,
    17, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetPassField = { "CHOOSE YOUR PASSWORD:", "", 0x2042, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff,
    16, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetConfirmField = { "CONFIRM YOUR PASSWORD:", "", 0x2042, &fontFixed_100x100, 0x707070ff,
    0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetBirthField = { "BIRTHDATE: (MM-DD-YYYY)", "", 0x2, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff,
    11, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetFirstNameField = { "FIRST NAME:", "", 0x2, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 24, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetLastNameField = { "LAST NAME:", "", 0x2, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 24, 26, 0,
    { 0, 0 }, 0, { 0 } };
static field_t segaNetAddressField = { "ADDRESS:", "", 0x2, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 32, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetAddress2Field = { "ADDRESS LINE 2 (OPTIONAL):", "", 0x2, &fontFixed_100x100, 0x707070ff,
    0xa5c1ffff, 32, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetCityField = { "CITY:", "", 0x2, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 24, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetStateField = { "STATE:", "", 0xc002, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 3, 26, 0, { 0,
    0 }, 0, { 0 } };
static field_t segaNetZipField = { "ZIP CODE:", "", 0x2, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetEmailField = { "EMAIL ADDRESS: (OPTIONAL)", "", 0x2, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff,
    28, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetAreaCodeField = { "LOCAL AREA CODE:", "", 0x10002, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff,
    4, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetPhoneField = { "HOME PHONE NUMBER:", "", 0x10002, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 8,
    26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetOutsideField = { "OUTSIDE LINE PREFIX:", "", 0x20002, &fontFixed_100x100, 0x707070ff,
    0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetCallWaitField = { "CALL WAITING PREFIX:", "", 0x20002, &fontFixed_100x100, 0x707070ff,
    0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t segaNetLongDistField = { "LONG DISTANCE PREFIX:", "", 0x20002, &fontFixed_100x100, 0x707070ff,
    0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static toggle_t segaNetDialAreaToggle = { "DIAL LOCAL AREA CODE:", 0 };
static toggle_t segaNetPulseToggle = { "PULSE DIALING:", 0 };
static field_t segaNetSummaryField = { "SUMMARY DIAL: (READ-ONLY)", NULL, 0x802, &fontFixed_100x100, 0x707070ff,
    0xa5c1ffff, 64, 26, 0, { 0, 0 }, 0, { 0 } };
static entry_t segaNetFormFields[] = {
    { 103, 0, &segaNetUserField },
    { 103, 1, &segaNetPassField },
    { 103, 2, &segaNetConfirmField },
    { 103, 3, &segaNetBirthField },
    { 103, 4, &segaNetFirstNameField },
    { 103, 5, &segaNetLastNameField },
    { 103, 6, &segaNetAddressField },
    { 103, 7, &segaNetAddress2Field },
    { 103, 8, &segaNetCityField },
    { 103, 9, &segaNetStateField },
    { 103, 10, &segaNetZipField },
    { 103, 11, &segaNetEmailField },
    { 103, 12, &segaNetAreaCodeField },
    { 103, 13, &segaNetPhoneField },
    { 103, 14, &segaNetOutsideField },
    { 103, 15, &segaNetCallWaitField },
    { 103, 16, &segaNetLongDistField },
    { 107, 17, &segaNetDialAreaToggle },
    { 107, 18, &segaNetPulseToggle },
    { 103, 24, &segaNetSummaryField },
};
static item_t segaNetMessageBody = { 105, 100, 240, 400, 0, (int (*)(void *, int))SegaNet_MessageCallback,
    SegaNet_MessageBodyKey, (void (*)(void *, int))SegaNet_MessageBodyDraw };
static item_t segaNetYesButton = { 105, 101, 210, 410, 1, (int (*)(void *, int))SegaNet_MessageCallback, NULL,
    (void (*)(void *, int))SegaNet_DrawButton };
static item_t segaNetNoButton = { 105, 102, 430, 410, 1, (int (*)(void *, int))SegaNet_MessageCallback, NULL,
    (void (*)(void *, int))SegaNet_DrawButton };
static item_t segaNetOkButton = { 105, 103, 320, 410, 1, (int (*)(void *, int))SegaNet_MessageCallback, NULL,
    (void (*)(void *, int))SegaNet_DrawButton };
static void *segaNetMessageItems[3] = { NULL, NULL, NULL };
static menu_t segaNetMessageMenu = { 1, 0, segaNetMessageItems, NULL, SegaNet_MessageDraw, SegaNet_MessageKey, 0, 0,
    0, 0, 0 };
static item_t segaNetFormList = { 105, 110, 0, 112, 0, (int (*)(void *, int))SegaNet_FormCallback,
    SegaNet_FormListKey, (void (*)(void *, int))SegaNet_FormListDraw };
static item_t segaNetRegisterButton = { 104, 108, 210, 410, 1, (int (*)(void *, int))SegaNet_FormCallback, NULL,
    (void (*)(void *, int))SegaNet_DrawButton };
static item_t segaNetFormCancelButton = { 105, 105, 430, 410, 1, (int (*)(void *, int))SegaNet_FormCallback, NULL,
    (void (*)(void *, int))SegaNet_DrawButton };
static helpbox_t segaNetFormHelpBox = { 102, 109, 0, 365, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *segaNetFormItems[] = { &segaNetFormList, &segaNetRegisterButton, &segaNetFormCancelButton,
    &segaNetFormHelpBox };
static menu_t segaNetFormMenu = { 1, 4, segaNetFormItems, NULL, SegaNet_FormDraw, SegaNet_FormKey, 0, 0, 0, 0, 0 };
static item_t segaNetDialCancelButton = { 104, 105, 320, 410, 1, (int (*)(void *, int))SegaNet_DialCallback, NULL,
    (void (*)(void *, int))SegaNet_DrawButton };
static void *segaNetDialItems[] = { &segaNetDialCancelButton };
static menu_t segaNetDialMenu = { 1, 1, segaNetDialItems, NULL, SegaNet_DialDraw, SegaNet_DialKey, 0, 0, 0, 0, 0 };
static item_t segaNetNumbersList = { 105, 111, 0, 156, 0, (int (*)(void *, int))SegaNet_NumbersCallback,
    SegaNet_NumbersListKey, (void (*)(void *, int))SegaNet_NumbersListDraw };
static item_t segaNetContinueButton = { 104, 112, 210, 410, 1, (int (*)(void *, int))SegaNet_NumbersCallback, NULL,
    (void (*)(void *, int))SegaNet_DrawButton };
static item_t segaNetNumbersCancelButton = { 105, 105, 430, 410, 1, (int (*)(void *, int))SegaNet_NumbersCallback,
    NULL, (void (*)(void *, int))SegaNet_DrawButton };
static helpbox_t segaNetNumbersHelpBox = { 102, 109, 0, 360, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *segaNetNumbersItems[] = { &segaNetNumbersList, &segaNetContinueButton, &segaNetNumbersCancelButton, &segaNetNumbersHelpBox };
static menu_t segaNetNumbersMenu = { 1, 4, segaNetNumbersItems, SegaNet_NumbersInit, SegaNet_NumbersDraw, SegaNet_NumbersKey, 0, 0, 0, 0, 0 };
static item_t segaNetSave1Button = { 104, 113, 120, 410, 1, (int (*)(void *, int))SegaNet_SaveCallback, NULL,
    (void (*)(void *, int))SegaNet_DrawButton };
static item_t segaNetSave2Button = { 104, 114, 320, 410, 1, (int (*)(void *, int))SegaNet_SaveCallback, NULL,
    (void (*)(void *, int))SegaNet_DrawButton };
static item_t segaNetSaveCancelButton = { 105, 105, 520, 410, 1, (int (*)(void *, int))SegaNet_SaveCallback, NULL,
    (void (*)(void *, int))SegaNet_DrawButton };
static helpbox_t segaNetSaveHelpBox = { 102, 109, 0, 342, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *segaNetSaveItems[] = { &segaNetSave1Button, &segaNetSave2Button, &segaNetSaveCancelButton,
    &segaNetSaveHelpBox };
static menu_t segaNetSaveMenu = { 1, 4, segaNetSaveItems, SegaNet_SaveInit, SegaNet_SaveDraw, SegaNet_SaveKey, 0, 0,
    0, 0, 0 };

void SegaNet_ShowInstructions(void)
{
    SegaNet_ShowMessage(3, 102, 103, SegaNet_MessageAction);
}

void SegaNet_ConfirmDecline(void)
{
    SegaNet_ShowMessage(2, 101, 101, SegaNet_MessageAction);
}

static void SegaNet_Close(void)
{
    int i;

    for (i = 0; i < segaNetNumberCount; i++) {
        IMF_Free(segaNetNumbers[i]);
        IMF_Free(segaNetNumberNames[i]);
    }
    if (segaNetNumberCount) {
        IMF_Free(segaNetNumbers);
        IMF_Free(segaNetNumberNames);
        segaNetNumberCount = 0;
    }
    menuStackDepth = segaNetStackDepth;
    UI2_PopMenu(0, -1);
}

static void SegaNet_SaveAccount(int account)
{
    dialinfo_t info;
    char number[32];
    char area[32];
    char rest[32];
    char *phone;
    int len;

    memset(&info, 0, sizeof(info));
    Q_FilterString(segaNetNumbers[segaNetNumbersCursor], 32, 3, number);
    len = strlen(number);
    if (len == 10) {
        Q_strncpyz(area, number, 4);
        Q_strncpyz(rest, number + 3, 8);
        phone = va("(%s)%s", area, rest);
    } else if (len == 7) {
        phone = va("(%s)%s", segaNetInfo.area, number);
    } else {
        phone = segaNetNumbers[segaNetNumbersCursor];
    }
    Q_strncpyz(info.phone, phone, 40);
    Q_strncpyz(info.callwait, segaNetInfo.callwait, 16);
    Q_strncpyz(info.outside, segaNetInfo.outside, 16);
    Q_strncpyz(info.longdist, segaNetInfo.longdist, 32);
    Q_strncpyz(info.area, segaNetInfo.area, 32);
    info.pulse = segaNetInfo.pulse;
    info.dialarea = segaNetInfo.dialarea;
    Q_strncpyz(info.user, va("%s@sega.net", segaNetInfo.user), 28);
    Q_strncpyz(info.pass, segaNetInfo.pass, 16);
    IMF_WriteConfig(account, &info);
    internetAccount = account;
    SegaNet_Close();
}

static void SegaNet_MessageAction(int id, int arg)
{
    switch (arg) {
    case 100:
        if (id == 101) {
            SegaNet_ShowInstructions();
        } else if (id == 102) {
            SegaNet_ConfirmDecline();
        }
        break;
    case 101:
        if (id == 101) {
            SegaNet_Close();
        } else if (id == 102) {
            SegaNet_ShowInstructions();
        }
        break;
    case 102:
        if (id == 101) {
            UI2_PopMenu(1, -1);
            SegaNet_Close();
        } else if (id == 102) {
        }
        break;
    case 103:
        if (id == 104) {
            SegaNet_ShowForm();
        } else {
            SegaNet_ConfirmDecline();
        }
        break;
    case 104:
        if (id == 106) {
            segaNetAgreed = 1;
            SegaNet_StartDial();
        } else {
            SegaNet_Close();
        }
        break;
    case 105:
    case 106:
        SegaNet_ShowForm();
        break;
    case 107:
    case 108:
        if (id == 101) {
            UI2_PopMenu(1, -1);
            SegaNet_SaveAccount(arg - 107);
        } else if (id == 102) {
        }
        break;
    }
}

static void SegaNet_ConfirmSaveAction(int id, int arg)
{
    if (id == 101) {
        id = 101;
    } else if (id == 100) {
        id = 102;
    } else {
        return;
    }
    SegaNet_MessageAction(id, arg);
}

static void SegaNet_DrawButton(void *ptr, int focus)
{
    item_t *item;
    int x;
    int y;
    int size;
    char *text;

    item = ptr;
    x = item->x;
    y = item->y;
    if (item == &segaNetOkButton) {
        if (item->id == 103) {
            text = "OK";
            size = 4;
        } else {
            return;
        }
    } else if (item == &segaNetYesButton) {
        if (item->id == 101) {
            text = "YES";
            size = 4;
        } else if (item->id == 106) {
            text = "AGREE";
            size = 8;
        } else if (item->id == 104) {
            text = "OK";
            size = 6;
        } else {
            return;
        }
    } else {
        if (item == &segaNetNoButton) {
            if (item->id == 102) {
                text = "NO";
                size = 4;
            } else if (item->id == 107) {
                text = "DISAGREE";
                size = 8;
            } else if (item->id == 105) {
                text = "CANCEL";
                size = 6;
            } else {
                return;
            }
        } else if (item == &segaNetFormCancelButton) {
            text = "CANCEL";
            size = 8;
        } else if (item == &segaNetRegisterButton) {
            text = "REGISTER";
            size = 8;
        } else if (item == &segaNetDialCancelButton) {
            text = "CANCEL";
            size = 6;
        } else if (item == &segaNetNumbersCancelButton) {
            text = "CANCEL";
            size = 8;
        } else if (item == &segaNetContinueButton) {
            text = "CONTINUE";
            size = 8;
        } else if (item == &segaNetSave1Button) {
            text = "SAVE TO 1";
            size = 9;
        } else if (item == &segaNetSave2Button) {
            text = "SAVE TO 2";
            size = 9;
        } else if (item == &segaNetSaveCancelButton) {
            text = "CANCEL";
            size = 9;
        } else {
            return;
        }
    }
    UI2_DrawTextButton(x, y, size, 0x202020ff, focus, text);
}

static void SegaNet_DrawFieldBox(int x, int y, int n, unsigned int color)
{
    char buf[32];
    int i;

    if ((unsigned int)n > sizeof(buf) - 3) {
        n = sizeof(buf) - 3;
    }
    buf[0] = 8;
    for (i = 1; i <= n; i++) {
        buf[i] = 9;
    }
    buf[i] = 10;
    buf[i + 1] = 0;
    UI2_DrawString(x, y, &fontFixed_100x140, color, 2, buf);
}

static int SegaNet_MessageBodyKey(void *m, void *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)down;
    ret = 1;
    switch (key) {
    case 208:
    case 183:
    case 200:
    case 131:
    case 166:
    case 212:
        if (!segaNetMessageScroll && segaNetMessageOffset < 0) {
            UI2_PlaySound(uiSound_move);
            segaNetMessageScroll = 30;
        }
        break;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
    case 13:
    case 174:
        if (!segaNetMessageScroll && segaNetMessageOffset > (7 - segaNetMessageLines) * 30) {
            UI2_PlaySound(uiSound_move);
            segaNetMessageScroll = -30;
            if (segaNetMessageOffset - 30 <= (7 - segaNetMessageLines) * 30) {
                ret = 0;
            }
        }
        break;
    }
    return ret;
}

static void SegaNet_MessageBodyDraw(item_t *item, int focus)
{
    char line[40];
    char *s;
    int step;
    unsigned int color;
    int style;
    int h;
    int y;
    int i;
    int c;

    (void)item;
    if (segaNetMessageScroll > 0) {
        step = cls.frametime * 0.001f * 150;
        if (step > segaNetMessageScroll) {
            step = segaNetMessageScroll;
        }
        segaNetMessageOffset += step;
        segaNetMessageScroll -= step;
    } else if (segaNetMessageScroll < 0) {
        step = cls.frametime * 0.001f * 150;
        if (step > -segaNetMessageScroll) {
            step = -segaNetMessageScroll;
        }
        segaNetMessageOffset -= step;
        segaNetMessageScroll += step;
    }
    if (segaNetMessageOffset < 0) {
        color = 0x7080d0ff;
        if (focus) {
            style = 24;
        } else {
            style = 8;
        }
        UI2_DrawString(320, 83, &fontFixed_300x300, color, style, "\x0b");
    } else {
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(100, 125, 220, 4, color & 0xffffff00, color, uiShader_white);
    UI2_DrawPicGradientH(320, 125, 220, 4, color, color & 0xffffff00, uiShader_white);
    if (segaNetMessageOffset > (7 - segaNetMessageLines) * 30) {
        color = 0x7080d0ff;
        if (focus) {
            style = 24;
        } else {
            style = 8;
        }
        UI2_DrawString(320, 349, &fontFixed_300x300, color, style, "\x0c");
    } else {
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(100, 351, 220, 4, color & 0xffffff00, color, uiShader_white);
    UI2_DrawPicGradientH(320, 351, 220, 4, color, color & 0xffffff00, uiShader_white);
    UI2_SetClipRect(0, 129, 640, 222);
    h = fontProp_60x60.height * fontProp_60x60.scale;
    if (segaNetMessageLines <= 7) {
        y = 240 - ((segaNetMessageLines - 1) * 30 + h) / 2;
    } else {
        y = segaNetMessageOffset - (h + 180) / 2 + 240;
    }
    s = segaNetMessageString;
    for (;;) {
        for (i = 0; (unsigned int)i < sizeof(line) - 1; i++) {
            c = *s++;
            if (!c || c == '\n') {
                break;
            }
            line[i] = c;
        }
        line[i] = 0;
        if (y >= 120 && y <= 360) {
            UI2_DrawString(320, y, &fontProp_60x60, 0xa0a0a0ff, 9, line);
        }
        if (!c) {
            break;
        }
        y += 30;
    }
    UI2_SetClipRect(0, 0, 0, 0);
}

static int SegaNet_MessageCallback(item_t *item, int key)
{
    if (item->id == 100) {
        if (key != 100) {
        } else {
            UI2_MoveCursor(&segaNetMessageMenu, 1);
            return -1;
        }
    } else if (key == 101) {
        if (segaNetMessageLines > 7) {
            if (!segaNetMessageScroll && segaNetMessageOffset < 0) {
                segaNetMessageScroll = 30;
            }
            return 100;
        } else {
            return -1;
        }
    } else if (key == 102) {
        return -1;
    } else if (key == 100) {
        UI2_PlaySound(uiSound_move);
        UI2_PopMenu(5, -1);
        if (segaNetErrorText) {
            IMF_Free(segaNetErrorText);
            segaNetErrorText = NULL;
        }
        if (segaNetMessageAction) {
            segaNetMessageAction(item->id, segaNetMessageArg);
        }
        return -1;
    }
    if (key == 103 || key == 104) {
        switch (item->id) {
        case 103:
            return -1;
        case 104:
            return 105;
        case 101:
            return 102;
        case 106:
            return 107;
        case 102:
            return 101;
        case 105:
            return 104;
        case 107:
            return 106;
        }
    }
    return 0;
}

static void SegaNet_MessageDraw(void)
{
    UI2_DrawPic(0, 0, 640, 480, 0x888888ff, uiShader_seganet7b);
    UI2_DrawPic(0, 0, 640, 480, 0x555555ff, uiShader_seganet_front);
    UI2_DrawTitle("SEGANET");
    UI2_DrawMenu(&segaNetMessageMenu);
}

static int SegaNet_MessageKey(void *item, int key)
{
    switch (key) {
    case 207:
    case 192:
    case 27:
        return 0;
    }
    return UI2_DefaultKey(&segaNetMessageMenu, item, key);
}

static void SegaNet_SaveAction(int id)
{
    if (id == 105) {
        SegaNet_ShowMessage(2, 101, 102, SegaNet_MessageAction);
    } else if (id == 113 || id == 114) {
        Confirm_Open("SAVE ACCOUNT.", "ARE YOU SURE?", 1, id == 113 ? 107 : 108, SegaNet_ConfirmSaveAction);
    }
}

static void SegaNet_SaveInit(void)
{
    UI2_InitHelpBox(&segaNetSaveHelpBox);
}

static int SegaNet_SaveCallback(item_t *item, int key)
{
    char *text;
    int ret;

    text = NULL;
    ret = -1;
    switch (item->id) {
    case 113:
        if (key == 103) {
        text = segaNetHelp[19];
        ret = 105;
        } else if (key == 104) {
        text = segaNetHelp[23];
        ret = 114;
        } else if (key == 100) {
        SegaNet_SaveAction(113);
        }
        break;
    case 114:
        if (key == 103) {
        text = segaNetHelp[22];
        ret = 113;
        } else if (key == 104) {
        text = segaNetHelp[19];
        ret = 105;
        } else if (key == 100) {
        SegaNet_SaveAction(114);
        }
        break;
    case 105:
        if (key == 103) {
        text = segaNetHelp[23];
        ret = 114;
        } else if (key == 104) {
        text = segaNetHelp[22];
        ret = 113;
        } else if (key == 100) {
        SegaNet_SaveAction(105);
        }
        break;
    }
    if (text) {
        segaNetSaveHelpBox.text = text;
        UI2_InitHelpBox(&segaNetSaveHelpBox);
    }
    return ret;
}

static void SegaNet_SaveDraw(void)
{
    UI2_DrawPic(0, 0, 640, 480, 0x888888ff, uiShader_seganet7b);
    UI2_DrawPic(0, 0, 640, 480, 0x555555ff, uiShader_seganet_front);
    UI2_DrawTitle("SEGANET");
    UI2_DrawString(320, 110, &fontProp_60x60, 0x7080d0ff, 9, "SAVE NEW ACCOUNT");
    UI2_DrawString(320, 130, &fontFixed_120x120, 0xa0a0a0ff, 8, va("%s@sega.net", segaNetInfo.user));
    UI2_DrawString(111, 184, &fontFixed_100x100, 0x707070ff, 2, "DIAL-UP ACCOUNT 1:");
    SegaNet_DrawFieldBox(99, 207, 26, 0x303050c0);
    UI2_DrawString(111, 209, &fontFixed_100x100, 0x707070ff, 2, segaNetAccount1Name);
    UI2_DrawString(111, 254, &fontFixed_100x100, 0x707070ff, 2, "DIAL-UP ACCOUNT 2:");
    SegaNet_DrawFieldBox(99, 277, 26, 0x303050c0);
    UI2_DrawString(111, 279, &fontFixed_100x100, 0x707070ff, 2, segaNetAccount2Name);
    UI2_DrawMenu(&segaNetSaveMenu);
}

static int SegaNet_SaveKey(void *item, int key)
{
    switch (key) {
    case 207:
    case 192:
    case 27:
        return 0;
    }
    return UI2_DefaultKey(&segaNetSaveMenu, item, key);
}

static void SegaNet_NumbersAction(int id)
{
    if (id == 105) {
        SegaNet_ShowMessage(2, 101, 102, SegaNet_MessageAction);
    } else if (id == 112) {
        UI2_PopMenu(1, -1);
        SegaNet_ShowSaveMenu();
    }
}

static void SegaNet_NumbersInit(void)
{
    UI2_SetCursorToId(&segaNetNumbersMenu, 111);
    segaNetNumbersTop = 0;
    segaNetNumbersCursor = 0;
    segaNetNumbersScroll = 0;
    segaNetNumbersHelpBox.text = segaNetHelp[21];
    UI2_InitHelpBox(&segaNetNumbersHelpBox);
}

static int SegaNet_NumbersListKey(void *m, void *item, int down, int key)
{
    int ret;
    int top;

    (void)m;
    (void)item;
    (void)down;
    ret = 0;
    switch (key) {
    case 208:
    case 183:
    case 200:
    case 131:
    case 166:
    case 212:
        if (!segaNetNumbersScroll) {
            if (segaNetNumbersCursor > 0) {
            } else {
                break;
            }
            segaNetNumbersCursor--;
            UI2_PlaySound(uiSound_move);
            if (segaNetNumbersTop > segaNetNumbersCursor) {
                segaNetNumbersTop = segaNetNumbersCursor;
                segaNetNumbersScroll = -25;
            }
        }
        ret = 1;
        break;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
        if (!segaNetNumbersScroll) {
            if (segaNetNumbersCursor < segaNetNumberCount - 1) {
            segaNetNumbersCursor++;
            UI2_PlaySound(uiSound_move);
            top = segaNetNumbersCursor - 6;
            if (segaNetNumbersTop < top) {
                segaNetNumbersTop = top;
                segaNetNumbersScroll = 25;
            }
            } else {
                break;
            }
        }
        ret = 1;
        break;
    }
    return ret;
}

static void SegaNet_NumbersListDraw(item_t *item, int focus)
{
    unsigned int color;
    int style;
    float y;
    int i;
    int n;

    if (segaNetNumbersScroll > 0) {
        segaNetNumbersScroll -= cls.frametime * 0.001f * 100;
        if (segaNetNumbersScroll < 0) {
            segaNetNumbersScroll = 0;
        }
    } else if (segaNetNumbersScroll < 0) {
        segaNetNumbersScroll += cls.frametime * 0.001f * 100;
        if (segaNetNumbersScroll > 0) {
            segaNetNumbersScroll = 0;
        }
    }
    UI2_DrawString(320, 115, &fontProp_60x60, 0x7080d0ff, 9, "SELECT AN ACCESS NUMBER");
    if (segaNetNumbersTop) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(100, 145, 220, 4, color & 0xffffff00, color, uiShader_white);
    UI2_DrawPicGradientH(320, 145, 220, 4, color, color & 0xffffff00, uiShader_white);
    if (segaNetNumbersTop + 7 < segaNetNumberCount) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(100, 331, 220, 4, color & 0xffffff00, color, uiShader_white);
    UI2_DrawPicGradientH(320, 331, 220, 4, color, color & 0xffffff00, uiShader_white);
    if (segaNetNumbersScroll) {
        UI2_SetClipRect(0, 149, 640, 182);
    }
    for (i = -1, y = item->y + segaNetNumbersScroll - 25; i < 8; i++, y += 25.0f) {
        if (!segaNetNumbersScroll && (i < 0 || i > 6)) {
            continue;
        }
        n = segaNetNumbersTop + i;
        if (n >= segaNetNumberCount) {
            break;
        }
        if (n < 0) {
            continue;
        }
        if (n == segaNetNumbersCursor && !segaNetNumbersScroll) {
            UI2_DrawPicGradientH(40, (int)(y + -2.0f), 280, 21, 0xff770000, 0xff770050, uiShader_white);
            UI2_DrawPicGradientH(320, (int)(y + -2.0f), 280, 21, 0xff770050, 0xff770000, uiShader_white);
            color = 0xff7700ff;
            if (focus) {
                style = 18;
            } else {
                style = 2;
            }
        } else {
            color = 0x707070ff;
            style = 2;
        }
        UI2_DrawString(30, y, &fontFixed_100x100, color, style, segaNetNumberNames[n]);
        UI2_DrawString(380, y, &fontFixed_100x100, color, style, segaNetNumbers[n]);
    }
    if (segaNetNumbersScroll) {
        UI2_SetClipRect(0, 0, 0, 0);
    }
}

static int SegaNet_NumbersCallback(item_t *item, int key)
{
    char *text;
    int ret;

    text = NULL;
    ret = -1;
    switch (item->id) {
    case 111:
        if (key == 101 || key == 102 || key == 100) {
        text = segaNetHelp[20];
        ret = 112;
        }
        break;
    case 105:
        if (key == 101) {
        segaNetNumbersCursor = segaNetNumbersTop + 6;
        text = segaNetHelp[21];
        ret = 111;
        } else if (key == 102) {
        segaNetNumbersCursor = segaNetNumbersTop;
        text = segaNetHelp[21];
        ret = 111;
        } else if (key == 103 || key == 104) {
        text = segaNetHelp[20];
        ret = 112;
        } else if (key == 100) {
        SegaNet_NumbersAction(105);
        }
        break;
    case 112:
        if (key == 101) {
        segaNetNumbersCursor = segaNetNumbersTop + 6;
        text = segaNetHelp[21];
        ret = 111;
        } else if (key == 102) {
        segaNetNumbersCursor = segaNetNumbersTop;
        text = segaNetHelp[21];
        ret = 111;
        } else if (key == 103 || key == 104) {
        text = segaNetHelp[19];
        ret = 105;
        } else if (key == 100) {
        SegaNet_NumbersAction(112);
        }
        break;
    }
    if (text) {
        segaNetNumbersHelpBox.text = text;
        UI2_InitHelpBox(&segaNetNumbersHelpBox);
    }
    return ret;
}

static void SegaNet_NumbersDraw(void)
{
    UI2_DrawPic(0, 0, 640, 480, 0x888888ff, uiShader_seganet7b);
    UI2_DrawPic(0, 0, 640, 480, 0x555555ff, uiShader_seganet_front);
    UI2_DrawTitle("SEGANET");
    UI2_DrawMenu(&segaNetNumbersMenu);
}

static int SegaNet_NumbersKey(void *item, int key)
{
    switch (key) {
    case 207:
    case 192:
    case 27:
        return 0;
    }
    return UI2_DefaultKey(&segaNetNumbersMenu, item, key);
}

static void SegaNet_StopDial(int err)
{
    UI2_PopMenu(1, -1);
    IMF_Restart();
    switch (err) {
    case 0:
        SegaNet_ShowForm();
        break;
    default:
        SegaNet_ShowMessage(err, 100, 105, SegaNet_MessageAction);
        break;
    }
}

static int SegaNet_DialCallback(item_t *item, int key)
{
    if (item->id == 105 && key == 100) {
        SegaNet_StopDial(0);
    }
    return -1;
}

static void SegaNet_DialDraw(void)
{
    char *text;
    int state;
    int t;

    UI2_DrawPic(0, 0, 640, 480, 0xc0c0c0ff, uiShader_seganet5);
    UI2_DrawPic(170, 80, 300, 300, 0x606060ff, uiShader_dreamcastlogo);
    state = NG_SignupPoll(&segaNetReply);
    if (state < 0) {
        SegaNet_StopDial(state);
        return;
    }
    if (state > 0) {
        switch (state) {
        case 1:
        case 2:
            text = "Initializing...";
            break;
        case 3:
        case 4:
        case 5:
            text = "Dialing...";
            break;
        case 6:
            text = "Establishing Connection...";
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            text = "Locating Server...";
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            text = "Communicating with server...";
            break;
        case 18:
        case 19:
            text = "Closing Connection...";
            break;
        default:
            text = NULL;
            break;
        }
    }
    UI2_DrawString(320, 80, &fontProp_60x100, 0xa0a0a0ff, 9, "Creating Account...");
    if (text) {
        UI2_DrawString(320, 125, &fontProp_60x100, 0xa0a0a0ff, 9, text);
    }
    if (segaNetDialMenu.time) {
        t = (cls.realtime - segaNetDialMenu.time) / 1000;
    } else {
        t = 0;
    }
    UI2_DrawString(320, 320, &fontProp_60x100, 0xa0a0a0ff, 9, va("%2.2d:%2.2d", t / 60 % 60, t % 60));
    UI2_DrawMenu(&segaNetDialMenu);
    if (state == 10004) {
        IMF_Restart();
        UI2_PopMenu(1, -1);
        SegaNet_ShowNumbersMenu();
    } else if (state == 19) {
        SegaNet_StopDial(0);
    }
}

static int SegaNet_DialKey(void *item, int key)
{
    switch (key) {
    case 207:
    case 192:
    case 27:
        return 0;
    }
    return UI2_DefaultKey(&segaNetDialMenu, item, key);
}

static void SegaNet_UpdateDialSummary(void)
{
    char buf[64];
    char prefix[64];
    char area[4];
    char *p;
    char *sep;
    int left;
    int len;

    buf[0] = 0;
    left = sizeof(buf);
    p = buf;
    if (segaNetOutsideField.buffer[0]) {
        UI2_ColorCharsToText(segaNetOutsideField.buffer, 64, 64, 0, p);
        len = strlen(p);
        left -= len;
        p += len;
    }
    if (segaNetCallWaitField.buffer[0]) {
        UI2_ColorCharsToText(segaNetCallWaitField.buffer, left, left, 0, p);
        len = strlen(p);
        left -= len;
        p += len;
    }
    UI2_ColorCharsToText(segaNetAreaCodeField.buffer, 4, 4, 0, area);
    if (!_slow_strcmp1(area, "800")) {
        if (!segaNetDialAreaToggle.value) {
            area[0] = 0;
        }
    } else {
        if (segaNetLongDistField.buffer[0]) {
            UI2_ColorCharsToText(segaNetLongDistField.buffer, left, left, 0, p);
            len = strlen(p);
            left -= len;
            p += len;
        }
        strcpy(area, "800");
    }
    Q_strncpyz(p, area, left);
    len = strlen(p);
    p += len;
    left -= len;
    Q_FilterString(buf, 64, 2, prefix);
    if (prefix[0]) {
        sep = "-";
    } else {
        sep = "";
    }
    Com_sprintf(buf, 64, "%s%s***-****", prefix, sep);
    MField_SetText(&segaNetSummaryField, 0, buf);
}

static int SegaNet_CheckBirthdate(char *s)
{
    char *a;
    char *b;
    int month;
    int day;
    int year;

    if (!*s) {
        return 9;
    }
    a = strchr(s, '-');
    if (!a) {
        a = strchr(s, '/');
        if (!a) {
            return 9;
        }
    }
    b = strchr(a + 1, '-');
    if (!b) {
        b = strchr(a + 1, '/');
        if (!b) {
            return 9;
        }
    }
    *a = 0;
    *b = 0;
    month = atoi(s);
    day = atoi(a + 1);
    year = atoi(b + 1);
    if (month < 1 || month > 12) {
        return 9;
    }
    if (day < 1 || day > 31) {
        return 9;
    }
    if (year < 1900 || year > 2100) {
        return 9;
    }
    *a = '/';
    *b = '/';
    return 0;
}

static void SegaNet_SubmitForm(void)
{
    char confirm[16];
    char summary[64];
    char *p;
    int err;

    memset(&segaNetInfo, 0, sizeof(segaNetInfo));
    UI2_ColorCharsToText(segaNetUserField.buffer, 17, 17, 0, segaNetInfo.user);
    UI2_ColorCharsToText(segaNetPassField.buffer, 16, 16, 0, segaNetInfo.pass);
    UI2_ColorCharsToText(segaNetConfirmField.buffer, 16, 16, 0, confirm);
    UI2_ColorCharsToText(segaNetBirthField.buffer, 11, 11, 0, segaNetInfo.birth);
    UI2_ColorCharsToText(segaNetFirstNameField.buffer, 24, 24, 0, segaNetInfo.first);
    UI2_ColorCharsToText(segaNetLastNameField.buffer, 24, 24, 0, segaNetInfo.last);
    UI2_ColorCharsToText(segaNetAddressField.buffer, 32, 32, 0, segaNetInfo.addr);
    UI2_ColorCharsToText(segaNetAddress2Field.buffer, 32, 32, 0, segaNetInfo.addr2);
    UI2_ColorCharsToText(segaNetCityField.buffer, 24, 24, 0, segaNetInfo.city);
    UI2_ColorCharsToText(segaNetStateField.buffer, 3, 3, 0, segaNetInfo.state);
    UI2_ColorCharsToText(segaNetZipField.buffer, 16, 16, 0, segaNetInfo.zip);
    UI2_ColorCharsToText(segaNetEmailField.buffer, 28, 28, 0, segaNetInfo.email);
    UI2_ColorCharsToText(segaNetAreaCodeField.buffer, 4, 4, 0, segaNetInfo.area);
    UI2_ColorCharsToText(segaNetPhoneField.buffer, 8, 8, 0, segaNetInfo.phone);
    UI2_ColorCharsToText(segaNetOutsideField.buffer, 16, 16, 0, segaNetInfo.outside);
    UI2_ColorCharsToText(segaNetCallWaitField.buffer, 16, 16, 0, segaNetInfo.callwait);
    UI2_ColorCharsToText(segaNetLongDistField.buffer, 16, 16, 0, segaNetInfo.longdist);
    segaNetInfo.dialarea = segaNetDialAreaToggle.value;
    segaNetInfo.pulse = segaNetPulseToggle.value;
    if (!segaNetInfo.user[0]) {
        err = 5;
    } else if (strlen(segaNetInfo.user) < 5) {
        err = 5;
    } else if (!segaNetInfo.pass[0]) {
        err = 6;
    } else if (!confirm[0]) {
        err = 7;
    } else if (_slow_strcmp1(segaNetInfo.pass, confirm)) {
        err = 8;
    } else if (strlen(segaNetInfo.pass) < 6) {
        err = 6;
    } else if ((err = SegaNet_CheckBirthdate(segaNetInfo.birth)) != 0) {
    } else if (!segaNetInfo.first[0]) {
        err = 10;
    } else if (!segaNetInfo.last[0]) {
        err = 11;
    } else if (!segaNetInfo.addr[0]) {
        err = 12;
    } else if (!segaNetInfo.city[0]) {
        err = 13;
    } else if (!segaNetInfo.state[0] || strlen(segaNetInfo.state) > 2) {
        err = 14;
    } else if (!segaNetInfo.zip[0]) {
        err = 15;
    } else if (!segaNetInfo.area[0]) {
        err = 16;
    } else if (!segaNetInfo.phone[0]) {
        err = 17;
    } else {
        SegaNet_UpdateDialSummary();
        UI2_ColorCharsToText(segaNetSummaryField.buffer, 64, 64, 0, summary);
        p = strstr(summary, "800-***-****");
        if (!p || (p && p == summary)) {
            err = 18;
        }
    }
    if (err) {
        UI2_PopMenu(1, -1);
        SegaNet_ShowMessage(err, 100, 106, SegaNet_MessageAction);
    } else {
        UI2_PopMenu(1, -1);
        if (!segaNetAgreed) {
            SegaNet_ShowMessage(4, 103, 104, SegaNet_MessageAction);
        } else {
            SegaNet_MessageAction(106, 104);
        }
    }
}

static void err_0977a0(void)
{
    UI2_PopMenu(1, -1);
    SegaNet_ShowMessage(2, 101, 101, SegaNet_MessageAction);
}

static void SegaNet_FormAction(int id)
{
    if (id == 105) {
        err_0977a0();
    } else if (id == 108) {
        SegaNet_SubmitForm();
    }
}

static void SegaNet_UpdateFormHelp(void)
{
    char *text;

    text = segaNetHelp[segaNetFormFields[segaNetFormCursor].id];
    if (text && segaNetFormHelpBox.text != text) {
        segaNetFormHelpBox.text = text;
        UI2_InitHelpBox(&segaNetFormHelpBox);
    }
}

static int SegaNet_ToggleKey(toggle_t *t, int down, int key)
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

static int SegaNet_FormListKey(void *m, void *item, int down, int key)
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
        if (!segaNetFormScroll) {
            if (segaNetFormCursor > 0) {
            } else {
                break;
            }
            segaNetFormCursor--;
            UI2_PlaySound(uiSound_move);
            if (segaNetFormTop > segaNetFormCursor) {
                segaNetFormTop = segaNetFormCursor;
                segaNetFormScroll = -55;
            }
            SegaNet_UpdateFormHelp();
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
        if (!segaNetFormScroll) {
            if (segaNetFormCursor < 19) {
            segaNetFormCursor++;
            UI2_PlaySound(uiSound_move);
            top = segaNetFormCursor - 3;
            if (segaNetFormTop < top) {
                segaNetFormTop = top;
                segaNetFormScroll = 55;
            }
            SegaNet_UpdateFormHelp();
            } else {
                break;
            }
        }
        ret = 1;
        break;
    default:
        e = &segaNetFormFields[segaNetFormCursor];
        if (e->type == 103) {
            ret = MField_Key(e->data, down, key);
        } else if (e->type == 107) {
            ret = SegaNet_ToggleKey(e->data, down, key);
        }
        break;
    }
    return ret;
}

static void SegaNet_FormListDraw(item_t *item, int focus)
{
    unsigned int color;
    int cursor;
    char *label;
    float y;
    int i;
    int n;
    int style;
    entry_t *e;

    if (segaNetFormScroll > 0) {
        segaNetFormScroll -= cls.frametime * 0.001f * 150;
        if (segaNetFormScroll < 0) {
            segaNetFormScroll = 0;
        }
    } else if (segaNetFormScroll < 0) {
        segaNetFormScroll += cls.frametime * 0.001f * 150;
        if (segaNetFormScroll > 0) {
            segaNetFormScroll = 0;
        }
    }
    if (segaNetFormTop) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(100, 95, 220, 4, color & 0xffffff00, color, uiShader_white);
    UI2_DrawPicGradientH(320, 95, 220, 4, color, color & 0xffffff00, uiShader_white);
    if (segaNetFormTop + 4 < 20) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(100, 338, 220, 4, color & 0xffffff00, color, uiShader_white);
    UI2_DrawPicGradientH(320, 338, 220, 4, color, color & 0xffffff00, uiShader_white);
    if (segaNetFormScroll) {
        UI2_SetClipRect(0, 99, 640, 239);
    }
    y = item->y + segaNetFormScroll - 55;
    for (i = -1; i < 5; i++, y += 55.0f) {
        if (!segaNetFormScroll && (i < 0 || i > 3)) {
            continue;
        }
        n = segaNetFormTop + i;
        if (n >= 20) {
            break;
        }
        if (n < 0) {
            continue;
        }
        if (n == segaNetFormCursor && !segaNetFormScroll && focus) {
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
        e = &segaNetFormFields[n];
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
            SegaNet_DrawFieldBox(99, (int)(y + 23.0f), 26, 0x303050c0);
            MField_Draw(111, (int)(y + 25.0f), e->data, cursor);
            break;
        case 107:
            SegaNet_DrawFieldBox(99, (int)(y + 23.0f), 5, 0x303050c0);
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
    if (segaNetFormScroll) {
        UI2_SetClipRect(0, 0, 0, 0);
    }
}

static int SegaNet_FormCallback(item_t *item, int key)
{
    char *text;
    int ret;

    ret = -1;
    text = NULL;
    switch (item->id) {
    case 110:
        if (key == 101 || key == 102 || key == 100) {
        text = segaNetHelp[20];
        ret = 108;
        }
        break;
    case 105:
        if (key == 101) {
        segaNetFormCursor = segaNetFormTop + 3;
        SegaNet_UpdateFormHelp();
        ret = 110;
        } else if (key == 102) {
        segaNetFormCursor = segaNetFormTop;
        SegaNet_UpdateFormHelp();
        ret = 110;
        } else if (key == 103 || key == 104) {
        text = segaNetHelp[20];
        ret = 108;
        } else if (key == 100) {
        SegaNet_FormAction(105);
        }
        break;
    case 108:
        if (key == 101) {
        segaNetFormCursor = segaNetFormTop + 3;
        SegaNet_UpdateFormHelp();
        ret = 110;
        } else if (key == 102) {
        segaNetFormCursor = segaNetFormTop;
        SegaNet_UpdateFormHelp();
        ret = 110;
        } else if (key == 103 || key == 104) {
        text = segaNetHelp[19];
        ret = 105;
        } else if (key == 100) {
        SegaNet_FormAction(108);
        }
        break;
    }
    if (text) {
        segaNetFormHelpBox.text = text;
        UI2_InitHelpBox(&segaNetFormHelpBox);
    }
    return ret;
}

static void SegaNet_FormDraw(void)
{
    UI2_DrawPic(0, 0, 640, 480, 0x888888ff, uiShader_seganet7b);
    UI2_DrawPic(0, 0, 640, 480, 0x555555ff, uiShader_seganet_front);
    UI2_DrawTitle("REGISTER");
    UI2_DrawMenu(&segaNetFormMenu);
}

static int SegaNet_FormKey(void *item, int key)
{
    int ret;

    switch (key) {
    case 207:
    case 192:
    case 27:
        return 0;
    }
    ret = UI2_DefaultKey(&segaNetFormMenu, item, key);
    if (key && segaNetFormFields[segaNetFormCursor].data != &segaNetSummaryField) {
        SegaNet_UpdateDialSummary();
    }
    return ret;
}

static void SegaNet_ShowSaveMenu(void)
{
    dialinfo_t first;
    dialinfo_t second;
    int id;

    IMF_ReadConfig(0, &first);
    IMF_ReadConfig(1, &second);
    id = 113;
    if (second.user[0]) {
        Q_strncpyz(segaNetAccount2Name, second.user, 27);
    } else {
        id = 114;
        strcpy(segaNetAccount2Name, "EMPTY");
    }
    if (first.user[0]) {
        Q_strncpyz(segaNetAccount1Name, first.user, 27);
    } else {
        id = 113;
        strcpy(segaNetAccount1Name, "EMPTY");
    }
    segaNetSaveHelpBox.text = segaNetHelp[22];
    UI2_PushMenu(&segaNetSaveMenu, 0);
    UI2_SetCursorToId(&segaNetSaveMenu, id);
}

static void SegaNet_ShowNumbersMenu(void)
{
    char number[20];
    char name[24];
    int count;
    int i;
    unsigned char *p;
    unsigned int len;
    int n;

    segaNetNumberCount = 0;
    p = segaNetReply;
    if (!p) {
        goto done;
    }
    count = *p;
    if (!count) {
        goto done;
    }
    p++;
    segaNetNumbers = IMF_Malloc(count * 4);
    segaNetNumberNames = IMF_Malloc(count * 4);
    for (i = 0; i < count; i++) {
        len = *p;
        if (!len) {
            break;
        }
        p++;
        if (len >= 17) {
            n = 17;
        } else {
            n = len + 1;
        }
        Q_FilterString((char *)p, n, 0, number);
        p += len;
        len = *p;
        if (!len) {
            break;
        }
        p++;
        if (len > 21) {
            n = 21;
        } else if (len == 21) {
            n = 20;
        } else {
            n = len;
        }
        Q_FilterString((char *)p, n, 0, name);
        p += len;
        Q_strupr(name);
        segaNetNumbers[i] = CopyString(number);
        segaNetNumberNames[i] = CopyString(name);
        segaNetNumberCount++;
    }
done:
    if (segaNetReply) {
        IMF_Free(segaNetReply);
        segaNetReply = NULL;
    }
    if (!segaNetNumberCount) {
        SegaNet_ShowMessage(19, 100, 105, SegaNet_MessageAction);
        return;
    }
    UI2_PushMenu(&segaNetNumbersMenu, 0);
}

static void SegaNet_StartDial(void)
{
    regrequest_t req;
    int err;

    UI2_PushMenu(&segaNetDialMenu, 0);
    memset(&req, 0, sizeof(req));
    req.fields[0].text = segaNetInfo.user;
    req.fields[0].len = -1;
    req.fields[1].text = segaNetInfo.pass;
    req.fields[1].len = -1;
    req.fields[2].text = segaNetInfo.first;
    req.fields[2].len = -1;
    req.fields[3].text = segaNetInfo.last;
    req.fields[3].len = -1;
    req.fields[4].text = segaNetInfo.addr;
    req.fields[4].len = -1;
    req.fields[5].text = segaNetInfo.addr2;
    req.fields[5].len = -1;
    req.fields[6].text = segaNetInfo.city;
    req.fields[6].len = -1;
    req.fields[7].text = segaNetInfo.state;
    req.fields[7].len = -1;
    req.fields[9].text = segaNetInfo.zip;
    req.fields[9].len = -1;
    req.fields[10].text = segaNetInfo.email;
    req.fields[10].len = -1;
    req.fields[11].text = segaNetInfo.area;
    req.fields[11].len = -1;
    req.fields[12].text = segaNetInfo.phone;
    req.fields[12].len = -1;
    req.fields[13].text = segaNetInfo.birth;
    req.fields[13].len = -1;
    req.fields[14].text = segaNetInfo.callwait;
    req.fields[14].len = -1;
    req.fields[15].text = segaNetInfo.longdist;
    req.fields[15].len = -1;
    req.outside[0].text = segaNetInfo.outside;
    req.outside[0].len = -1;
    req.dialarea = segaNetInfo.dialarea;
    req.pulse = segaNetInfo.pulse;
    req.unknown160 = 0xc775;
    Q_FilterString(segaNetInfo.outside, 16, 2, segaNetInfo.outside);
    Q_FilterString(segaNetInfo.callwait, 16, 2, segaNetInfo.callwait);
    Q_FilterString(segaNetInfo.longdist, 16, 2, segaNetInfo.longdist);
    Q_FilterString(segaNetInfo.area, 4, 2, segaNetInfo.area);
    err = NG_SignupStart(&req);
    if (err < 0) {
        SegaNet_StopDial(err);
    }
}

void SegaNet_ShowMessage(int mode, int buttons, int arg, void (*action)(int id, int arg))
{
    char text[256];
    char error[256];
    char *msg;
    int len;
    char *s;
    int *ip;
    int c;

    segaNetMessageAction = action;
    segaNetMessageArg = arg;
    segaNetMessageScroll = 0;
    segaNetMessageOffset = 0;
    switch (mode) {
    case -10015:
    case -10014:
    case -10013:
        mode = 5;
        break;
    case -10017:
    case -10016:
        mode = 6;
        break;
    case -10018:
        mode = 10;
        break;
    case -10019:
        mode = 11;
        break;
    case -10020:
        mode = 12;
        break;
    case -10021:
        mode = 13;
        break;
    case -10023:
    case -10022:
        mode = 14;
        break;
    case -10025:
    case -10024:
        mode = 16;
        break;
    case -10027:
    case -10026:
        mode = 17;
        break;
    case -10029:
    case -10028:
        mode = 9;
        break;
    case -10031:
        mode = 20;
        break;
    case -10032:
        mode = 22;
        break;
    case -10033:
        mode = 21;
        break;
    case -10034:
        mode = 24;
        break;
    case -10035:
        mode = 23;
        break;
    case -10037:
    case -10036:
        mode = 25;
        break;
    }
    if (mode > 0) {
        segaNetMessageString = segaNetMessages[mode - 1];
    } else if (mode < 0) {
        if (segaNetReply) {
            ip = (int *)segaNetReply;
            mode = *ip;
            ip++;
            Q_FilterString((char *)ip, 256, 1, error);
            msg = error;
        } else {
            msg = "Please contact Customer\nService for assistance.";
        }
        Com_sprintf(text, 256, "SEGANET Error: %d\n%s", mode, msg);
        len = strlen(text);
        if (text[len - 1] == '\n') {
            text[len - 1] = 0;
        }
        len = strlen(text);
        if (text[len - 1] != '.' && (unsigned)len < 255) {
            text[len] = '.';
            text[len + 1] = 0;
        }
        segaNetMessageString = segaNetErrorText = IMF_CopyString(text);
        if (segaNetReply) {
            IMF_Free(segaNetReply);
            segaNetReply = NULL;
        }
        Q_WrapText(segaNetMessageString, strlen(segaNetMessageString) + 1, 28, segaNetMessageString);
    } else {
        return;
    }
    segaNetMessageLines = 1;
    s = segaNetMessageString;
    for (;;) {
        c = *s++;
        if (c == '\n') {
            segaNetMessageLines++;
        } else if (!c) {
            break;
        }
    }
    segaNetMessageItems[0] = &segaNetMessageBody;
    segaNetMessageMenu.count = 1;
    if (segaNetMessageLines > 7) {
        segaNetMessageBody.flags = 0;
    } else {
        segaNetMessageBody.flags = 16;
    }
    if (buttons == 100) {
        segaNetOkButton.id = 103;
        segaNetMessageItems[1] = &segaNetOkButton;
        segaNetMessageMenu.count++;
    } else {
        if (buttons == 102) {
            segaNetYesButton.id = 104;
            segaNetNoButton.id = 105;
        } else if (buttons == 101) {
            segaNetYesButton.id = 101;
            segaNetNoButton.id = 102;
        } else {
            segaNetYesButton.id = 106;
            segaNetNoButton.id = 107;
        }
        segaNetMessageItems[1] = &segaNetYesButton;
        segaNetMessageItems[2] = &segaNetNoButton;
        segaNetMessageMenu.count += 2;
    }
    UI2_PushMenu(&segaNetMessageMenu, 0);
}

static void SegaNet_ShowForm(void)
{
    UI2_PushMenu(&segaNetFormMenu, 0);
    segaNetFormCursor = 0;
    segaNetFormTop = 0;
    segaNetFormScroll = 0;
    UI2_SetCursorToId(&segaNetFormMenu, 110);
    SegaNet_UpdateFormHelp();
}

void SegaNet_Menu(void)
{
    int i;
    entry_t *e;

    UI2_RegisterShaders(segaNetShaders);
    segaNetReply = NULL;
    segaNetErrorText = NULL;
    segaNetNumberCount = 0;
    segaNetAgreed = 0;
    UI2_PushMenu(&segaNetRootMenu, 1);
    segaNetStackDepth = menuStackDepth;
    e = segaNetFormFields;
    for (i = 0; i < 20; i++, e++) {
        switch (e->type) {
        case 107:
            ((toggle_t *)e->data)->value = 0;
            break;
        case 103:
            MField_SetText(e->data, 0, "");
            break;
        }
    }
    MField_SetText(&segaNetLongDistField, 0, "1");
    SegaNet_ShowMessage(1, 101, 100, SegaNet_MessageAction);
}
