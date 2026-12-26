/* Ginsu: starts another program from the disc. A small transfer program copies that program to its place in memory. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define NO_INTERRUPTS 15
#define ID 0x47494e53 /* 'GINS' */
#define VERSION 1
#define CHECK 0x3ac59e76
#define NAME_SIZE 64
#define ARGS_SIZE 256
#define PATH_SIZE 256
#define SECTOR 2048
#define TRIES 8
#define TRAY_OPEN (-23)
#define UNIT_ATTENTION (-33)
#define MIN_TRACK 4
#define MAX_TRACK 95

/* The top of the memory holds the file system work and, below it, the programs. */
#define FILE_WORK 0x8cff0000
#define DIRECTORY_WORK 0x8cfe0000
#define DIRECTORY_ENTRIES 1024
#define PAGE_MASK 0xffff0000

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

typedef enum {
    GS_OK,
    GS_NO_LOAD_XFER = 2,
    GS_NO_LOAD_NEXT,
    GS_BAD_XFER_HEADER,
    GS_USER_PARTIAL_COPY = 13,
    GS_FORCE_APP_EXIT,
    GS_LAST = 0x7fffffff
} Status;

/* Each program has this block. The transfer program finds it in the new program and fills it. */
typedef struct {
    Sint32 id;
    Sint32 version;
    Sint32 check;
    Sint32 size;
    void *address;
    Sint32 sectors;
    Sint32 first_track;
    Sint32 active;
    Sint32 exec;
    Sint32 reserved[7];
    char default_program[NAME_SIZE];
    char transfer_program[NAME_SIZE];
    char base_path[NAME_SIZE];
    char args[ARGS_SIZE];
    char user_data[ARGS_SIZE];
    char icon_path[NAME_SIZE];
    char default_path[NAME_SIZE];
    char rest[0x2000 - 0x380];
} Transfer;

void *memset(void *dst, int value, unsigned long size);
void *memcpy(void *dst, const void *src, unsigned long size);
unsigned long strlen(const char *text);
char *strcpy(char *dst, const char *src);
int isspace(int c);
int isalnum(int c);
Sint32 gdFsInit(Sint32 files, void *work, Sint32 entries, void *directory);
void gdFsFinish(void);
Sint32 gdFsChangeDir(const char *path);
void *gdFsOpen(const char *name, void *directory);
void gdFsClose(void *file);
Sint32 gdFsGetFileSize(void *file, Sint32 *size);
Sint32 gdFsRead(void *file, Sint32 sectors, void *dst);
void syBtExit(void);
void syDdsSetAppDir(const char *path);
void syDdsSetAppTno(Sint32 track);
Status gsExitTo(const char *command, const char *path, Sint32 first_track);

Transfer InternalGCX = {
    ID, VERSION, CHECK, sizeof(Transfer), NULL, 0, MIN_TRACK, FALSE, 0, { 0 },
    "\\manifest.bin", "\\ginxfer.bin", "", "\\manifest.bin", "", "\\manifest", "", { 0 },
};

/* Splits the command into words with a zero after each. Quotes keep spaces, and "" in quotes gives one quote. */
void gs_prepCmdLine(Transfer *transfer, const char *command)
{
    Sint32 pos = 0;
    Sint32 in_word = FALSE;
    Sint32 quoted = FALSE;

    memset(transfer->args, 0, ARGS_SIZE);
    while (*command && pos < ARGS_SIZE) {
        if (quoted) {
            if (*command == '"') {
                if (command[1] == '"') {
                    transfer->args[pos++] = *command++;
                    command++;
                } else {
                    transfer->args[pos++] = 0;
                    command++;
                    in_word = FALSE;
                    quoted = FALSE;
                }
            } else {
                transfer->args[pos++] = *command++;
            }
        } else if (in_word) {
            if (isspace(*command)) {
                transfer->args[pos++] = 0;
                command++;
                in_word = FALSE;
            } else {
                transfer->args[pos++] = *command++;
            }
        } else {
            if (isspace(*command)) {
                command++;
            } else {
                in_word = TRUE;
                quoted = *command == '"';
                if (quoted) {
                    command++;
                }
            }
        }
    }
    if (pos == ARGS_SIZE) {
        /* The last word is not complete, so it goes away. */
        transfer->args[--pos] = 0;
        while (pos--) {
            if (transfer->args[pos]) {
                transfer->args[pos] = 0;
            } else {
                break;
            }
        }
    }
}

