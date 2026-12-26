/* ui_seganet.c; the DC SegaNet sign-up: offer dialogs, registration form, access numbers, dial-up and account save. */
#ifdef __GNUC__
/* Host build only: the offer terms in g_8c107424 exceed the 509 characters C90 guarantees. */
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
    int unknown44;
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

extern clientStatic_t g_8c232be0;
extern int g_8c525aa0;
extern int g_8c525b6c;
extern int g_8c525c74;
extern int g_8c525c98;
extern int g_8c526984;
extern font_t g_8c10d320;
extern font_t g_8c10d3c0;
extern font_t g_8c10d6e0;
extern font_t g_8c10d708;
extern font_t g_8c10d7a8;
extern font_t g_8c10d898;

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
char *fn_8c06be50(const char *in, int size, int width, char *out);
int fn_8c06beae(const char *in, int size, int flags, char *out);
int fn_8c052f3c(int account, dialinfo_t *info);
int fn_8c052fdc(int account, dialinfo_t *info);
void *fn_8c053032(int size);
void fn_8c05307a(void *p);
char *fn_8c053088(const char *s);
void fn_8c05316c(void);
int fn_8c0c50b4(regrequest_t *req);
int fn_8c0c50f0(unsigned char **out);
void fn_8c0ab086(field_t *field, int a, char *text);
void fn_8c0ab132(int x, int y, field_t *field, int cursor);
int fn_8c0ab338(field_t *field, int down, int key);
void fn_8c0ada14(helpbox_t *box);
void fn_8c0adee0(char *title);
void fn_8c0adf18(menu_t *m);
int fn_8c0adfa0(menu_t *m, int id);
void fn_8c0ae066(menu_t *m, int id);
int fn_8c0ae092(menu_t *m, void *item, int key);
void fn_8c0ae4ec(int x, int y, int size, int color, int focus, char *text);
void fn_8c0ae612(int sound);
void fn_8c0ae69c(int a, int b);
void fn_8c0ae7a0(menu_t *m, int a);
void fn_8c0ae940(shaderinfo_t *shaders);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
void fn_8c0af296(int x, int y, int w, int h, unsigned int color, int shader);
void fn_8c0af39c(int x, int y, int w, int h, unsigned int color1, unsigned int color2, int shader);
void fn_8c0af64c(int x, int y, int w, int h);
void fn_8c0af764(short *field, int a, int b, int c, char *out);
void fn_8c0b46b4(char *text1, char *text2, int mode, int arg, void (*action)(int id, int arg));

static void (*g_8c51ea44)(int id, int arg);
static char *g_8c51ea48;
static int g_8c51ea4c;
static int g_8c51ea50;
static int g_8c51ea54;
static int g_8c51ea58;
static menu_t g_8c51ea5c;
static int g_8c51ea88;
static int g_8c51ea8c;
static int g_8c51ea90;
static int g_8c51ea94;
static int g_8c51ea98;
static int g_8c51ea9c;
static int g_8c51eaa0;
static int g_8c51eaa4;
static reginfo_t g_8c51eaa8;
static unsigned char *g_8c51ebcc;
static char *g_8c51ebd0;
static int g_8c51ebd4;
static int g_8c51ebd8;
static int g_8c51ebdc;
static char **g_8c51ebe0;
static char **g_8c51ebe4;
static int g_8c51ebe8;
static char g_8c51ebec[27];
static char g_8c51ec07[29];

static void fn_8c095f70(int id, int arg);
static void fn_8c09609e(int id, int arg);
static void fn_8c0960b6(void *ptr, int focus);
static int fn_8c096258(void *m, void *item, int down, int key);
static void fn_8c096352(item_t *item, int focus);
static int fn_8c0965a6(item_t *item, int key);
static void fn_8c0966cc(void);
static int fn_8c09670a(void *item, int key);
static void fn_8c096786(void);
static int fn_8c09678e(item_t *item, int key);
static void fn_8c09688c(void);
static int fn_8c096964(void *item, int key);
static void fn_8c096a42(void);
static int fn_8c096a6a(void *m, void *item, int down, int key);
static void fn_8c096b7e(item_t *item, int focus);
static int fn_8c096e50(item_t *item, int key);
static void fn_8c096f38(void);
static int fn_8c096f76(void *item, int key);
static int fn_8c096fda(item_t *item, int key);
static void fn_8c097038(void);
static int fn_8c097254(void *item, int key);
static int fn_8c0978cc(void *m, void *item, int down, int key);
static void fn_8c097a0e(item_t *item, int focus);
static int fn_8c097d7a(item_t *item, int key);
static void fn_8c097e7a(void);
static int fn_8c097eec(void *item, int key);
static void fn_8c097f4a(void);
static void fn_8c098050(void);
static void fn_8c0981ac(void);
void fn_8c098324(int mode, int buttons, int arg, void (*action)(int id, int arg));
static void fn_8c09858a(void);

