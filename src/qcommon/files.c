/* files.c; the DC build has one fixed game directory, a small file cache and no pure checks. */
#ifdef __GNUC__
/* Host build only: FS_LoadZipFile compares a signed index with the unsigned entry count. */
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#define strcpy _builtin_strcpy
#define NULL 0
#define ERR_FATAL 0
#define ERR_DROP 1
#define MAX_FILE_HANDLES 8
#define MAX_CACHED_FILES 8
#define MAX_OSPATH 128
#define MAX_ZPATH 64
#define MAX_SEARCH_PATHS 4
#define HASH_SIZE 1024
#define CVAR_INIT 16
#define tolower(c) ((_ctype[(c) & 0xff] & 1) ? (c) + 32 : (c))
/* SHC's stdarg.h is unavailable; this reproduces its va_start for a 4-byte last named argument. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

typedef enum {qfalse, qtrue} qboolean;
typedef unsigned char byte;
typedef void *FILE;
typedef void *unzFile;
typedef void (*xcommand_t)(void);

typedef struct cvar_s {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    qboolean modified;
    int modificationCount;
    float value;
    int integer;
    struct cvar_s *next;
} cvar_t;

typedef struct {
    unsigned long number_entry;
    unsigned long size_comment;
} unz_global_info;

typedef struct {
    unsigned long version;
    unsigned long version_needed;
    unsigned long flag;
    unsigned long compression_method;
    unsigned long dosDate;
    unsigned long crc;
    unsigned long compressed_size;
    unsigned long uncompressed_size;
    unsigned long size_filename;
    unsigned long size_file_extra;
    unsigned long size_file_comment;
    unsigned long disk_num_start;
    unsigned long internal_fa;
    unsigned long external_fa;
    unsigned long tmu_date[6];
} unz_file_info;

typedef struct fileInPack_s {
    char name[MAX_ZPATH];
    int len;
    byte zipinfo[128];
    struct fileInPack_s *next;
} fileInPack_t;

typedef struct {
    char pakFilename[MAX_OSPATH];
    unzFile handle;
    int checksum;
    int numfiles;
    fileInPack_t *hashTable[HASH_SIZE];
    fileInPack_t *buildBuffer;
    void *buf;
    FILE *fp;
} pack_t;

typedef struct {
    char path[MAX_OSPATH];
    char gamedir[MAX_OSPATH];
} directory_t;

typedef struct searchpath_s {
    struct searchpath_s *next;
    pack_t *pack;
    directory_t *dir;
} searchpath_t;

typedef union {
    FILE *o;
    unzFile z;
} qfile_gut;

typedef struct {
    qfile_gut file;
    qboolean unique;
} qfile_ut;

typedef struct {
    qfile_ut handleFiles;
    qboolean handleSync;
    int baseOffset;
    int fileSize;
    qboolean zipFile;
    char name[MAX_ZPATH];
} fileHandleData_t;

typedef struct {
    char name[MAX_ZPATH];
    int len;
    byte *data;
    int refcount;
} cachedFile_t;

typedef int fileHandle_t;

extern unsigned char _ctype[];

void Com_Error(int code, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void *Z_Malloc(int size);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
cvar_t *Cvar_Get(const char *var_name, const char *var_value, int flags);
void Cmd_AddCommand(const char *cmd_name, xcommand_t function);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Q_stricmp(const char *s1, const char *s2);
char *Q_strlwr(char *s1);
int Q_vsnprintf(char *dest, const char *fmt, char *argptr, int size);
void *memset(void *s, int c, unsigned long n);
void *fn_8c055d78(void *d, const void *s, int n);
unsigned long strlen(const char *s);
char *strstr(const char *s1, const char *s2);
FILE *fn_8c054db8(const char *name, const char *mode);
int fn_8c054e70(FILE *f);
int fn_8c054ed6(void *buf, int size, int count, FILE *f);
int fn_8c054f06(FILE *f, long offset, int origin);
long fn_8c054f18(FILE *f);
int fn_8c054f26(const void *buf, int size, int count, FILE *f);
int fn_8c054e82(FILE *f);
long fn_8c05497c(const char *name, int pos);
int fn_8c0549c0(FILE *f);
int fn_8c0549da(const char *name);
unzFile unzReOpen(long pos, unzFile handle);
int unzOpenCurrentFile(unzFile file);
int unzCloseCurrentFile(unzFile file);
int unzClose(unzFile file);
int unzReadCurrentFile(unzFile file, void *buf, unsigned len);
long unztell(unzFile file);
unzFile unzOpen(long fp);
int unzGetGlobalInfo(unzFile file, unz_global_info *info);
int unzGoToFirstFile(unzFile file);
int unzGetCurrentFileInfo(unzFile file, unz_file_info *info, char *name, unsigned long nameSize,
    void *extra, unsigned long extraSize, char *comment, unsigned long commentSize);
int unzGoToNextFile(unzFile file);

void FS_ReplaceSeparators(char *path);
int FS_FOpenFileRead(const char *filename, fileHandle_t *file, qboolean uniqueFILE);
int FS_FreeFile(void *buffer);
void FS_Path_f(void);

fileHandleData_t fsh[MAX_FILE_HANDLES];
cachedFile_t fs_cache[MAX_CACHED_FILES];
cvar_t *fs_debug;
cvar_t *fs_filesearch;
cvar_t *fs_basepath;
cvar_t *fs_cdpath;
cvar_t *fs_netpath;
cvar_t *fs_restrict;
searchpath_t *fs_searchpaths;

long FS_HashFileName(const char *fname)
{
    int i;
    long hash;
    char letter;

    hash = 0;
    i = 0;
    while (fname[i] != '\0') {
        letter = tolower(fname[i]);
        if (letter == '.') {
            break;
        }
        if (letter == '\\') {
            letter = '/';
        }
        hash += (long)(letter) * (i + 119);
        i++;
    }
    hash &= (HASH_SIZE - 1);
    return hash;
}

fileHandle_t FS_HandleForFile(void)
{
    int i;

    for (i = 1; i < MAX_FILE_HANDLES; i++) {
        if (fsh[i].handleFiles.file.o == NULL) {
            return i;
        }
    }
    Com_Error(ERR_DROP, "FS_HandleForFile: none free");
    return 0;
}

FILE *FS_FileForHandle(fileHandle_t f)
{
    if (f < 0 || f > MAX_FILE_HANDLES) {
        Com_Error(ERR_DROP, "FS_FileForHandle: out of reange");
    }
    if (fsh[f].zipFile == qtrue) {
        Com_Error(ERR_DROP, "FS_FileForHandle: can't get FILE on zip file");
    }
    if (!fsh[f].handleFiles.file.o) {
        Com_Error(ERR_DROP, "FS_FileForHandle: NULL");
    }
    return fsh[f].handleFiles.file.o;
}

int FS_filelength(fileHandle_t f)
{
    int pos;
    int end;
    FILE *h;

    h = FS_FileForHandle(f);
    pos = fn_8c054f18(h);
    fn_8c054f06(h, 0, 2);
    end = fn_8c054f18(h);
    fn_8c054f06(h, pos, 0);
    return end;
}

void FS_ReplaceSeparators(char *path)
{
    char *s;
    char c;

    s = path;
    for (;;) {
        c = *s;
        if (!c)
            break;
        if (c == '/' || c == '\\')
            *s = '\\';
        if (c >= 'a' && c <= 'z')
            *s = c - ('a' - 'A');
        s++;
    }
}

char *FS_BuildOSPath(const char *base, const char *game, const char *qpath)
{
    static char ospath[2][MAX_OSPATH];
    static int toggle;
    char *buf;

    toggle ^= 1;
    buf = ospath[toggle];
    Com_sprintf(buf, sizeof(ospath[0]), "%s/%s/%s", base, game, qpath);
    FS_ReplaceSeparators(buf);
    return buf;
}

void FS_FCloseFile(fileHandle_t f)
{
    if (fsh[f].zipFile == qtrue) {
        unzCloseCurrentFile(fsh[f].handleFiles.file.z);
        if (fsh[f].handleFiles.unique) {
            unzClose(fsh[f].handleFiles.file.z);
        }
        memset(&fsh[f], 0, sizeof(fsh[f]));
        return;
    }
    fn_8c054e70(fsh[f].handleFiles.file.o);
    memset(&fsh[f], 0, sizeof(fsh[f]));
}

fileHandle_t FS_FOpenFileWrite(const char *filename)
{
    char *ospath;
    fileHandle_t f;

    f = FS_HandleForFile();
    fsh[f].zipFile = qfalse;

    ospath = FS_BuildOSPath(fs_cdpath->string, "baseq3", filename);

    if (fs_debug->integer) {
        Com_DPrintf("FS_FOpenFileWrite: %s\n", ospath);
    }

    fsh[f].handleFiles.file.o = fn_8c054db8(ospath, "wb");

    Q_strncpyz(fsh[f].name, filename, sizeof(fsh[f].name));

    fsh[f].handleSync = qfalse;
    if (!fsh[f].handleFiles.file.o) {
        f = 0;
    }
    return f;
}

fileHandle_t FS_FOpenFileAppend(const char *filename)
{
    char *ospath;
    fileHandle_t f;

    f = FS_HandleForFile();
    fsh[f].zipFile = qfalse;

    Q_strncpyz(fsh[f].name, filename, sizeof(fsh[f].name));

    ospath = FS_BuildOSPath(fs_basepath->string, "baseq3", filename);

    if (fs_debug->integer) {
        Com_DPrintf("FS_FOpenFileAppend: %s\n", ospath);
    }

    fsh[f].handleFiles.file.o = fn_8c054db8(ospath, "ab");
    fsh[f].handleSync = qfalse;
    if (!fsh[f].handleFiles.file.o) {
        f = 0;
    }
    return f;
}

int FS_FilenameCompare(const char *s1, const char *s2)
{
    int c1, c2;

    do {
        c1 = *s1++;
        c2 = *s2++;

        if (c1 >= 'a' && c1 <= 'z') {
            c1 -= ('a' - 'A');
        }
        if (c2 >= 'a' && c2 <= 'z') {
            c2 -= ('a' - 'A');
        }

        if (c1 == '\\' || c1 == ':') {
            c1 = '/';
        }
        if (c2 == '\\' || c2 == ':') {
            c2 = '/';
        }

        if (c1 != c2) {
            return -1;
        }
    } while (c1);

    return 0;
}

int FS_FOpenFileRead(const char *filename, fileHandle_t *file, qboolean uniqueFILE)
{
    searchpath_t *search;
    char *netpath;
    pack_t *pak;
    fileInPack_t *pakFile;
    directory_t *dir;
    long hash;
    unzFile zfi;
    int len;
    fileHandle_t f;
    int first;

    if (!filename) {
        Com_Error(ERR_FATAL, "FS_FOpenFileRead: NULL 'filename' parameter passed\n");
    }

    if (filename[0] == '/' || filename[0] == '\\') {
        filename++;
    }

    if (strstr(filename, "..") || strstr(filename, "::")) {
        if (file) {
            *file = 0;
        }
        return -1;
    }

    hash = FS_HashFileName(filename);

    if (file) {
        f = FS_HandleForFile();
        *file = f;
        fsh[f].handleFiles.unique = uniqueFILE;
    }

    for (search = fs_searchpaths; search; search = search->next) {
        if (search->pack && search->pack->hashTable[hash]) {
            pak = search->pack;
            pakFile = pak->hashTable[hash];
            do {
                if (!FS_FilenameCompare(pakFile->name, filename)) {
                    if (!file) {
                        return pakFile->len;
                    }
                    if (uniqueFILE) {
                        fsh[f].handleFiles.file.z = unzReOpen(
                            fn_8c05497c((char *)pak->buf, pakFile->len) + 1, pak->handle);
                        if (fsh[f].handleFiles.file.z == NULL) {
                            Com_Error(ERR_FATAL, "Couldn't reopen %s", pak->pakFilename);
                        }
                    } else {
                        fsh[f].handleFiles.file.z = pak->handle;
                    }
                    Q_strncpyz(fsh[f].name, filename, sizeof(fsh[f].name));
                    fsh[f].zipFile = qtrue;
                    zfi = fsh[f].handleFiles.file.z;
                    first = *(int *)zfi;
                    fn_8c055d78(zfi, pakFile->zipinfo, sizeof(pakFile->zipinfo));
                    *(int *)zfi = first;
                    unzOpenCurrentFile(fsh[f].handleFiles.file.z);
                    if (fs_debug->integer) {
                        Com_DPrintf("FS_FOpenFileRead: %s (found in '%s')\n", filename, pak->pakFilename);
                    }
                    return pakFile->len;
                }
                pakFile = pakFile->next;
            } while (pakFile != NULL);
        } else if (search->dir) {
            dir = search->dir;
            netpath = FS_BuildOSPath(dir->path, dir->gamedir, filename);

            if (!file) {
                len = fn_8c0549da(netpath);
                if (len > 0) {
                    return len;
                } else if (!fs_filesearch->integer) {
                    break;
                } else {
                    continue;
                }
            }

            fsh[f].handleFiles.file.o = fn_8c054db8(netpath, "rb");
            if (!fsh[f].handleFiles.file.o) {
                if (!fs_filesearch->integer) {
                    break;
                }
                continue;
            }

            Q_strncpyz(fsh[f].name, filename, sizeof(fsh[f].name));
            fsh[f].zipFile = qfalse;
            if (fs_debug->integer) {
                Com_DPrintf("FS_FOpenFileRead: %s (found in '%s/%s')\n", filename, dir->path, dir->gamedir);
            }
            return FS_filelength(f);
        }
    }

    if (fs_debug->integer) {
        Com_DPrintf("Can't find %s\n", filename);
    }
    if (file) {
        *file = 0;
    }
    return -1;
}

int FS_Read(void *buffer, int len, fileHandle_t f)
{
    byte *buf;
    int read;

    if (!f) {
        return 0;
    }

    buf = (byte *)buffer;

    if (fsh[f].zipFile == qfalse) {
        read = fn_8c054ed6(buf, 1, len, fsh[f].handleFiles.file.o);
        if (read != len) {
            Com_Error(ERR_FATAL, "FS_Read: bad read");
        }
        return len;
    } else {
        return unzReadCurrentFile(fsh[f].handleFiles.file.z, buffer, len);
    }
}

int FS_Write(const void *buffer, int len, fileHandle_t h)
{
    unsigned block, remaining;
    int written;
    byte *buf;
    int tries;
    FILE *f;

    if (!h) {
        return 0;
    }

    f = FS_FileForHandle(h);
    buf = (byte *)buffer;

    remaining = len;
    tries = 0;
    while (remaining) {
        block = remaining;
        written = fn_8c054f26(buf, 1, block, f);
        if (written == 0) {
            if (!tries) {
                tries = 1;
            } else {
                Com_DPrintf("FS_Write: 0 bytes written\n");
                return 0;
            }
        }

        if (written == -1) {
            Com_DPrintf("FS_Write: -1 bytes written\n");
            return 0;
        }

        remaining -= written;
        buf += written;
    }
    if (fsh[h].handleSync) {
        fn_8c054e82(f);
    }
    return len;
}

void FS_Printf(fileHandle_t h, const char *fmt, ...)
{
    char *argptr;
    char msg[128];

    VA_START(argptr, fmt);
    Q_vsnprintf(msg, fmt, argptr, sizeof(msg));

    FS_Write(msg, strlen(msg), h);
}

int FS_Seek(fileHandle_t f, long offset, int origin)
{
    int _origin;
    FILE *file;

    if (fsh[f].zipFile == qtrue) {
        Com_Error(ERR_FATAL, "ZIP FILE FSEEK NOT YET IMPLEMENTED\n");
        return -1;
    }

    file = FS_FileForHandle(f);
    switch (origin) {
    case 0:
        _origin = 1;
        break;
    case 1:
        _origin = 2;
        break;
    case 2:
        _origin = 0;
        break;
    default:
        _origin = 1;
        Com_Error(ERR_FATAL, "Bad origin in FS_Seek\n");
        break;
    }

    return fn_8c054f06(file, offset, _origin);
}

int FS_FileIsInPAK(const char *filename)
{
    searchpath_t *search;
    pack_t *pak;
    fileInPack_t *pakFile;
    long hash;

    if (!filename) {
        Com_Error(ERR_FATAL, "FS_FOpenFileIsInPak: NULL 'filename' parameter passed\n");
    }

    if (filename[0] == '/' || filename[0] == '\\') {
        filename++;
    }

    if (strstr(filename, "..") || strstr(filename, "::")) {
        return -1;
    }

    hash = FS_HashFileName(filename);

    for (search = fs_searchpaths; search; search = search->next) {
        if (search->pack && search->pack->hashTable[hash]) {
            pak = search->pack;
            pakFile = pak->hashTable[hash];
            do {
                if (!FS_FilenameCompare(pakFile->name, filename)) {
                    return 1;
                }
                pakFile = pakFile->next;
            } while (pakFile != NULL);
        }
    }
    return -1;
}

int FS_ReadFile(const char *qpath, void **buffer)
{
    fileHandle_t h;
    fileHandle_t *ph;
    byte *buf;
    int len;
    int size;
    int read;
    int i;

    if (!qpath || !qpath[0]) {
        Com_Error(ERR_FATAL, "FS_ReadFile with empty name\n");
    }

    for (i = 0; i < MAX_CACHED_FILES; i++) {
        if (fs_cache[i].data && !Q_stricmp(fs_cache[i].name, qpath)) {
            if (buffer) {
                fs_cache[i].refcount++;
                *buffer = fs_cache[i].data;
            }
            return fs_cache[i].len;
        }
    }

    if (!buffer) {
        ph = NULL;
    } else {
        ph = &h;
    }
    len = FS_FOpenFileRead(qpath, ph, qfalse);
    if (!buffer) {
        return len;
    } else if (!h) {
        *buffer = NULL;
        return -1;
    }

    if (fsh[h].zipFile == qfalse && fn_8c0549c0(fsh[h].handleFiles.file.o)) {
        size = (len + 0x7ff) & ~0x7ff;
        buf = Hunk_AllocateTempMemory(size + 1);
        read = fn_8c054ed6(buf, 1, size, fsh[h].handleFiles.file.o);
        if (read != size) {
            Com_Error(ERR_FATAL, "FS_Read: bad read");
        }
    } else {
        buf = Hunk_AllocateTempMemory(len + 1);
        FS_Read(buf, len, h);
    }
    FS_FCloseFile(h);

    buf[len] = 0;
    *buffer = buf;

    for (i = 0; i < MAX_CACHED_FILES; i++) {
        if (!fs_cache[i].data) {
            fs_cache[i].refcount = 1;
            fs_cache[i].data = buf;
            fs_cache[i].len = len;
            Q_strncpyz(fs_cache[i].name, qpath, sizeof(fs_cache[i].name));
            break;
        }
    }
    return len;
}

int FS_FreeFile(void *buffer)
{
    int i;

    if (!buffer) {
        Com_Error(ERR_FATAL, "FS_FreeFile( NULL )");
    }

    for (i = 0; i < MAX_CACHED_FILES; i++) {
        if (fs_cache[i].data == buffer) {
            fs_cache[i].refcount--;
            if (fs_cache[i].refcount == 0) {
                fs_cache[i].data = NULL;
                Hunk_FreeTempMemory(buffer);
            }
            return fs_cache[i].refcount;
        }
    }
    Hunk_FreeTempMemory(buffer);
    return 0;
}

void FS_WriteFile(const char *qpath, const void *buffer, int size)
{
    fileHandle_t f;

    if (!qpath || !buffer) {
        Com_Error(ERR_FATAL, "FS_WriteFile: NULL parameter");
    }

    f = FS_FOpenFileWrite(qpath);
    if (!f) {
        Com_DPrintf("Failed to open %s\n", qpath);
        return;
    }

    FS_Write(buffer, size, f);

    FS_FCloseFile(f);
}

int FS_LoadZipFile(const char *zipfile)
{
    fileInPack_t *buildBuffer;
    void *buf;
    long hash;
    unz_global_info gi;
    char filename_inzip[MAX_ZPATH];
    unz_file_info file_info;
    searchpath_t *search;
    pack_t *pack;
    unzFile uf;
    long fp;
    int err;
    int len;
    int i;

    search = fs_searchpaths;
    for (i = 0; i < MAX_SEARCH_PATHS; i++, search = search->next) {
        if (search->pack && !Q_stricmp(search->pack->pakFilename, zipfile)) {
            return 0;
        }
    }

    len = FS_ReadFile(zipfile, &buf);
    if (len < 0) {
        return 1;
    }
    fp = fn_8c05497c(buf, len) + 1;
    uf = unzOpen(fp);
    err = unzGetGlobalInfo(uf, &gi);
    if (err != 0) {
        fn_8c054e70((FILE *)fp);
        FS_FreeFile(buf);
        return 1;
    }

    pack = Hunk_AllocateTempMemory(sizeof(pack_t));
    buildBuffer = Hunk_AllocateTempMemory(gi.number_entry * sizeof(fileInPack_t));
    pack->buf = buf;
    pack->fp = (FILE *)fp;
    for (i = 0; i < HASH_SIZE; i++) {
        pack->hashTable[i] = NULL;
    }

    Q_strncpyz(pack->pakFilename, zipfile, sizeof(pack->pakFilename));
    pack->handle = uf;
    pack->numfiles = gi.number_entry;
    unzGoToFirstFile(uf);

    for (i = 0; i < gi.number_entry; i++) {
        err = unzGetCurrentFileInfo(uf, &file_info, filename_inzip, sizeof(filename_inzip), NULL, 0, NULL, 0);
        if (err != 0) {
            break;
        }
        Q_strlwr(filename_inzip);
        hash = FS_HashFileName(filename_inzip);
        strcpy(buildBuffer[i].name, filename_inzip);
        fn_8c055d78(buildBuffer[i].zipinfo, uf, sizeof(buildBuffer[i].zipinfo));
        buildBuffer[i].len = file_info.uncompressed_size;
        buildBuffer[i].next = pack->hashTable[hash];
        pack->hashTable[hash] = &buildBuffer[i];
        unzGoToNextFile(uf);
    }

    pack->buildBuffer = buildBuffer;

    search = fs_searchpaths;
    for (i = 0; i < MAX_SEARCH_PATHS; i++, search = search->next) {
        if (!search->pack) {
            search->pack = pack;
            break;
        }
    }
    if (i >= MAX_SEARCH_PATHS) {
        Com_Error(ERR_DROP, "FS_LoadZipFile: too many loaded");
    }
    return 0;
}

void FS_UnloadZipFile(const char *zipfile)
{
    searchpath_t *search;
    pack_t *pack;
    void *buf;
    int all;
    int i;

    search = fs_searchpaths;
    all = !zipfile;
    for (i = 0; i < MAX_SEARCH_PATHS; i++) {
        if (search->pack) {
            if (all || !Q_stricmp(zipfile, search->pack->pakFilename)) {
            unzClose(search->pack->handle);
            fn_8c054e70(search->pack->fp);
            buf = (pack = search->pack)->buf;
            Hunk_FreeTempMemory(pack->buildBuffer);
            Hunk_FreeTempMemory(search->pack);
            FS_FreeFile(buf);
            search->pack = NULL;
            }
        }
        search = search->next;
    }
}

void FS_Path_f(void)
{
    searchpath_t *s;
    int i;

    Com_DPrintf("Search paths:\n");
    for (s = fs_searchpaths; s; s = s->next) {
        if (s->pack) {
            Com_DPrintf("%s (%i files)\n", s->pack->pakFilename, s->pack->numfiles);
        } else if (s->dir) {
            Com_DPrintf("%s/%s\n", s->dir->path, s->dir->gamedir);
        }
    }

    Com_DPrintf("\nOpen Files:\n");
    for (i = 1; i < MAX_FILE_HANDLES; i++) {
        if (fsh[i].handleFiles.file.o) {
            Com_DPrintf("handle %i: %s\n", i, fsh[i].name);
        }
    }
}

void FS_AddGameDirectory(const char *path)
{
    searchpath_t *search;

    search = Z_Malloc(sizeof(searchpath_t));
    search->dir = Z_Malloc(sizeof(*search->dir));
    Q_strncpyz(search->dir->path, path, sizeof(search->dir->path));
    Q_strncpyz(search->dir->gamedir, "baseq3", sizeof(search->dir->gamedir));
    search->next = fs_searchpaths;
    fs_searchpaths = search;
}

const char *FS_LoadedPakNames(void)
{
    return "";
}

int FS_FOpenFileByMode(const char *qpath, fileHandle_t *f, int mode)
{
    int r;
    qboolean sync;

    sync = qfalse;

    switch (mode) {
    case 0:
        r = FS_FOpenFileRead(qpath, f, qfalse);
        break;
    case 1:
        *f = FS_FOpenFileWrite(qpath);
        r = 0;
        break;
    case 3:
        sync = qtrue;
        /* fall through */
    case 2:
        *f = FS_FOpenFileAppend(qpath);
        r = 0;
        break;
    default:
        Com_Error(ERR_FATAL, "FSH_FOpenFile: bad mode");
        return -1;
    }

    if (*f) {
        if (fsh[*f].zipFile == qtrue) {
            fsh[*f].baseOffset = unztell(fsh[*f].handleFiles.file.z);
        } else {
            fsh[*f].baseOffset = fn_8c054f18(fsh[*f].handleFiles.file.o);
        }
        fsh[*f].fileSize = r;
    }
    fsh[*f].handleSync = sync;

    return r;
}