Status gsInit(void)
{
    return GS_OK;
}

Status gsExec(void)
{
    Sint32 value = InternalGCX.exec;
    Sint32 (*exec)(Transfer *transfer);

    if (value) {
        exec = (Sint32 (*)(Transfer *))value;
        value = exec(&InternalGCX);
        if (value) {
            return GS_FORCE_APP_EXIT;
        }
    }
    return GS_OK;
}

/* Starts the default program. */
Status gsExit(void)
{
    memcpy(InternalGCX.base_path, InternalGCX.default_path, NAME_SIZE);
    return gsExitTo(InternalGCX.default_program, InternalGCX.default_path, InternalGCX.first_track);
}

/* Original bug: this changes the current directory and does not change it back. */
void *gs_FsOpenEx(const char *name)
{
    char path[PATH_SIZE];
    char *slash = NULL;
    char *p = path;

    if ((Sint32)strlen(name) + 1 >= PATH_SIZE) {
        return NULL;
    }
    strcpy(path, name);
    while (*p) {
        if (*p == '\\') {
            slash = p;
        }
        p++;
    }
    if (slash != NULL) {
        *slash = 0;
        if (slash == path) {
            gdFsChangeDir("\\");
        } else {
            gdFsChangeDir(path);
        }
        return gdFsOpen(slash + 1, NULL);
    } else {
        return gdFsOpen(name, NULL);
    }
}

/* Does not come back when the transfer works. */
Status gsExitTo(const char *command, const char *path, Sint32 first_track)
{
    int transfer_size;
    long value;
    long rnd;
    int transfer_address;
    Transfer *transfer;
    long next_address;
    long sector;
    unsigned int next_size;
    char unused[PATH_SIZE];
    unsigned int top;
    Sint32 err;
    void *next_file;
    Sint32 tries;
    void *transfer_file;

    (void)unused;

    _builtin_set_imask(NO_INTERRUPTS);
    *(Uint8 *)0x8c0080fc = 32;
    value = top = DIRECTORY_WORK;
    for (tries = TRIES; tries > 0; tries--) {
        err = gdFsInit(2, (void *)FILE_WORK, DIRECTORY_ENTRIES, (void *)(unsigned long)top);
        if (err == TRAY_OPEN || err == UNIT_ATTENTION) {
            syBtExit();
        } else if (err == 0) {
            break;
        }
    }
    if (tries == 0) {
        syBtExit();
    }
    if (0) {
        next_size = 0; /* Without this and the one below, SHC gives the variables other registers. */
    }
    gs_prepCmdLine(&InternalGCX, command);
    transfer_file = gs_FsOpenEx(InternalGCX.transfer_program);
    if (transfer_file == NULL) {
        transfer_file = gs_FsOpenEx("GINXFER.BIN");
        if (transfer_file == NULL) {
            gdFsFinish();
            syBtExit();
            return GS_NO_LOAD_XFER;
        }
    }
    next_file = gs_FsOpenEx(InternalGCX.args);
    if (next_file == NULL) {
        next_file = gs_FsOpenEx(InternalGCX.default_program);
        if (next_file == NULL) {
            next_file = gs_FsOpenEx("\\MANIFEST\\MANIFEST.BIN");
            if (next_file == NULL) {
                next_file = gs_FsOpenEx("\\MANIFEST.BIN");
                if (next_file == NULL) {
                    next_file = gs_FsOpenEx("\\1ST_READ.BIN");
                    if (next_file == NULL) {
                        gdFsFinish();
                        syBtExit();
                        return GS_NO_LOAD_NEXT;
                    }
                }
            }
        }
    }
    gdFsGetFileSize(transfer_file, (Sint32 *)&transfer_size);
    gdFsGetFileSize(next_file, (Sint32 *)&next_size);
    transfer_address = (value - transfer_size) & PAGE_MASK;
    next_address = (transfer_address - next_size) & PAGE_MASK;
    sector = SECTOR;
    rnd = sector;
    rnd--;
    transfer_size = (transfer_size + rnd) / sector;
    next_size = (next_size + rnd) / sector;
    value = TRIES;
    do {
        err = gdFsRead(next_file, next_size, (void *)next_address);
        if (err == TRAY_OPEN || err == UNIT_ATTENTION) {
            syBtExit();
        } else if (err == 0) {
            break;
        }
    } while (--value > 0);
    if (value == 0) {
        syBtExit();
    }
    value = TRIES;
    do {
        err = gdFsRead(transfer_file, transfer_size, (void *)(unsigned long)transfer_address);
        if (err == TRAY_OPEN || err == UNIT_ATTENTION) {
            syBtExit();
        } else if (err == 0) {
            break;
        }
    } while (--value > 0);
    if (value == 0) {
        syBtExit();
    }
    gdFsClose(transfer_file);
    gdFsClose(next_file);
    gdFsFinish();
    transfer = (Transfer *)(unsigned long)transfer_address;
    if (transfer->id != ID) {
        syBtExit();
        return GS_BAD_XFER_HEADER;
    }
    if (transfer->version < 1) {
        syBtExit();
        return GS_BAD_XFER_HEADER;
    }
    if (transfer->check != CHECK) {
        syBtExit();
        return GS_BAD_XFER_HEADER;
    }
    if ((unsigned long)transfer->size < sizeof(Transfer)) {
        syBtExit();
        return GS_BAD_XFER_HEADER;
    }
    transfer->address = (void *)next_address;
    transfer->sectors = next_size;
    transfer->first_track = first_track;
    transfer->active = 1;
    transfer->reserved[0] = InternalGCX.reserved[0];
    transfer->reserved[1] = InternalGCX.reserved[1];
    transfer->reserved[2] = InternalGCX.reserved[2];
    transfer->reserved[3] = InternalGCX.reserved[3];
    transfer->reserved[4] = InternalGCX.reserved[4];
    transfer->reserved[5] = InternalGCX.reserved[5];
    transfer->reserved[6] = InternalGCX.reserved[6];
    memcpy(transfer->default_program, InternalGCX.default_program, NAME_SIZE);
    memcpy(transfer->transfer_program, InternalGCX.transfer_program, NAME_SIZE);
    memcpy(transfer->base_path, path, NAME_SIZE);
    memcpy(transfer->args, InternalGCX.args, ARGS_SIZE);
    memcpy(transfer->user_data, InternalGCX.user_data, ARGS_SIZE);
    memcpy(transfer->icon_path, InternalGCX.icon_path, NAME_SIZE);
    memcpy(transfer->default_path, InternalGCX.default_path, NAME_SIZE);
    if (path != NULL) {
        while (*path && !isalnum(*path)) {
            path++;
        }
        if (*path) {
            syDdsSetAppDir(path);
        }
    }
    if (0) {
        transfer_size = 0;
    }
    syDdsSetAppTno(first_track);
    transfer_address += transfer->size;
    value = transfer_address;
    ((void (*)(void))value)();
    syBtExit();
    return GS_OK;
}

