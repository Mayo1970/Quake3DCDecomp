/* VMU LCD images, the VMU beep, and saves through the Shinobi bu library. */
#define NULL ((void *)0)
#define SAVE_SIZE sizeof(saveData_t)
#define SAVE_MAGIC 0x226842e3
#define MAX_IMAGES 60

typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;

#define pdTmrAlarm fn_8c11d59c

typedef struct {
    Uint16 year;
    Uint8 month;
    Uint8 day;
    Uint8 hour;
    Uint8 minute;
    Uint8 second;
    Uint8 dayofweek;
} BUS_TIME;

typedef struct {
    Uint8 volume[32];
    Uint16 total_blocks;
    Uint16 total_user_blocks;
    Uint16 free_blocks;
    Uint16 free_user_blocks;
    Uint16 total_exe_blocks;
    Uint16 free_exe_blocks;
    Uint16 block_size;
    Uint16 icon_no;
    BUS_TIME time;
} BUS_DISKINFO;

typedef struct {
    char vms_comment[18];
    char btr_comment[34];
    Uint8 game_name[16];
    void *icon_palette;
    void *icon_data;
    Uint16 icon_num;
    Uint16 icon_speed;
    void *visual_data;
    Uint16 visual_type;
    Uint16 reserved;
    void *save_data;
    Uint32 save_size;
} BUS_BACKUPFILEHEADER;

typedef struct {
    Uint16 year;
    Uint8 month;
    Uint8 day;
    Uint8 hour;
    Uint8 minute;
    Uint8 second;
    Uint8 dayofweek;
    Uint8 ageofmoon;
} SYS_RTC_DATE;

typedef struct {
    int magic;
    int checksum;
    char data[12020];
} saveData_t;

typedef struct {
    int time;
    int mounted;
    int beeping;
    int error;
    int count;
    int max;
    int op;
    BUS_DISKINFO disk;
} vmuDrive_t;

typedef struct {
    short width;
    short height;
    char data[1];
} vmuImage_t;

typedef struct {
    char name[24];
    vmuImage_t *image;
} vmuImageSlot_t;

saveData_t *g_8c2e2504;
vmuDrive_t *g_8c2e2508;
int g_8c2e250c;
void *g_8c2e2510;
void *g_8c2e2514;
vmuImageSlot_t g_8c2e2518[MAX_IMAGES];
int g_8c2e2ba8;

extern int g_8c1010c0[4];
extern int com_frameTime;

Sint32 buGetDiskInfo(Sint32 drive, BUS_DISKINFO *info);
Sint32 buAnalyzeBackupFileImage(BUS_BACKUPFILEHEADER *hdr, const void *buf);
void buSetCompleteCallback(Sint32 (*func)(Sint32, Sint32, Sint32, Uint32));
void buSetProgressCallback(Sint32 (*func)(Sint32, Sint32, Sint32, Sint32));
Sint32 buGetFileSize(Sint32 drive, const char *fname);
Sint32 buLoadFile(Sint32 drive, const char *fname, void *buf, Uint32 nblock);
Sint32 buMakeBackupFileImage(void *buf, const BUS_BACKUPFILEHEADER *hdr);
Sint32 buSaveFile(Sint32 drive, const char *fname, const void *buf,
                  Uint32 nblock, BUS_TIME *time, Uint32 flag);
Sint32 buCalcBackupFileSize(Uint32 inum, Uint32 vtype, Uint32 size);
Sint32 buInit(Sint32 capacity, Sint32 drive_mask, void *work, void (*func)(void));
Sint32 buExit(void);
Sint32 syRtcGetDate(SYS_RTC_DATE *date);
Sint32 syRtcInit(void);
void syRtcFinish(void);
Sint32 pdTmrAlarm(Uint32 port, Uint8 *data);
Sint32 pdVmsLcdIsReady(Uint32 port);
Sint32 pdLcdGetDirection(Uint32 port);
Sint32 pdVmsLcdWrite(Uint32 port, void *data, Uint32 flag);

void *memset(void *dst, int c, unsigned long n);
void fn_8c055d78(void *dst, const void *src, unsigned long n);
char *_builtin_strcpy(char *dst, const char *src);
#define strcpy _builtin_strcpy
unsigned long strlen(const char *s);
int Q_stricmp(const char *a, const char *b);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
void *Hunk_Alloc(int size, const char *name);
int FS_FOpenFileRead(const char *name, int *f, int unique);
int FS_Read(void *buf, int len, int f);
void FS_FCloseFile(int f);

void fn_8c05380e(int drive, int on);
void *fn_8c053b6c(int handle);
int fn_8c053a68(const char *name, int temp);

static int fn_8c0532e0(void)
{
    int save;
    int sum;
    int i;
    Uint8 *p;

    save = g_8c2e2504->checksum;
    g_8c2e2504->checksum = 0;
    sum = 0;
    p = (Uint8 *)g_8c2e2504;
    for (i = 0; (unsigned long)i < SAVE_SIZE; i++) {
        sum += *p;
        p++;
    }
    g_8c2e2504->checksum = save;
    if (sum == 0 || sum == -1) {
        sum = 1;
    }
    return sum;
}

