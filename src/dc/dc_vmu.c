/* VMU LCD images, the VMU beep, and saves through the Shinobi bu library. */
#define NULL ((void *)0)
#define SAVE_SIZE sizeof(saveData_t)
#define SAVE_MAGIC 0x226842e3
#define MAX_IMAGES 60

typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;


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

saveData_t *vmuSaveData;
vmuDrive_t *vmuDrives;
int vmuFileSize;
void *vmuWork;
void *vmuFileImage;
vmuImageSlot_t vmuImages[MAX_IMAGES];
int vmuIcon;

extern int maplePorts[4];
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
void Com_Memcpy(void *dst, const void *src, unsigned long n);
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

void DC_SetVmuAlarm(int drive, int on);
void *DC_GetVmuImage(int handle);
int DC_RegisterVmuImage(const char *name, int temp);

static int DC_VmuChecksum(void)
{
    int save;
    int sum;
    int i;
    Uint8 *p;

    save = vmuSaveData->checksum;
    vmuSaveData->checksum = 0;
    sum = 0;
    p = (Uint8 *)vmuSaveData;
    for (i = 0; (unsigned long)i < SAVE_SIZE; i++) {
        sum += *p;
        p++;
    }
    vmuSaveData->checksum = save;
    if (sum == 0 || sum == -1) {
        sum = 1;
    }
    return sum;
}