static shaderinfo_t g_8c1073fc[] = {
    { &g_8c51ea9c, "ui/seganet/seganet5" },
    { &g_8c51eaa0, "ui/seganet/seganet7b" },
    { &g_8c51eaa4, "seganet_front" },
    { &g_8c525c98, "dreamcastlogo" },
    { NULL, NULL }
};
static char *g_8c107424[] = {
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
static char *g_8c107488[] = {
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
static field_t g_8c1074ec = { "CHOOSE YOUR USER NAME:", "", 0x3002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 17, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c10759c = { "CHOOSE YOUR PASSWORD:", "", 0x2042, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c10764c = { "CONFIRM YOUR PASSWORD:", "", 0x2042, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c1076fc = { "BIRTHDATE: (MM-DD-YYYY)", "", 0x2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 11, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c1077ac = { "FIRST NAME:", "", 0x2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 24, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c10785c = { "LAST NAME:", "", 0x2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 24, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c10790c = { "ADDRESS:", "", 0x2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 32, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c1079bc = { "ADDRESS LINE 2 (OPTIONAL):", "", 0x2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 32, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c107a6c = { "CITY:", "", 0x2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 24, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c107b1c = { "STATE:", "", 0xc002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 3, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c107bcc = { "ZIP CODE:", "", 0x2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c107c7c = { "EMAIL ADDRESS: (OPTIONAL)", "", 0x2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 28, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c107d2c = { "LOCAL AREA CODE:", "", 0x10002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 4, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c107ddc = { "HOME PHONE NUMBER:", "", 0x10002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 8, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c107e8c = { "OUTSIDE LINE PREFIX:", "", 0x20002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c107f3c = { "CALL WAITING PREFIX:", "", 0x20002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static field_t g_8c107fec = { "LONG DISTANCE PREFIX:", "", 0x20002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 16, 26, 0, { 0, 0 }, 0, { 0 } };
static toggle_t g_8c10809c = { "DIAL LOCAL AREA CODE:", 0 };
static toggle_t g_8c1080a4 = { "PULSE DIALING:", 0 };
static field_t g_8c1080ac = { "SUMMARY DIAL: (READ-ONLY)", NULL, 0x802, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, { 0, 0 }, 0, { 0 } };
static entry_t g_8c10815c[] = {
    { 103, 0, &g_8c1074ec },
    { 103, 1, &g_8c10759c },
    { 103, 2, &g_8c10764c },
    { 103, 3, &g_8c1076fc },
    { 103, 4, &g_8c1077ac },
    { 103, 5, &g_8c10785c },
    { 103, 6, &g_8c10790c },
    { 103, 7, &g_8c1079bc },
    { 103, 8, &g_8c107a6c },
    { 103, 9, &g_8c107b1c },
    { 103, 10, &g_8c107bcc },
    { 103, 11, &g_8c107c7c },
    { 103, 12, &g_8c107d2c },
    { 103, 13, &g_8c107ddc },
    { 103, 14, &g_8c107e8c },
    { 103, 15, &g_8c107f3c },
    { 103, 16, &g_8c107fec },
    { 107, 17, &g_8c10809c },
    { 107, 18, &g_8c1080a4 },
    { 103, 24, &g_8c1080ac },
};
static item_t g_8c10824c = { 105, 100, 240, 400, 0, (int (*)(void *, int))fn_8c0965a6, fn_8c096258, (void (*)(void *, int))fn_8c096352 };
static item_t g_8c10826c = { 105, 101, 210, 410, 1, (int (*)(void *, int))fn_8c0965a6, NULL, (void (*)(void *, int))fn_8c0960b6 };
static item_t g_8c10828c = { 105, 102, 430, 410, 1, (int (*)(void *, int))fn_8c0965a6, NULL, (void (*)(void *, int))fn_8c0960b6 };
static item_t g_8c1082ac = { 105, 103, 320, 410, 1, (int (*)(void *, int))fn_8c0965a6, NULL, (void (*)(void *, int))fn_8c0960b6 };
static void *g_8c1082cc[3] = { NULL, NULL, NULL };
static menu_t g_8c1082d8 = { 1, 0, g_8c1082cc, NULL, fn_8c0966cc, fn_8c09670a, 0, 0, 0, 0, 0 };
static item_t g_8c108304 = { 105, 110, 0, 112, 0, (int (*)(void *, int))fn_8c097d7a, fn_8c0978cc, (void (*)(void *, int))fn_8c097a0e };
static item_t g_8c108324 = { 104, 108, 210, 410, 1, (int (*)(void *, int))fn_8c097d7a, NULL, (void (*)(void *, int))fn_8c0960b6 };
static item_t g_8c108344 = { 105, 105, 430, 410, 1, (int (*)(void *, int))fn_8c097d7a, NULL, (void (*)(void *, int))fn_8c0960b6 };
static helpbox_t g_8c108364 = { 102, 109, 0, 365, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *g_8c1083a0[] = { &g_8c108304, &g_8c108324, &g_8c108344, &g_8c108364 };
static menu_t g_8c1083b0 = { 1, 4, g_8c1083a0, NULL, fn_8c097e7a, fn_8c097eec, 0, 0, 0, 0, 0 };
static item_t g_8c1083dc = { 104, 105, 320, 410, 1, (int (*)(void *, int))fn_8c096fda, NULL, (void (*)(void *, int))fn_8c0960b6 };
static void *g_8c1083fc[] = { &g_8c1083dc };
static menu_t g_8c108400 = { 1, 1, g_8c1083fc, NULL, fn_8c097038, fn_8c097254, 0, 0, 0, 0, 0 };
static item_t g_8c10842c = { 105, 111, 0, 156, 0, (int (*)(void *, int))fn_8c096e50, fn_8c096a6a, (void (*)(void *, int))fn_8c096b7e };
static item_t g_8c10844c = { 104, 112, 210, 410, 1, (int (*)(void *, int))fn_8c096e50, NULL, (void (*)(void *, int))fn_8c0960b6 };
static item_t g_8c10846c = { 105, 105, 430, 410, 1, (int (*)(void *, int))fn_8c096e50, NULL, (void (*)(void *, int))fn_8c0960b6 };
static helpbox_t g_8c10848c = { 102, 109, 0, 360, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *g_8c1084c8[] = { &g_8c10842c, &g_8c10844c, &g_8c10846c, &g_8c10848c };
static menu_t g_8c1084d8 = { 1, 4, g_8c1084c8, fn_8c096a42, fn_8c096f38, fn_8c096f76, 0, 0, 0, 0, 0 };
static item_t g_8c108504 = { 104, 113, 120, 410, 1, (int (*)(void *, int))fn_8c09678e, NULL, (void (*)(void *, int))fn_8c0960b6 };
static item_t g_8c108524 = { 104, 114, 320, 410, 1, (int (*)(void *, int))fn_8c09678e, NULL, (void (*)(void *, int))fn_8c0960b6 };
static item_t g_8c108544 = { 105, 105, 520, 410, 1, (int (*)(void *, int))fn_8c09678e, NULL, (void (*)(void *, int))fn_8c0960b6 };
static helpbox_t g_8c108564 = { 102, 109, 0, 342, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *g_8c1085a0[] = { &g_8c108504, &g_8c108524, &g_8c108544, &g_8c108564 };
static menu_t g_8c1085b0 = { 1, 4, g_8c1085a0, fn_8c096786, fn_8c09688c, fn_8c096964, 0, 0, 0, 0, 0 };

void fn_8c095d84(void)
{
    fn_8c098324(3, 102, 103, fn_8c095f70);
}

void fn_8c095d90(void)
{
    fn_8c098324(2, 101, 101, fn_8c095f70);
}

static void fn_8c095d9c(void)
{
    int i;

    for (i = 0; i < g_8c51ebe8; i++) {
        fn_8c05307a(g_8c51ebe0[i]);
        fn_8c05307a(g_8c51ebe4[i]);
    }
    if (g_8c51ebe8) {
        fn_8c05307a(g_8c51ebe0);
        fn_8c05307a(g_8c51ebe4);
        g_8c51ebe8 = 0;
    }
    g_8c525b6c = g_8c51ea88;
    fn_8c0ae69c(0, -1);
}

static void fn_8c095e06(int account)
{
    dialinfo_t info;
    char number[32];
    char area[32];
    char rest[32];
    char *phone;
    int len;

    memset(&info, 0, sizeof(info));
    fn_8c06beae(g_8c51ebe0[g_8c51ebd8], 32, 3, number);
    len = strlen(number);
    if (len == 10) {
        Q_strncpyz(area, number, 4);
        Q_strncpyz(rest, number + 3, 8);
        phone = va("(%s)%s", area, rest);
    } else if (len == 7) {
        phone = va("(%s)%s", g_8c51eaa8.area, number);
    } else {
        phone = g_8c51ebe0[g_8c51ebd8];
    }
    Q_strncpyz(info.phone, phone, 40);
    Q_strncpyz(info.callwait, g_8c51eaa8.callwait, 16);
    Q_strncpyz(info.outside, g_8c51eaa8.outside, 16);
    Q_strncpyz(info.longdist, g_8c51eaa8.longdist, 32);
    Q_strncpyz(info.area, g_8c51eaa8.area, 32);
    info.pulse = g_8c51eaa8.pulse;
    info.dialarea = g_8c51eaa8.dialarea;
    Q_strncpyz(info.user, va("%s@sega.net", g_8c51eaa8.user), 28);
    Q_strncpyz(info.pass, g_8c51eaa8.pass, 16);
    fn_8c052fdc(account, &info);
    g_8c526984 = account;
    fn_8c095d9c();
}

static void fn_8c095f70(int id, int arg)
{
    switch (arg) {
    case 100:
        if (id == 101) {
            fn_8c095d84();
        } else if (id == 102) {
            fn_8c095d90();
        }
        break;
    case 101:
        if (id == 101) {
            fn_8c095d9c();
        } else if (id == 102) {
            fn_8c095d84();
        }
        break;
    case 102:
        if (id == 101) {
            fn_8c0ae69c(1, -1);
            fn_8c095d9c();
        } else if (id == 102) {
        }
        break;
    case 103:
        if (id == 104) {
            fn_8c09858a();
        } else {
            fn_8c095d90();
        }
        break;
    case 104:
        if (id == 106) {
            g_8c51ea8c = 1;
            fn_8c0981ac();
        } else {
            fn_8c095d9c();
        }
        break;
    case 105:
    case 106:
        fn_8c09858a();
        break;
    case 107:
    case 108:
        if (id == 101) {
            fn_8c0ae69c(1, -1);
            fn_8c095e06(arg - 107);
        } else if (id == 102) {
        }
        break;
    }
}

static void fn_8c09609e(int id, int arg)
{
    if (id == 101) {
        id = 101;
    } else if (id == 100) {
        id = 102;
    } else {
        return;
    }
    fn_8c095f70(id, arg);
}

static void fn_8c0960b6(void *ptr, int focus)
{
    item_t *item;
    int x;
    int y;
    int size;
    char *text;

    item = ptr;
    x = item->x;
    y = item->y;
    if (item == &g_8c1082ac) {
        if (item->id == 103) {
            text = "OK";
            size = 4;
        } else {
            return;
        }
    } else if (item == &g_8c10826c) {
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
        if (item == &g_8c10828c) {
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
        } else if (item == &g_8c108344) {
            text = "CANCEL";
            size = 8;
        } else if (item == &g_8c108324) {
            text = "REGISTER";
            size = 8;
        } else if (item == &g_8c1083dc) {
            text = "CANCEL";
            size = 6;
        } else if (item == &g_8c10846c) {
            text = "CANCEL";
            size = 8;
        } else if (item == &g_8c10844c) {
            text = "CONTINUE";
            size = 8;
        } else if (item == &g_8c108504) {
            text = "SAVE TO 1";
            size = 9;
        } else if (item == &g_8c108524) {
            text = "SAVE TO 2";
            size = 9;
        } else if (item == &g_8c108544) {
            text = "CANCEL";
            size = 9;
        } else {
            return;
        }
    }
    fn_8c0ae4ec(x, y, size, 0x202020ff, focus, text);
}

static void fn_8c096214(int x, int y, int n, unsigned int color)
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
    fn_8c0aef24(x, y, &g_8c10d7a8, color, 2, buf);
}

static int fn_8c096258(void *m, void *item, int down, int key)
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
        if (!g_8c51ea54 && g_8c51ea58 < 0) {
            fn_8c0ae612(g_8c525c74);
            g_8c51ea54 = 30;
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
        if (!g_8c51ea54 && g_8c51ea58 > (7 - g_8c51ea50) * 30) {
            fn_8c0ae612(g_8c525c74);
            g_8c51ea54 = -30;
            if (g_8c51ea58 - 30 <= (7 - g_8c51ea50) * 30) {
                ret = 0;
            }
        }
        break;
    }
    return ret;
}

static void fn_8c096352(item_t *item, int focus)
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
    if (g_8c51ea54 > 0) {
        step = g_8c232be0.frametime * 0.001f * 150;
        if (step > g_8c51ea54) {
            step = g_8c51ea54;
        }
        g_8c51ea58 += step;
        g_8c51ea54 -= step;
    } else if (g_8c51ea54 < 0) {
        step = g_8c232be0.frametime * 0.001f * 150;
        if (step > -g_8c51ea54) {
            step = -g_8c51ea54;
        }
        g_8c51ea58 -= step;
        g_8c51ea54 += step;
    }
    if (g_8c51ea58 < 0) {
        color = 0x7080d0ff;
        if (focus) {
            style = 24;
        } else {
            style = 8;
        }
        fn_8c0aef24(320, 83, &g_8c10d898, color, style, "\x0b");
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(100, 125, 220, 4, color & 0xffffff00, color, g_8c525aa0);
    fn_8c0af39c(320, 125, 220, 4, color, color & 0xffffff00, g_8c525aa0);
    if (g_8c51ea58 > (7 - g_8c51ea50) * 30) {
        color = 0x7080d0ff;
        if (focus) {
            style = 24;
        } else {
            style = 8;
        }
        fn_8c0aef24(320, 349, &g_8c10d898, color, style, "\x0c");
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(100, 351, 220, 4, color & 0xffffff00, color, g_8c525aa0);
    fn_8c0af39c(320, 351, 220, 4, color, color & 0xffffff00, g_8c525aa0);
    fn_8c0af64c(0, 129, 640, 222);
    h = g_8c10d320.height * g_8c10d320.scale;
    if (g_8c51ea50 <= 7) {
        y = 240 - ((g_8c51ea50 - 1) * 30 + h) / 2;
    } else {
        y = g_8c51ea58 - (h + 180) / 2 + 240;
    }
    s = g_8c51ea48;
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
            fn_8c0aef24(320, y, &g_8c10d320, 0xa0a0a0ff, 9, line);
        }
        if (!c) {
            break;
        }
        y += 30;
    }
    fn_8c0af64c(0, 0, 0, 0);
}

static int fn_8c0965a6(item_t *item, int key)
{
    if (item->id == 100) {
        if (key != 100) {
        } else {
            fn_8c0adfa0(&g_8c1082d8, 1);
            return -1;
        }
    } else if (key == 101) {
        if (g_8c51ea50 > 7) {
            if (!g_8c51ea54 && g_8c51ea58 < 0) {
                g_8c51ea54 = 30;
            }
            return 100;
        } else {
            return -1;
        }
    } else if (key == 102) {
        return -1;
    } else if (key == 100) {
        fn_8c0ae612(g_8c525c74);
        fn_8c0ae69c(5, -1);
        if (g_8c51ebd0) {
            fn_8c05307a(g_8c51ebd0);
            g_8c51ebd0 = NULL;
        }
        if (g_8c51ea44) {
            g_8c51ea44(item->id, g_8c51ea4c);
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

static void fn_8c0966cc(void)
{
    fn_8c0af296(0, 0, 640, 480, 0x888888ff, g_8c51eaa0);
    fn_8c0af296(0, 0, 640, 480, 0x555555ff, g_8c51eaa4);
    fn_8c0adee0("SEGANET");
    fn_8c0adf18(&g_8c1082d8);
}

static int fn_8c09670a(void *item, int key)
{
    switch (key) {
    case 207:
    case 192:
    case 27:
        return 0;
    }
    return fn_8c0ae092(&g_8c1082d8, item, key);
}

static void fn_8c09673c(int id)
{
    if (id == 105) {
        fn_8c098324(2, 101, 102, fn_8c095f70);
    } else if (id == 113 || id == 114) {
        fn_8c0b46b4("SAVE ACCOUNT.", "ARE YOU SURE?", 1, id == 113 ? 107 : 108, fn_8c09609e);
    }
}

static void fn_8c096786(void)
{
    fn_8c0ada14(&g_8c108564);
}

static int fn_8c09678e(item_t *item, int key)
{
    char *text;
    int ret;

    text = NULL;
    ret = -1;
    switch (item->id) {
    case 113:
        if (key == 103) {
        text = g_8c107488[19];
        ret = 105;
        } else if (key == 104) {
        text = g_8c107488[23];
        ret = 114;
        } else if (key == 100) {
        fn_8c09673c(113);
        }
        break;
    case 114:
        if (key == 103) {
        text = g_8c107488[22];
        ret = 113;
        } else if (key == 104) {
        text = g_8c107488[19];
        ret = 105;
        } else if (key == 100) {
        fn_8c09673c(114);
        }
        break;
    case 105:
        if (key == 103) {
        text = g_8c107488[23];
        ret = 114;
        } else if (key == 104) {
        text = g_8c107488[22];
        ret = 113;
        } else if (key == 100) {
        fn_8c09673c(105);
        }
        break;
    }
    if (text) {
        g_8c108564.text = text;
        fn_8c0ada14(&g_8c108564);
    }
    return ret;
}

static void fn_8c09688c(void)
{
    fn_8c0af296(0, 0, 640, 480, 0x888888ff, g_8c51eaa0);
    fn_8c0af296(0, 0, 640, 480, 0x555555ff, g_8c51eaa4);
    fn_8c0adee0("SEGANET");
    fn_8c0aef24(320, 110, &g_8c10d320, 0x7080d0ff, 9, "SAVE NEW ACCOUNT");
    fn_8c0aef24(320, 130, &g_8c10d708, 0xa0a0a0ff, 8, va("%s@sega.net", g_8c51eaa8.user));
    fn_8c0aef24(111, 184, &g_8c10d6e0, 0x707070ff, 2, "DIAL-UP ACCOUNT 1:");
    fn_8c096214(99, 207, 26, 0x303050c0);
    fn_8c0aef24(111, 209, &g_8c10d6e0, 0x707070ff, 2, g_8c51ebec);
    fn_8c0aef24(111, 254, &g_8c10d6e0, 0x707070ff, 2, "DIAL-UP ACCOUNT 2:");
    fn_8c096214(99, 277, 26, 0x303050c0);
    fn_8c0aef24(111, 279, &g_8c10d6e0, 0x707070ff, 2, g_8c51ec07);
    fn_8c0adf18(&g_8c1085b0);
}

static int fn_8c096964(void *item, int key)
{
    switch (key) {
    case 207:
    case 192:
    case 27:
        return 0;
    }
    return fn_8c0ae092(&g_8c1085b0, item, key);
}

static void fn_8c096a14(int id)
{
    if (id == 105) {
        fn_8c098324(2, 101, 102, fn_8c095f70);
    } else if (id == 112) {
        fn_8c0ae69c(1, -1);
        fn_8c097f4a();
    }
}

static void fn_8c096a42(void)
{
    fn_8c0ae066(&g_8c1084d8, 111);
    g_8c51ebd4 = 0;
    g_8c51ebd8 = 0;
    g_8c51ebdc = 0;
    g_8c10848c.text = g_8c107488[21];
    fn_8c0ada14(&g_8c10848c);
}

static int fn_8c096a6a(void *m, void *item, int down, int key)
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
        if (!g_8c51ebdc) {
            if (g_8c51ebd8 > 0) {
            } else {
                break;
            }
            g_8c51ebd8--;
            fn_8c0ae612(g_8c525c74);
            if (g_8c51ebd4 > g_8c51ebd8) {
                g_8c51ebd4 = g_8c51ebd8;
                g_8c51ebdc = -25;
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
        if (!g_8c51ebdc) {
            if (g_8c51ebd8 < g_8c51ebe8 - 1) {
            g_8c51ebd8++;
            fn_8c0ae612(g_8c525c74);
            top = g_8c51ebd8 - 6;
            if (g_8c51ebd4 < top) {
                g_8c51ebd4 = top;
                g_8c51ebdc = 25;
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

static void fn_8c096b7e(item_t *item, int focus)
{
    unsigned int color;
    int style;
    float y;
    int i;
    int n;

    if (g_8c51ebdc > 0) {
        g_8c51ebdc -= g_8c232be0.frametime * 0.001f * 100;
        if (g_8c51ebdc < 0) {
            g_8c51ebdc = 0;
        }
    } else if (g_8c51ebdc < 0) {
        g_8c51ebdc += g_8c232be0.frametime * 0.001f * 100;
        if (g_8c51ebdc > 0) {
            g_8c51ebdc = 0;
        }
    }
    fn_8c0aef24(320, 115, &g_8c10d320, 0x7080d0ff, 9, "SELECT AN ACCESS NUMBER");
    if (g_8c51ebd4) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(100, 145, 220, 4, color & 0xffffff00, color, g_8c525aa0);
    fn_8c0af39c(320, 145, 220, 4, color, color & 0xffffff00, g_8c525aa0);
    if (g_8c51ebd4 + 7 < g_8c51ebe8) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(100, 331, 220, 4, color & 0xffffff00, color, g_8c525aa0);
    fn_8c0af39c(320, 331, 220, 4, color, color & 0xffffff00, g_8c525aa0);
    if (g_8c51ebdc) {
        fn_8c0af64c(0, 149, 640, 182);
    }
    for (i = -1, y = item->y + g_8c51ebdc - 25; i < 8; i++, y += 25.0f) {
        if (!g_8c51ebdc && (i < 0 || i > 6)) {
            continue;
        }
        n = g_8c51ebd4 + i;
        if (n >= g_8c51ebe8) {
            break;
        }
        if (n < 0) {
            continue;
        }
        if (n == g_8c51ebd8 && !g_8c51ebdc) {
            fn_8c0af39c(40, (int)(y + -2.0f), 280, 21, 0xff770000, 0xff770050, g_8c525aa0);
            fn_8c0af39c(320, (int)(y + -2.0f), 280, 21, 0xff770050, 0xff770000, g_8c525aa0);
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
        fn_8c0aef24(30, y, &g_8c10d6e0, color, style, g_8c51ebe4[n]);
        fn_8c0aef24(380, y, &g_8c10d6e0, color, style, g_8c51ebe0[n]);
    }
    if (g_8c51ebdc) {
        fn_8c0af64c(0, 0, 0, 0);
    }
}

static int fn_8c096e50(item_t *item, int key)
{
    char *text;
    int ret;

    text = NULL;
    ret = -1;
    switch (item->id) {
    case 111:
        if (key == 101 || key == 102 || key == 100) {
        text = g_8c107488[20];
        ret = 112;
        }
        break;
    case 105:
        if (key == 101) {
        g_8c51ebd8 = g_8c51ebd4 + 6;
        text = g_8c107488[21];
        ret = 111;
        } else if (key == 102) {
        g_8c51ebd8 = g_8c51ebd4;
        text = g_8c107488[21];
        ret = 111;
        } else if (key == 103 || key == 104) {
        text = g_8c107488[20];
        ret = 112;
        } else if (key == 100) {
        fn_8c096a14(105);
        }
        break;
    case 112:
        if (key == 101) {
        g_8c51ebd8 = g_8c51ebd4 + 6;
        text = g_8c107488[21];
        ret = 111;
        } else if (key == 102) {
        g_8c51ebd8 = g_8c51ebd4;
        text = g_8c107488[21];
        ret = 111;
        } else if (key == 103 || key == 104) {
        text = g_8c107488[19];
        ret = 105;
        } else if (key == 100) {
        fn_8c096a14(112);
        }
        break;
    }
    if (text) {
        g_8c10848c.text = text;
        fn_8c0ada14(&g_8c10848c);
    }
    return ret;
}

static void fn_8c096f38(void)
{
    fn_8c0af296(0, 0, 640, 480, 0x888888ff, g_8c51eaa0);
    fn_8c0af296(0, 0, 640, 480, 0x555555ff, g_8c51eaa4);
    fn_8c0adee0("SEGANET");
    fn_8c0adf18(&g_8c1084d8);
}

static int fn_8c096f76(void *item, int key)
{
    switch (key) {
    case 207:
    case 192:
    case 27:
        return 0;
    }
    return fn_8c0ae092(&g_8c1084d8, item, key);
}

static void fn_8c096fa8(int err)
{
    fn_8c0ae69c(1, -1);
    fn_8c05316c();
    switch (err) {
    case 0:
        fn_8c09858a();
        break;
    default:
        fn_8c098324(err, 100, 105, fn_8c095f70);
        break;
    }
}

static int fn_8c096fda(item_t *item, int key)
{
    if (item->id == 105 && key == 100) {
        fn_8c096fa8(0);
    }
    return -1;
}

static void fn_8c097038(void)
{
    char *text;
    int state;
    int t;

    fn_8c0af296(0, 0, 640, 480, 0xc0c0c0ff, g_8c51ea9c);
    fn_8c0af296(170, 80, 300, 300, 0x606060ff, g_8c525c98);
    state = fn_8c0c50f0(&g_8c51ebcc);
    if (state < 0) {
        fn_8c096fa8(state);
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
    fn_8c0aef24(320, 80, &g_8c10d3c0, 0xa0a0a0ff, 9, "Creating Account...");
    if (text) {
        fn_8c0aef24(320, 125, &g_8c10d3c0, 0xa0a0a0ff, 9, text);
    }
    if (g_8c108400.time) {
        t = (g_8c232be0.realtime - g_8c108400.time) / 1000;
    } else {
        t = 0;
    }
    fn_8c0aef24(320, 320, &g_8c10d3c0, 0xa0a0a0ff, 9, va("%2.2d:%2.2d", t / 60 % 60, t % 60));
    fn_8c0adf18(&g_8c108400);
    if (state == 10004) {
        fn_8c05316c();
        fn_8c0ae69c(1, -1);
        fn_8c098050();
    } else if (state == 19) {
        fn_8c096fa8(0);
    }
}

static int fn_8c097254(void *item, int key)
{
    switch (key) {
    case 207:
    case 192:
    case 27:
        return 0;
    }
    return fn_8c0ae092(&g_8c108400, item, key);
}

static void fn_8c097286(void)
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
    if (g_8c107e8c.buffer[0]) {
        fn_8c0af764(g_8c107e8c.buffer, 64, 64, 0, p);
        len = strlen(p);
        left -= len;
        p += len;
    }
    if (g_8c107f3c.buffer[0]) {
        fn_8c0af764(g_8c107f3c.buffer, left, left, 0, p);
        len = strlen(p);
        left -= len;
        p += len;
    }
    fn_8c0af764(g_8c107d2c.buffer, 4, 4, 0, area);
    if (!_slow_strcmp1(area, "800")) {
        if (!g_8c10809c.value) {
            area[0] = 0;
        }
    } else {
        if (g_8c107fec.buffer[0]) {
            fn_8c0af764(g_8c107fec.buffer, left, left, 0, p);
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
    fn_8c06beae(buf, 64, 2, prefix);
    if (prefix[0]) {
        sep = "-";
    } else {
        sep = "";
    }
    Com_sprintf(buf, 64, "%s%s***-****", prefix, sep);
    fn_8c0ab086(&g_8c1080ac, 0, buf);
}

static int fn_8c0973d4(char *s)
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

static void fn_8c097498(void)
{
    char confirm[16];
    char summary[64];
    char *p;
    int err;

    memset(&g_8c51eaa8, 0, sizeof(g_8c51eaa8));
    fn_8c0af764(g_8c1074ec.buffer, 17, 17, 0, g_8c51eaa8.user);
    fn_8c0af764(g_8c10759c.buffer, 16, 16, 0, g_8c51eaa8.pass);
    fn_8c0af764(g_8c10764c.buffer, 16, 16, 0, confirm);
    fn_8c0af764(g_8c1076fc.buffer, 11, 11, 0, g_8c51eaa8.birth);
    fn_8c0af764(g_8c1077ac.buffer, 24, 24, 0, g_8c51eaa8.first);
    fn_8c0af764(g_8c10785c.buffer, 24, 24, 0, g_8c51eaa8.last);
    fn_8c0af764(g_8c10790c.buffer, 32, 32, 0, g_8c51eaa8.addr);
    fn_8c0af764(g_8c1079bc.buffer, 32, 32, 0, g_8c51eaa8.addr2);
    fn_8c0af764(g_8c107a6c.buffer, 24, 24, 0, g_8c51eaa8.city);
    fn_8c0af764(g_8c107b1c.buffer, 3, 3, 0, g_8c51eaa8.state);
    fn_8c0af764(g_8c107bcc.buffer, 16, 16, 0, g_8c51eaa8.zip);
    fn_8c0af764(g_8c107c7c.buffer, 28, 28, 0, g_8c51eaa8.email);
    fn_8c0af764(g_8c107d2c.buffer, 4, 4, 0, g_8c51eaa8.area);
    fn_8c0af764(g_8c107ddc.buffer, 8, 8, 0, g_8c51eaa8.phone);
    fn_8c0af764(g_8c107e8c.buffer, 16, 16, 0, g_8c51eaa8.outside);
    fn_8c0af764(g_8c107f3c.buffer, 16, 16, 0, g_8c51eaa8.callwait);
    fn_8c0af764(g_8c107fec.buffer, 16, 16, 0, g_8c51eaa8.longdist);
    g_8c51eaa8.dialarea = g_8c10809c.value;
    g_8c51eaa8.pulse = g_8c1080a4.value;
    if (!g_8c51eaa8.user[0]) {
        err = 5;
    } else if (strlen(g_8c51eaa8.user) < 5) {
        err = 5;
    } else if (!g_8c51eaa8.pass[0]) {
        err = 6;
    } else if (!confirm[0]) {
        err = 7;
    } else if (_slow_strcmp1(g_8c51eaa8.pass, confirm)) {
        err = 8;
    } else if (strlen(g_8c51eaa8.pass) < 6) {
        err = 6;
    } else if ((err = fn_8c0973d4(g_8c51eaa8.birth)) != 0) {
    } else if (!g_8c51eaa8.first[0]) {
        err = 10;
    } else if (!g_8c51eaa8.last[0]) {
        err = 11;
    } else if (!g_8c51eaa8.addr[0]) {
        err = 12;
    } else if (!g_8c51eaa8.city[0]) {
        err = 13;
    } else if (!g_8c51eaa8.state[0] || strlen(g_8c51eaa8.state) > 2) {
        err = 14;
    } else if (!g_8c51eaa8.zip[0]) {
        err = 15;
    } else if (!g_8c51eaa8.area[0]) {
        err = 16;
    } else if (!g_8c51eaa8.phone[0]) {
        err = 17;
    } else {
        fn_8c097286();
        fn_8c0af764(g_8c1080ac.buffer, 64, 64, 0, summary);
        p = strstr(summary, "800-***-****");
        if (!p || (p && p == summary)) {
            err = 18;
        }
    }
    if (err) {
        fn_8c0ae69c(1, -1);
        fn_8c098324(err, 100, 106, fn_8c095f70);
    } else {
        fn_8c0ae69c(1, -1);
        if (!g_8c51ea8c) {
            fn_8c098324(4, 103, 104, fn_8c095f70);
        } else {
            fn_8c095f70(106, 104);
        }
    }
}

static void err_0977a0(void)
{
    fn_8c0ae69c(1, -1);
    fn_8c098324(2, 101, 101, fn_8c095f70);
}

static void fn_8c0977a0(int id)
{
    if (id == 105) {
        err_0977a0();
    } else if (id == 108) {
        fn_8c097498();
    }
}

static void fn_8c0977cc(void)
{
    char *text;

    text = g_8c107488[g_8c10815c[g_8c51ea94].id];
    if (text && g_8c108364.text != text) {
        g_8c108364.text = text;
        fn_8c0ada14(&g_8c108364);
    }
}

static int fn_8c097830(toggle_t *t, int down, int key)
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
        fn_8c0ae612(g_8c525c74);
        return 1;
    }
    return 0;
}

static int fn_8c0978cc(void *m, void *item, int down, int key)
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
        if (!g_8c51ea98) {
            if (g_8c51ea94 > 0) {
            } else {
                break;
            }
            g_8c51ea94--;
            fn_8c0ae612(g_8c525c74);
            if (g_8c51ea90 > g_8c51ea94) {
                g_8c51ea90 = g_8c51ea94;
                g_8c51ea98 = -55;
            }
            fn_8c0977cc();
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
        if (!g_8c51ea98) {
            if (g_8c51ea94 < 19) {
            g_8c51ea94++;
            fn_8c0ae612(g_8c525c74);
            top = g_8c51ea94 - 3;
            if (g_8c51ea90 < top) {
                g_8c51ea90 = top;
                g_8c51ea98 = 55;
            }
            fn_8c0977cc();
            } else {
                break;
            }
        }
        ret = 1;
        break;
    default:
        e = &g_8c10815c[g_8c51ea94];
        if (e->type == 103) {
            ret = fn_8c0ab338(e->data, down, key);
        } else if (e->type == 107) {
            ret = fn_8c097830(e->data, down, key);
        }
        break;
    }
    return ret;
}

static void fn_8c097a0e(item_t *item, int focus)
{
    unsigned int color;
    int cursor;
    char *label;
    float y;
    int i;
    int n;
    int style;
    entry_t *e;

    if (g_8c51ea98 > 0) {
        g_8c51ea98 -= g_8c232be0.frametime * 0.001f * 150;
        if (g_8c51ea98 < 0) {
            g_8c51ea98 = 0;
        }
    } else if (g_8c51ea98 < 0) {
        g_8c51ea98 += g_8c232be0.frametime * 0.001f * 150;
        if (g_8c51ea98 > 0) {
            g_8c51ea98 = 0;
        }
    }
    if (g_8c51ea90) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(100, 95, 220, 4, color & 0xffffff00, color, g_8c525aa0);
    fn_8c0af39c(320, 95, 220, 4, color, color & 0xffffff00, g_8c525aa0);
    if (g_8c51ea90 + 4 < 20) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(100, 338, 220, 4, color & 0xffffff00, color, g_8c525aa0);
    fn_8c0af39c(320, 338, 220, 4, color, color & 0xffffff00, g_8c525aa0);
    if (g_8c51ea98) {
        fn_8c0af64c(0, 99, 640, 239);
    }
    y = item->y + g_8c51ea98 - 55;
    for (i = -1; i < 5; i++, y += 55.0f) {
        if (!g_8c51ea98 && (i < 0 || i > 3)) {
            continue;
        }
        n = g_8c51ea90 + i;
        if (n >= 20) {
            break;
        }
        if (n < 0) {
            continue;
        }
        if (n == g_8c51ea94 && !g_8c51ea98 && focus) {
            color = 0xff7700ff;
            style = 16;
            cursor = 1;
            fn_8c0af39c(80, (int)(y + -2.0f), 80, 21, 0xff770000, 0xff770050, g_8c525aa0);
            fn_8c0af39c(160, (int)(y + -2.0f), 250, 21, 0xff770050, 0xff770000, g_8c525aa0);
        } else {
            color = 0x707070ff;
            style = 0;
            cursor = 0;
        }
        e = &g_8c10815c[n];
        switch (e->type) {
        case 103:
            label = ((field_t *)e->data)->label;
            break;
        case 107:
            label = ((toggle_t *)e->data)->label;
            break;
        }
        fn_8c0aef24(111, y, &g_8c10d6e0, color, style | 2, label);
        switch (e->type) {
        case 103:
            fn_8c096214(99, (int)(y + 23.0f), 26, 0x303050c0);
            fn_8c0ab132(111, (int)(y + 25.0f), e->data, cursor);
            break;
        case 107:
            fn_8c096214(99, (int)(y + 23.0f), 5, 0x303050c0);
            if (!((toggle_t *)e->data)->value) {
                fn_8c0aef24(111, (int)(y + 25.0f), &g_8c10d6e0, -1, 2, "\x8d");
                fn_8c0aef24(131, (int)(y + 25.0f), &g_8c10d6e0, color, 2, "OFF");
            } else {
                fn_8c0aef24(111, (int)(y + 25.0f), &g_8c10d6e0, -1, 2, "\x8c");
                fn_8c0aef24(131, (int)(y + 25.0f), &g_8c10d6e0, color, 2, "ON");
            }
            break;
        }
    }
    if (g_8c51ea98) {
        fn_8c0af64c(0, 0, 0, 0);
    }
}

static int fn_8c097d7a(item_t *item, int key)
{
    char *text;
    int ret;

    ret = -1;
    text = NULL;
    switch (item->id) {
    case 110:
        if (key == 101 || key == 102 || key == 100) {
        text = g_8c107488[20];
        ret = 108;
        }
        break;
    case 105:
        if (key == 101) {
        g_8c51ea94 = g_8c51ea90 + 3;
        fn_8c0977cc();
        ret = 110;
        } else if (key == 102) {
        g_8c51ea94 = g_8c51ea90;
        fn_8c0977cc();
        ret = 110;
        } else if (key == 103 || key == 104) {
        text = g_8c107488[20];
        ret = 108;
        } else if (key == 100) {
        fn_8c0977a0(105);
        }
        break;
    case 108:
        if (key == 101) {
        g_8c51ea94 = g_8c51ea90 + 3;
        fn_8c0977cc();
        ret = 110;
        } else if (key == 102) {
        g_8c51ea94 = g_8c51ea90;
        fn_8c0977cc();
        ret = 110;
        } else if (key == 103 || key == 104) {
        text = g_8c107488[19];
        ret = 105;
        } else if (key == 100) {
        fn_8c0977a0(108);
        }
        break;
    }
    if (text) {
        g_8c108364.text = text;
        fn_8c0ada14(&g_8c108364);
    }
    return ret;
}

static void fn_8c097e7a(void)
{
    fn_8c0af296(0, 0, 640, 480, 0x888888ff, g_8c51eaa0);
    fn_8c0af296(0, 0, 640, 480, 0x555555ff, g_8c51eaa4);
    fn_8c0adee0("REGISTER");
    fn_8c0adf18(&g_8c1083b0);
}

static int fn_8c097eec(void *item, int key)
{
    int ret;

    switch (key) {
    case 207:
    case 192:
    case 27:
        return 0;
    }
    ret = fn_8c0ae092(&g_8c1083b0, item, key);
    if (key && g_8c10815c[g_8c51ea94].data != &g_8c1080ac) {
        fn_8c097286();
    }
    return ret;
}

static void fn_8c097f4a(void)
{
    dialinfo_t first;
    dialinfo_t second;
    int id;

    fn_8c052f3c(0, &first);
    fn_8c052f3c(1, &second);
    id = 113;
    if (second.user[0]) {
        Q_strncpyz(g_8c51ec07, second.user, 27);
    } else {
        id = 114;
        strcpy(g_8c51ec07, "EMPTY");
    }
    if (first.user[0]) {
        Q_strncpyz(g_8c51ebec, first.user, 27);
    } else {
        id = 113;
        strcpy(g_8c51ebec, "EMPTY");
    }
    g_8c108564.text = g_8c107488[22];
    fn_8c0ae7a0(&g_8c1085b0, 0);
    fn_8c0ae066(&g_8c1085b0, id);
}

static void fn_8c098050(void)
{
    char number[20];
    char name[24];
    int count;
    int i;
    unsigned char *p;
    unsigned int len;
    int n;

    g_8c51ebe8 = 0;
    p = g_8c51ebcc;
    if (!p) {
        goto done;
    }
    count = *p;
    if (!count) {
        goto done;
    }
    p++;
    g_8c51ebe0 = fn_8c053032(count * 4);
    g_8c51ebe4 = fn_8c053032(count * 4);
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
        fn_8c06beae((char *)p, n, 0, number);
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
        fn_8c06beae((char *)p, n, 0, name);
        p += len;
        Q_strupr(name);
        g_8c51ebe0[i] = CopyString(number);
        g_8c51ebe4[i] = CopyString(name);
        g_8c51ebe8++;
    }
done:
    if (g_8c51ebcc) {
        fn_8c05307a(g_8c51ebcc);
        g_8c51ebcc = NULL;
    }
    if (!g_8c51ebe8) {
        fn_8c098324(19, 100, 105, fn_8c095f70);
        return;
    }
    fn_8c0ae7a0(&g_8c1084d8, 0);
}

static void fn_8c0981ac(void)
{
    regrequest_t req;
    int err;

    fn_8c0ae7a0(&g_8c108400, 0);
    memset(&req, 0, sizeof(req));
    req.fields[0].text = g_8c51eaa8.user;
    req.fields[0].len = -1;
    req.fields[1].text = g_8c51eaa8.pass;
    req.fields[1].len = -1;
    req.fields[2].text = g_8c51eaa8.first;
    req.fields[2].len = -1;
    req.fields[3].text = g_8c51eaa8.last;
    req.fields[3].len = -1;
    req.fields[4].text = g_8c51eaa8.addr;
    req.fields[4].len = -1;
    req.fields[5].text = g_8c51eaa8.addr2;
    req.fields[5].len = -1;
    req.fields[6].text = g_8c51eaa8.city;
    req.fields[6].len = -1;
    req.fields[7].text = g_8c51eaa8.state;
    req.fields[7].len = -1;
    req.fields[9].text = g_8c51eaa8.zip;
    req.fields[9].len = -1;
    req.fields[10].text = g_8c51eaa8.email;
    req.fields[10].len = -1;
    req.fields[11].text = g_8c51eaa8.area;
    req.fields[11].len = -1;
    req.fields[12].text = g_8c51eaa8.phone;
    req.fields[12].len = -1;
    req.fields[13].text = g_8c51eaa8.birth;
    req.fields[13].len = -1;
    req.fields[14].text = g_8c51eaa8.callwait;
    req.fields[14].len = -1;
    req.fields[15].text = g_8c51eaa8.longdist;
    req.fields[15].len = -1;
    req.outside[0].text = g_8c51eaa8.outside;
    req.outside[0].len = -1;
    req.dialarea = g_8c51eaa8.dialarea;
    req.pulse = g_8c51eaa8.pulse;
    req.unknown160 = 0xc775;
    fn_8c06beae(g_8c51eaa8.outside, 16, 2, g_8c51eaa8.outside);
    fn_8c06beae(g_8c51eaa8.callwait, 16, 2, g_8c51eaa8.callwait);
    fn_8c06beae(g_8c51eaa8.longdist, 16, 2, g_8c51eaa8.longdist);
    fn_8c06beae(g_8c51eaa8.area, 4, 2, g_8c51eaa8.area);
    err = fn_8c0c50b4(&req);
    if (err < 0) {
        fn_8c096fa8(err);
    }
}

void fn_8c098324(int mode, int buttons, int arg, void (*action)(int id, int arg))
{
    char text[256];
    char error[256];
    char *msg;
    int len;
    char *s;
    int *ip;
    int c;

    g_8c51ea44 = action;
    g_8c51ea4c = arg;
    g_8c51ea54 = 0;
    g_8c51ea58 = 0;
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
        g_8c51ea48 = g_8c107424[mode - 1];
    } else if (mode < 0) {
        if (g_8c51ebcc) {
            ip = (int *)g_8c51ebcc;
            mode = *ip;
            ip++;
            fn_8c06beae((char *)ip, 256, 1, error);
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
        g_8c51ea48 = g_8c51ebd0 = fn_8c053088(text);
        if (g_8c51ebcc) {
            fn_8c05307a(g_8c51ebcc);
            g_8c51ebcc = NULL;
        }
        fn_8c06be50(g_8c51ea48, strlen(g_8c51ea48) + 1, 28, g_8c51ea48);
    } else {
        return;
    }
    g_8c51ea50 = 1;
    s = g_8c51ea48;
    for (;;) {
        c = *s++;
        if (c == '\n') {
            g_8c51ea50++;
        } else if (!c) {
            break;
        }
    }
    g_8c1082cc[0] = &g_8c10824c;
    g_8c1082d8.count = 1;
    if (g_8c51ea50 > 7) {
        g_8c10824c.flags = 0;
    } else {
        g_8c10824c.flags = 16;
    }
    if (buttons == 100) {
        g_8c1082ac.id = 103;
        g_8c1082cc[1] = &g_8c1082ac;
        g_8c1082d8.count++;
    } else {
        if (buttons == 102) {
            g_8c10826c.id = 104;
            g_8c10828c.id = 105;
        } else if (buttons == 101) {
            g_8c10826c.id = 101;
            g_8c10828c.id = 102;
        } else {
            g_8c10826c.id = 106;
            g_8c10828c.id = 107;
        }
        g_8c1082cc[1] = &g_8c10826c;
        g_8c1082cc[2] = &g_8c10828c;
        g_8c1082d8.count += 2;
    }
    fn_8c0ae7a0(&g_8c1082d8, 0);
}

static void fn_8c09858a(void)
{
    fn_8c0ae7a0(&g_8c1083b0, 0);
    g_8c51ea94 = 0;
    g_8c51ea90 = 0;
    g_8c51ea98 = 0;
    fn_8c0ae066(&g_8c1083b0, 110);
    fn_8c0977cc();
}

void fn_8c0985b0(void)
{
    int i;
    entry_t *e;

    fn_8c0ae940(g_8c1073fc);
    g_8c51ebcc = NULL;
    g_8c51ebd0 = NULL;
    g_8c51ebe8 = 0;
    g_8c51ea8c = 0;
    fn_8c0ae7a0(&g_8c51ea5c, 1);
    g_8c51ea88 = g_8c525b6c;
    e = g_8c10815c;
    for (i = 0; i < 20; i++, e++) {
        switch (e->type) {
        case 107:
            ((toggle_t *)e->data)->value = 0;
            break;
        case 103:
            fn_8c0ab086(e->data, 0, "");
            break;
        }
    }
    fn_8c0ab086(&g_8c107fec, 0, "1");
    fn_8c098324(1, 101, 100, fn_8c095f70);
}