Sint32 fn_8c053322(Sint32 drive, Sint32 op, Sint32 stat, Uint32 param)
{
    Uint32 size;
    Sint32 err;
    int sum;
    BUS_BACKUPFILEHEADER hdr;
    vmuDrive_t *d;
    int event = op;

    (void)param;
    d = &g_8c2e2508[drive];
    if (d->beeping) {
        fn_8c05380e(drive, 0);
        d->beeping = 0;
    }
    switch (event) {
    case 1:
        if (stat == 0) {
            err = buGetDiskInfo(drive, &d->disk);
            if (err == 0) {
                d->mounted = 1;
            }
            d->time = com_frameTime;
            d->error = 0;
        }
        break;
    case 2:
        memset(d, 0, sizeof(*d));
        break;
    case 11:
        buGetDiskInfo(drive, &d->disk);
        if (stat == (Sint32)0xffffff05) {
            stat = 0;
        }
        d->error = stat;
        stat = buAnalyzeBackupFileImage(&hdr, g_8c2e2514);
        size = SAVE_SIZE;
        if (stat == 0 && hdr.save_size == size) {
            fn_8c055d78(g_8c2e2504, hdr.save_data, size);
        }
        sum = fn_8c0532e0();
        if (g_8c2e2504->magic != SAVE_MAGIC || g_8c2e2504->checksum != sum) {
            memset(g_8c2e2504, 0, size);
            g_8c2e2504->magic = SAVE_MAGIC;
        }
        break;
    default:
        d->error = stat;
        buGetDiskInfo(drive, &d->disk);
        break;
    }
    d->op = 0;
    return 0;
}

Sint32 fn_8c053432(Sint32 drive, Sint32 op, Sint32 count, Sint32 max)
{
    vmuDrive_t *d;

    d = &g_8c2e2508[drive];
    d->count = count;
    d->max = max;
    d->op = op;
    switch (op) {
    case 1:
    case 11:
    case 12:
        if (count == 1) {
            fn_8c05380e(drive, 1);
            d->beeping = 1;
        }
        break;
    }
    return 0;
}

void fn_8c053470(void)
{
    buSetCompleteCallback(fn_8c053322);
    buSetProgressCallback(fn_8c053432);
}

int fn_8c053482(int drive)
{
    int size;

    size = buGetFileSize(drive, "QUAKE3_ARENA");
    if (size == g_8c2e250c / 512) {
        return 0;
    }
    return size;
}

int fn_8c0534f0(int drive)
{
    int err;

    memset(g_8c2e2504, 0, SAVE_SIZE);
    if (fn_8c053482(drive) == 0) {
        err = buLoadFile(drive, "QUAKE3_ARENA", g_8c2e2514, 0);
    } else {
        err = 0xffff0000;
    }
    if (err == 0) {
        err = 0;
    } else {
        err = -1;
        g_8c2e2504->magic = SAVE_MAGIC;
    }
    return err;
}

int fn_8c053538(int drive)
{
    SYS_RTC_DATE date;
    BUS_TIME time;
    BUS_BACKUPFILEHEADER hdr;
    char blank[544];
    char *icon;
    int n;

    g_8c2e2504->magic = SAVE_MAGIC;
    g_8c2e2504->checksum = fn_8c0532e0();
    memset(g_8c2e2514, 0, g_8c2e250c);
    memset(&hdr, 0, sizeof(hdr));
    icon = (char *)fn_8c053b6c(g_8c2e2ba8);
    if (icon == NULL) {
        memset(blank, 0, sizeof(blank));
        icon = blank;
    }
    strcpy(hdr.vms_comment, "Quake III Arena");
    strcpy(hdr.btr_comment, hdr.vms_comment);
    hdr.icon_num = 1;
    hdr.icon_speed = 1;
    hdr.icon_data = icon;
    hdr.icon_palette = icon + 512;
    hdr.save_data = g_8c2e2504;
    hdr.save_size = SAVE_SIZE;
    n = buMakeBackupFileImage(g_8c2e2514, &hdr);
    if (n != g_8c2e250c / 512) {
        return -1;
    }
    syRtcGetDate(&date);
    time.year = date.year;
    time.month = date.month;
    time.day = date.day;
    time.hour = date.hour;
    time.minute = date.minute;
    time.second = date.second;
    time.dayofweek = date.dayofweek;
    n = buSaveFile(drive, "QUAKE3_ARENA", g_8c2e2514, g_8c2e250c / 512, &time, 0x80000000);
    if (n == 0) {
        n = 0;
    } else {
        n = -1;
    }
    return n;
}