Sint32 DC_VmuCompleteCallback(Sint32 drive, Sint32 op, Sint32 stat, Uint32 param)
{
    Uint32 size;
    Sint32 err;
    int sum;
    BUS_BACKUPFILEHEADER hdr;
    vmuDrive_t *d;
    int event = op;

    (void)param;
    d = &vmuDrives[drive];
    if (d->beeping) {
        DC_SetVmuAlarm(drive, 0);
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
        stat = buAnalyzeBackupFileImage(&hdr, vmuFileImage);
        size = SAVE_SIZE;
        if (stat == 0 && hdr.save_size == size) {
            Com_Memcpy(vmuSaveData, hdr.save_data, size);
        }
        sum = DC_VmuChecksum();
        if (vmuSaveData->magic != SAVE_MAGIC || vmuSaveData->checksum != sum) {
            memset(vmuSaveData, 0, size);
            vmuSaveData->magic = SAVE_MAGIC;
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

Sint32 DC_VmuProgressCallback(Sint32 drive, Sint32 op, Sint32 count, Sint32 max)
{
    vmuDrive_t *d;

    d = &vmuDrives[drive];
    d->count = count;
    d->max = max;
    d->op = op;
    switch (op) {
    case 1:
    case 11:
    case 12:
        if (count == 1) {
            DC_SetVmuAlarm(drive, 1);
            d->beeping = 1;
        }
        break;
    }
    return 0;
}

void DC_VmuInitCallback(void)
{
    buSetCompleteCallback(DC_VmuCompleteCallback);
    buSetProgressCallback(DC_VmuProgressCallback);
}

int DC_VmuCheckFile(int drive)
{
    int size;

    size = buGetFileSize(drive, "QUAKE3_ARENA");
    if (size == vmuFileSize / 512) {
        return 0;
    }
    return size;
}

int DC_VmuLoad(int drive)
{
    int err;

    memset(vmuSaveData, 0, SAVE_SIZE);
    if (DC_VmuCheckFile(drive) == 0) {
        err = buLoadFile(drive, "QUAKE3_ARENA", vmuFileImage, 0);
    } else {
        err = 0xffff0000;
    }
    if (err == 0) {
        err = 0;
    } else {
        err = -1;
        vmuSaveData->magic = SAVE_MAGIC;
    }
    return err;
}

int DC_VmuSave(int drive)
{
    SYS_RTC_DATE date;
    BUS_TIME time;
    BUS_BACKUPFILEHEADER hdr;
    char blank[544];
    char *icon;
    int n;

    vmuSaveData->magic = SAVE_MAGIC;
    vmuSaveData->checksum = DC_VmuChecksum();
    memset(vmuFileImage, 0, vmuFileSize);
    memset(&hdr, 0, sizeof(hdr));
    icon = (char *)DC_GetVmuImage(vmuIcon);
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
    hdr.save_data = vmuSaveData;
    hdr.save_size = SAVE_SIZE;
    n = buMakeBackupFileImage(vmuFileImage, &hdr);
    if (n != vmuFileSize / 512) {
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
    n = buSaveFile(drive, "QUAKE3_ARENA", vmuFileImage, vmuFileSize / 512, &time, 0x80000000);
    if (n == 0) {
        n = 0;
    } else {
        n = -1;
    }
    return n;
}

void DC_VmuInit(void)
{
    if (vmuWork != NULL) {
        return;
    }
    vmuWork = Hunk_AllocateTempMemory(0x7a100);
    memset(vmuWork, 0, 0x7a100);
    vmuDrives = Hunk_AllocateTempMemory(8 * sizeof(vmuDrive_t));
    memset(vmuDrives, 0, 8 * sizeof(vmuDrive_t));
    vmuSaveData = Hunk_AllocateTempMemory(SAVE_SIZE);
    memset(vmuSaveData, 0, SAVE_SIZE);
    vmuFileSize = buCalcBackupFileSize(1, 0, SAVE_SIZE) * 512;
    vmuFileImage = Hunk_AllocateTempMemory(vmuFileSize);
    memset(vmuFileImage, 0, vmuFileSize);
    vmuIcon = DC_RegisterVmuImage("ui/vmu/vmuicon.pal", 0);
    syRtcInit();
    buInit(122, 255, vmuWork, DC_VmuInitCallback);
}

void DC_VmuShutdown(void)
{
    if (vmuWork != NULL) {
        while (buExit()) {
        }
        Hunk_FreeTempMemory(vmuFileImage);
        Hunk_FreeTempMemory(vmuSaveData);
        Hunk_FreeTempMemory(vmuDrives);
        Hunk_FreeTempMemory(vmuWork);
        syRtcFinish();
        vmuWork = NULL;
    }
}

void DC_SetVmuAlarm(int drive, int on)
{
    Uint32 alarm;
    int port;
    int err;

    port = maplePorts[drive / 2] + (drive & 1) + 1;
    if (on) {
        alarm = 0x80c0;
    } else {
        alarm = 0;
    }
    do {
        err = pdTmrAlarm(port, (Uint8 *)&alarm);
    } while (err == -1);
}

int DC_VmuLcdReady(int player)
{
    if (pdVmsLcdIsReady(maplePorts[player] + 1) == 0) {
        return 0;
    }
    return 1;
}

int DC_VmuDrawLcd(int player, int x, int y, int handle)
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

    port = maplePorts[player] + 1;
    if (!pdVmsLcdIsReady(port)) {
        return 0;
    }
    if (handle > 0) {
        p = (char *)vmuImages[handle - 1].image;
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
                Com_Memcpy(dst, p, n);
                dst += n;
                n = 48 - n;
                if (n > 0) {
                    Com_Memcpy(dst, p - x, n);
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

int DC_RegisterVmuImage(const char *name, int temp)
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
        if (!Q_stricmp(vmuImages[i].name, s)) {
            return i + 1;
        }
    }
    for (i = 0; i < MAX_IMAGES; i++) {
        if (!vmuImages[i].name[0]) {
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
    strcpy(vmuImages[i].name, s);
    if (temp) {
        vmuImages[i].image = Hunk_AllocateTempMemory(size);
    } else {
        vmuImages[i].image = Hunk_Alloc(size, "vmu");
    }
    FS_Read(vmuImages[i].image, size, f);
    FS_FCloseFile(f);
    return i + 1;
}

void *DC_GetVmuImage(int handle)
{
    if (handle <= 0) {
        return NULL;
    }
    return vmuImages[handle - 1].image;
}

void DC_ClearVmuImages(void)
{
    memset(vmuImages, 0, sizeof(vmuImages));
}

void DC_FreeVmuImage(int handle)
{
    vmuImageSlot_t *slot;

    if (handle <= 0) {
        return;
    }
    slot = &vmuImages[handle - 1];
    if (slot->image == NULL) {
        return;
    }
    Hunk_FreeTempMemory(slot->image);
    slot->image = NULL;
    slot->name[0] = 0;
}