int FS_FTell(fileHandle_t f)
{
    int pos;

    if (fsh[f].zipFile == qtrue) {
        pos = unztell(fsh[f].handleFiles.file.z);
    } else {
        pos = fn_8c054f18(fsh[f].handleFiles.file.o);
    }
    return pos;
}

void FS_Flush(fileHandle_t f)
{
    fn_8c054e82(fsh[f].handleFiles.file.o);
}

void FS_InitFilesystem(void)
{
    searchpath_t *search;
    int i;

    Com_DPrintf("FS_InitFileSystem:\n");
    fs_debug = Cvar_Get("fs_debug", "0", 0);
    fs_restrict = Cvar_Get("fs_restrict", "", CVAR_INIT);
    fs_basepath = Cvar_Get("fs_basepath", "a:\\quake3", CVAR_INIT);
    fs_cdpath = Cvar_Get("fs_cdpath", "c:\\quake3", CVAR_INIT);
    fs_netpath = Cvar_Get("fs_netpath", "k:\\quake3dcr", CVAR_INIT);
    fs_filesearch = Cvar_Get("fs_filesearch", "0", 0);

    FS_AddGameDirectory(fs_netpath->string);
    FS_AddGameDirectory(fs_cdpath->string);
    FS_AddGameDirectory(fs_basepath->string);

    for (i = 0; i < MAX_SEARCH_PATHS; i++) {
        search = Z_Malloc(sizeof(searchpath_t));
        search->next = fs_searchpaths;
        fs_searchpaths = search;
    }

    Cmd_AddCommand("path", FS_Path_f);
    FS_Path_f();
}