Sint32 gsGDDALogicalToPhysical(Sint32 track)
{
    track += InternalGCX.first_track - MIN_TRACK;
    if (track < MIN_TRACK) {
        track = MIN_TRACK;
    }
    if (track > MAX_TRACK) {
        track = MAX_TRACK;
    }
    return track;
}

const char *gsGetBasePath(void)
{
    return InternalGCX.base_path;
}

const char *gsGetCornerIconPath(void)
{
    const char *path = InternalGCX.icon_path;

    if (*path) {
        return path;
    }
    return NULL;
}

/* Original bug: this skips one character too many after each word, so the count can be too low. */
Sint32 gsGetArgC(void)
{
    const char *p = InternalGCX.args;
    Sint32 count = 0;

    while (*p) {
        while (*p++) {
        }
        p++;
        count++;
    }
    return count;
}

const char *gsGetArgV(Sint32 index)
{
    const char *p = InternalGCX.args;
    Sint32 i = 0;

    while (*p) {
        if (i == index) {
            return p;
        }
        while (*p++) {
        }
        i++;
    }
    return NULL;
}

Status gsSetUserData(const void *src, Sint32 size)
{
    Status status = GS_OK;

    if (size > ARGS_SIZE) {
        size = ARGS_SIZE;
        status = GS_USER_PARTIAL_COPY;
    }
    memcpy(InternalGCX.user_data, src, size);
    return status;
}

Status gsGetUserData(void *dst, Sint32 size)
{
    Status status = GS_OK;

    if (size > ARGS_SIZE) {
        size = ARGS_SIZE;
        status = GS_USER_PARTIAL_COPY;
    }
    memcpy(dst, InternalGCX.user_data, size);
    return status;
}

Sint32 gsIsActive(void)
{
    return InternalGCX.active;
}