void fn_8c0536b8(void)
{
    if (g_8c2e2510 != NULL) {
        return;
    }
    g_8c2e2510 = Hunk_AllocateTempMemory(0x7a100);
    memset(g_8c2e2510, 0, 0x7a100);
    g_8c2e2508 = Hunk_AllocateTempMemory(8 * sizeof(vmuDrive_t));
    memset(g_8c2e2508, 0, 8 * sizeof(vmuDrive_t));
    g_8c2e2504 = Hunk_AllocateTempMemory(SAVE_SIZE);
    memset(g_8c2e2504, 0, SAVE_SIZE);
    g_8c2e250c = buCalcBackupFileSize(1, 0, SAVE_SIZE) * 512;
    g_8c2e2514 = Hunk_AllocateTempMemory(g_8c2e250c);
    memset(g_8c2e2514, 0, g_8c2e250c);
    g_8c2e2ba8 = fn_8c053a68("ui/vmu/vmuicon.pal", 0);
    syRtcInit();
    buInit(122, 255, g_8c2e2510, fn_8c053470);
}

void fn_8c0537cc(void)
{
    if (g_8c2e2510 != NULL) {
        while (buExit()) {
        }
        Hunk_FreeTempMemory(g_8c2e2514);
        Hunk_FreeTempMemory(g_8c2e2504);
        Hunk_FreeTempMemory(g_8c2e2508);
        Hunk_FreeTempMemory(g_8c2e2510);
        syRtcFinish();
        g_8c2e2510 = NULL;
    }
}

void fn_8c05380e(int drive, int on)
{
    Uint32 alarm;
    int port;
    int err;

    port = g_8c1010c0[drive / 2] + (drive & 1) + 1;
    if (on) {
        alarm = 0x80c0;
    } else {
        alarm = 0;
    }
    do {
        err = pdTmrAlarm(port, (Uint8 *)&alarm);
    } while (err == -1);
}

int fn_8c053854(int player)
{
    if (pdVmsLcdIsReady(g_8c1010c0[player] + 1) == 0) {
        return 0;
    }
    return 1;
}

int fn_8c05387c(int player, int x, int y, int handle)
{
    char buf[48 * 32];
    int port;
    char *p;
    char *dst;
    int w;
    int h;
    int row;
    int n;
    int flag;

    port = g_8c1010c0[player] + 1;
    if (!pdVmsLcdIsReady(port)) {
        return 0;
    }
    if (handle > 0) {
        p = (char *)g_8c2e2518[handle - 1].image;
        if (p == NULL) {
            return 0;
        }
        w = ((short *)p)[0];
        h = ((short *)p)[1];
        if (x > 0 || y > 0 || w != 48 || h != 32) {
            x %= w;
            p += y * w + x + 4;
            dst = buf;
            y = w - x;
            for (row = 0; row < 32; row++) {
                n = y;
                if (n > 48) {
                    n = 48;
                }
                fn_8c055d78(dst, p, n);
                dst += n;
                n = 48 - n;
                if (n > 0) {
                    fn_8c055d78(dst, p - x, n);
                    dst += n;
                }
                p += w;
            }
            p = buf;
        } else {
            p += 4;
        }
    } else {
        memset(buf, 0, sizeof(buf));
        p = buf;
    }
    switch (pdLcdGetDirection(port)) {
    case 0:
        flag = 0;
        break;
    case 1:
        flag = 3;
        break;
    case 2:
        flag = 0;
        break;
    case 3:
        flag = 0;
        break;
    }
    pdVmsLcdWrite(port, p, flag);
    return 1;
}

int fn_8c053a68(const char *name, int temp)
{
    const char *s;
    int len;
    int i;
    int size;
    int f;

    len = strlen(name);
    s = name;
    if (len > 31) {
        s = name + len - 31;
    }
    for (i = 0; i < MAX_IMAGES; i++) {
        if (!Q_stricmp(g_8c2e2518[i].name, s)) {
            return i + 1;
        }
    }
    for (i = 0; i < MAX_IMAGES; i++) {
        if (!g_8c2e2518[i].name[0]) {
            break;
        }
    }
    if (i >= MAX_IMAGES) {
        return 0;
    }
    size = FS_FOpenFileRead(name, &f, 1);
    if (size <= 0) {
        return 0;
    }
    strcpy(g_8c2e2518[i].name, s);
    if (temp) {
        g_8c2e2518[i].image = Hunk_AllocateTempMemory(size);
    } else {
        g_8c2e2518[i].image = Hunk_Alloc(size, "vmu");
    }
    FS_Read(g_8c2e2518[i].image, size, f);
    FS_FCloseFile(f);
    return i + 1;
}

void *fn_8c053b6c(int handle)
{
    if (handle <= 0) {
        return NULL;
    }
    return g_8c2e2518[handle - 1].image;
}

void fn_8c053b86(void)
{
    memset(g_8c2e2518, 0, sizeof(g_8c2e2518));
}

void fn_8c053b90(int handle)
{
    vmuImageSlot_t *slot;

    if (handle <= 0) {
        return;
    }
    slot = &g_8c2e2518[handle - 1];
    if (slot->image == NULL) {
        return;
    }
    Hunk_FreeTempMemory(slot->image);
    slot->image = NULL;
    slot->name[0] = 0;
}
