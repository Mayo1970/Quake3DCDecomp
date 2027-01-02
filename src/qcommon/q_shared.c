/* q_shared.c; the DC build has a simpler Com_Filter, no COM_ParseError or COM_ParseWarning, extra
   string filters and the memory zone code. */
#define strcmp _builtin_strcmp
#ifdef __GNUC__
/* Host build only. The DC vsprintf takes its argument list as a char *, and comparisons of an int
   length with sizeof are left unsigned. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#define strcpy _builtin_strcpy
#define NULL 0
#define MAX_QPATH 64
#define MAX_TOKEN_CHARS 1024
#define MAX_INFO_STRING 1024
#define MAX_INFO_KEY 1024
#define MAX_INFO_VALUE 1024
#define BIG_INFO_STRING 1024
#define BIG_INFO_KEY 1024
#define BIG_INFO_VALUE 1024
#define ERR_FATAL 0
#define ERR_DROP 1
#define Q_COLOR_ESCAPE '^'
#define toupper(c) ((_ctype[(c) & 0xff] & 2) ? (c) - 32 : (c))
#define tolower(c) ((_ctype[(c) & 0xff] & 1) ? (c) + 32 : (c))
/* SHC's stdarg.h is unavailable; this reproduces its va_start for a 4-byte last named argument. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

typedef enum {qfalse, qtrue} qboolean;
typedef unsigned char byte;

#define ZONEID 0x454e4f5a
#define FREEID 0x45455246
#define MINFRAGMENT 64

typedef struct memblock_s {
    int id;
    int size;
    struct memblock_s *prev, *next;
} memblock_t;

typedef struct {
    int size;
    memblock_t blocklist;
    memblock_t *rover;
    char name[8];
} memzone_t;

extern unsigned char _ctype[];
unsigned long strlen(const char *s);
char *strncpy(char *dest, const char *src, unsigned long n);
char *strchr(const char *s, int c);
char *strcat(char *dest, const char *src);
int _builtin_strcmp(const char *s1, const char *s2);
char *_builtin_strcpy(char *dest, const char *src);
int vsprintf(char *buf, const char *fmt, char *ap);
void Com_Error(int level, const char *error, ...);
void Com_DPrintf(const char *msg, ...);
void Com_Printf(const char *msg, ...);
void *memset(void *dest, int c, unsigned long count);
void Com_Memcpy(void *dest, const void *src, int count);

void Q_strncpyz(char *dest, const char *src, int destsize);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
int Q_stricmpn(const char *s1, const char *s2, int n);
void Info_RemoveKey(char *s, const char *key);

char com_token[MAX_TOKEN_CHARS];
int com_lines;

char *Com_StringContains(char *str1, char *str2, int casesensitive)
{
    int len, i, j;

    len = strlen(str1) - strlen(str2);
    for (i = 0; i <= len; i++, str1++) {
        for (j = 0; str2[j]; j++) {
            if (casesensitive) {
                if (str1[j] != str2[j]) {
                    break;
                }
            } else {
                if (toupper(str1[j]) != toupper(str2[j])) {
                    break;
                }
            }
        }
        if (!str2[j]) {
            return str1;
        }
    }
    return NULL;
}

int Com_Filter(char *filter, char *name, int casesensitive)
{
    char buf[MAX_TOKEN_CHARS];
    char *ptr;
    int i;

    while (*filter) {
        if (*filter == '*') {
            filter++;
            for (i = 0; *filter; i++) {
                if (*filter == '*' || *filter == '?') {
                    break;
                }
                buf[i] = *filter;
                filter++;
            }
            buf[i] = '\0';
            if (strlen(buf)) {
                ptr = Com_StringContains(name, buf, casesensitive);
                if (!ptr) {
                    return qfalse;
                }
                name = ptr + strlen(buf);
            }
        } else if (*filter == '?') {
            filter++;
            name++;
        } else {
            if (casesensitive) {
                if (*filter != *name) {
                    return qfalse;
                }
            } else {
                if (toupper(*filter) != toupper(*name)) {
                    return qfalse;
                }
            }
            filter++;
            name++;
        }
    }
    return qtrue;
}

float Com_Clamp(float min, float max, float value)
{
    if (value < min) {
        return min;
    }
    if (value > max) {
        return max;
    }
    return value;
}

char *COM_SkipPath(char *pathname)
{
    char *last;

    last = pathname;
    while (*pathname) {
        if (*pathname == '/')
            last = pathname + 1;
        pathname++;
    }
    return last;
}

void COM_StripExtension(const char *in, char *out)
{
    while (*in && *in != '.')
        *out++ = *in++;
    *out = 0;
}

void COM_DefaultExtension(char *path, int maxSize, const char *extension)
{
    char oldPath[MAX_QPATH];
    char *src;

    src = path + strlen(path) - 1;

    while (*src != '/' && src != path) {
        if (*src == '.') {
            return;
        }
        src--;
    }

    Q_strncpyz(oldPath, path, sizeof(oldPath));
    Com_sprintf(path, maxSize, "%s%s", oldPath, extension);
}

short ShortSwap(short l)
{
    unsigned char b1, b2;

    b1 = l & 255;
    b2 = (l >> 8) & 255;
    return (b1 << 8) + b2;
}

int LongSwap(int l)
{
    byte b1, b2, b3, b4;

    b1 = l & 255;
    b2 = (l >> 8) & 255;
    b3 = (l >> 16) & 255;
    b4 = (l >> 24) & 255;

    return ((int)b1 << 24) + ((int)b2 << 16) + ((int)b3 << 8) + b4;
}

float FloatSwap(float f)
{
    union {
        float f;
        byte b[4];
    } dat1, dat2;

    dat1.f = f;
    dat2.b[0] = dat1.b[3];
    dat2.b[1] = dat1.b[2];
    dat2.b[2] = dat1.b[1];
    dat2.b[3] = dat1.b[0];
    return dat2.f;
}

void COM_BeginParseSession(void)
{
    com_lines = 0;
}

int COM_GetCurrentParseLine(void)
{
    return com_lines;
}

char *COM_ParseExt(char **data_p, qboolean allowLineBreaks);

char *COM_Parse(char **data_p)
{
    return COM_ParseExt(data_p, qtrue);
}

char *SkipWhitespace(char *data, qboolean *hasNewLines)
{
    int c;

    while ((c = *data) <= ' ') {
        if (!c) {
            return NULL;
        }
        if (c == '\n') {
            com_lines++;
            *hasNewLines = qtrue;
        }
        data++;
    }

    return data;
}

char *COM_ParseExt(char **data_p, qboolean allowLineBreaks)
{
    int c = 0, len;
    qboolean hasNewLines = qfalse;
    char *data;

    data = *data_p;
    len = 0;
    com_token[0] = 0;

    if (!data) {
        *data_p = NULL;
        return com_token;
    }

    while (1) {
        data = SkipWhitespace(data, &hasNewLines);
        if (!data) {
            *data_p = NULL;
            return com_token;
        }
        if (hasNewLines && !allowLineBreaks) {
            *data_p = data;
            return com_token;
        }

        c = *data;

        if (c == '/' && data[1] == '/') {
            while (*data && *data != '\n') {
                data++;
            }
        } else if (c == '/' && data[1] == '*') {
            while (*data && (*data != '*' || data[1] != '/')) {
                data++;
            }
            if (*data) {
                data += 2;
            }
        } else {
            break;
        }
    }

    if (c == '\"') {
        data++;
        while (1) {
            c = *data++;
            if (c == '\"' || !c) {
                com_token[len] = 0;
                *data_p = (char *)data;
                return com_token;
            }
            if (len < MAX_TOKEN_CHARS) {
                com_token[len] = c;
                len++;
            }
        }
    }

    do {
        if (len < MAX_TOKEN_CHARS) {
            com_token[len] = c;
            len++;
        }
        data++;
        c = *data;
        if (c == '\n') {
            com_lines++;
        }
    } while (c > 32);

    if (len == MAX_TOKEN_CHARS) {
        len = 0;
    }
    com_token[len] = 0;

    *data_p = (char *)data;
    return com_token;
}

void COM_MatchToken(char **buf_p, char *match)
{
    char *token;

    token = COM_Parse(buf_p);
    if (strcmp(token, match)) {
        Com_Error(ERR_DROP, "MatchToken: %s != %s", token, match);
    }
}

void SkipBracedSection(char **program)
{
    char *token;
    int depth;

    depth = 0;
    do {
        token = COM_ParseExt(program, qtrue);
        if (token[1] == 0) {
            if (token[0] == '{') {
                depth++;
            } else if (token[0] == '}') {
                depth--;
            }
        }
    } while (depth && *program);
}

void SkipRestOfLine(char **data)
{
    char *p;
    int c;

    p = *data;
    while ((c = *p++) != 0) {
        if (c == '\n') {
            com_lines++;
            break;
        }
    }

    *data = p;
}

/* Copies in to out, dropping colour codes, unprintable characters and any blanks before the first
   character kept. ^^ copies as one ^. out holds size bytes, including the terminator. */
char *Q_CleanStrCopy(const char *in, int size, char *out)
{
    const char *s;
    char *d;
    int c;
    int len;

    s = in;
    d = out;
    len = size;
    while (1) {
        c = *s;
        if (!c) {
            break;
        }
        if (c == Q_COLOR_ESCAPE && s[1] != 0) {
            if (s[1] != Q_COLOR_ESCAPE) {
                s += 2;
                continue;
            } else {
                break;
            }
        }
        if (c > ' ' && c < 127) {
            break;
        }
        s++;
    }

    while (len > 1) {
        c = *s++;
        if (!c) {
            break;
        }
        if (c == Q_COLOR_ESCAPE) {
            c = *s++;
            if (!c) {
                break;
            }
            if (c != Q_COLOR_ESCAPE) {
                continue;
            }
        }
        if (c >= ' ' && c <= '~') {
            *d++ = c;
            len--;
        }
    }
    if (len > 0) {
        *d = 0;
    }
    return out;
}

/* Copies in to out, which holds size bytes, and turns a line's last space into a newline once the
   line reaches width characters. A line with no space by then runs on to its next space or newline. */
char *Q_WrapText(const char *in, int size, int width, char *out)
{
    char *p, *space;
    int count;
    int c;

    Q_strncpyz(out, in, size);
    space = NULL;
    count = 0;
    p = out;
    while (1) {
        c = *p;
        if (!c) {
            break;
        }
        count++;
        if (c == ' ') {
            space = p;
        } else if (c == '\n') {
            count = 0;
            space = NULL;
        }
        if (count >= width && space) {
            *space = '\n';
            p = space;
            count = 0;
            space = NULL;
        }
        p++;
    }
    return out;
}

/* Copies the characters that flags allow: 2 dial characters, 1 text with newlines. Original bug: 3 is meant
   for digits only, but the test for 2 comes first, so 3 acts as 2. */
int Q_FilterString(const char *in, int size, int flags, char *out)
{
    int c, ok, count;

    count = 0;
    while (size > 1) {
        c = *in++;
        if (!c) {
            break;
        }
        ok = 0;
        if (flags & 2) {
            if ((c >= '0' && c <= '9') || c == '*' || c == '#' || c == ',') {
                ok = 1;
            }
        } else if (flags & 1) {
            if (c == '\n') {
                ok = 1;
            } else if (c >= ' ' && c <= '~') {
                ok = 1;
            }
        } else if (flags & 3) {
            if (c >= '0' && c <= '9') {
                ok = 1;
            }
        } else {
            if (c >= ' ' && c <= '~') {
                ok = 1;
            }
        }
        if (ok) {
            *out++ = c;
            size--;
            count++;
        }
    }
    if (size) {
        *out = 0;
    }
    return count;
}

int Q_isprint(int value)
{
    if (value >= ' ' && value <= '~')
        return 1;
    return 0;
}

int Q_islower(int value)
{
    if (value >= 'a' && value <= 'z')
        return 1;
    return 0;
}

int Q_isupper(int value)
{
    if (value >= 'A' && value <= 'Z')
        return 1;
    return 0;
}

int Q_isalpha(int value)
{
    if ((value >= 'a' && value <= 'z') || (value >= 'A' && value <= 'Z'))
        return 1;
    return 0;
}

char *Q_strrchr(const char *string, int c)
{
    char cc = c;
    char *s;
    char *sp = (char *)0;

    s = (char *)string;
    while (*s) {
        if (*s == cc)
            sp = s;
        s++;
    }
    if (cc == 0)
        sp = s;
    return sp;
}

void Q_strncpyz(char *dest, const char *src, int destsize)
{
    if (!src) {
        Com_Error(ERR_FATAL, "Q_strncpyz: NULL src");
    }
    destsize--;
    if (destsize >= 0) {
        strncpy(dest, src, destsize);
        dest[destsize] = 0;
    }
}

int Q_stricmpn(const char *left, const char *right, int remaining)
{
    int a, b;

    do {
        a = *left++;
        b = *right++;
        if (!remaining--)
            return 0;
        if (a != b) {
            if (a >= 'a' && a <= 'z')
                a -= 'a' - 'A';
            if (b >= 'a' && b <= 'z')
                b -= 'a' - 'A';
            if (a != b)
                return a < b ? -1 : 1;
        }
    } while (a);
    return 0;
}

int Q_strncmp(const char *left, const char *right, int remaining)
{
    int a, b;

    do {
        a = *left++;
        b = *right++;
        if (!remaining--)
            return 0;
        if (a != b)
            return a < b ? -1 : 1;
    } while (a);
    return 0;
}

int Q_stricmp(const char *s1, const char *s2)
{
    return Q_stricmpn(s1, s2, 99999);
}

char *Q_strlwr(char *s1)
{
    char *s;

    s = s1;
    while (*s) {
        *s = tolower(*s);
        s++;
    }
    return s1;
}

char *Q_strupr(char *s1)
{
    char *s;

    s = s1;
    while (*s) {
        *s = toupper(*s);
        s++;
    }
    return s1;
}

void Q_strcat(char *dest, int size, const char *src)
{
    int l1;

    l1 = strlen(dest);
    if (l1 >= size) {
        Com_Error(ERR_FATAL, "Q_strcat: already overflowed");
    }
    Q_strncpyz(dest + l1, src, size - l1);
}

int Q_vsnprintf(char *dest, const char *fmt, char *argptr, int size)
{
    int len;
    char bigbuffer[2048];

    len = vsprintf(bigbuffer, fmt, argptr);
    if (len >= sizeof(bigbuffer)) {
        Com_Error(ERR_FATAL, "Q_vsprintf: overflow");
    }
    Q_strncpyz(dest, bigbuffer, size);
    if (len > size) {
        len = size;
    }
    return len;
}

void Com_sprintf(char *dest, int size, const char *fmt, ...)
{
    int len;
    char *argptr;
    char bigbuffer[4096];

    VA_START(argptr, fmt);
    len = vsprintf(bigbuffer, fmt, argptr);
    if (len >= sizeof(bigbuffer)) {
        Com_Error(ERR_FATAL, "Com_sprintf: overflow");
    }
    Q_strncpyz(dest, bigbuffer, size);
}

int Com_sprintfLen(char *dest, int size, const char *fmt, ...)
{
    int len;
    char *argptr;
    char buffer[1024];

    VA_START(argptr, fmt);
    len = Q_vsnprintf(buffer, fmt, argptr, sizeof(buffer));
    Q_strncpyz(dest, buffer, size);
    return len;
}

char *va(char *format, ...)
{
    char *argptr;
    static char string[2][256];
    static int index = 0;
    char *buf;

    buf = string[index & 1];
    index++;

    VA_START(argptr, format);
    Q_vsnprintf(buf, format, argptr, sizeof(string[0]));

    return buf;
}

char *Info_ValueForKey(const char *s, const char *key)
{
    char pkey[BIG_INFO_KEY];
    static char value[2][BIG_INFO_VALUE];
    static int valueindex = 0;
    char *o;

    if (!s || !key) {
        return "";
    }

    if (strlen(s) >= BIG_INFO_STRING) {
        Com_Error(ERR_DROP, "Info_ValueForKey: oversize infostring");
    }

    valueindex ^= 1;
    if (*s == '\\') {
        s++;
    }
    while (1) {
        o = pkey;
        while (*s != '\\') {
            if (!*s) {
                return "";
            }
            *o++ = *s++;
        }
        *o = 0;
        s++;

        o = value[valueindex];

        while (*s != '\\' && *s) {
            *o++ = *s++;
        }
        *o = 0;

        if (!Q_stricmp(key, pkey)) {
            return value[valueindex];
        }

        if (!*s) {
            break;
        }
        s++;
    }

    return "";
}

void Info_NextPair(const char **head, char *key, char *value)
{
    char *o;
    const char *s;

    s = *head;
    if (*s == '\\')
        s++;
    key[0] = 0;
    value[0] = 0;
    o = key;
    while (*s != '\\') {
        if (!*s) {
            *o = 0;
            *head = s;
            return;
        }
        *o++ = *s++;
    }
    *o = 0;
    s++;
    o = value;
    while (*s != '\\' && *s)
        *o++ = *s++;
    *o = 0;
    *head = s;
}

void Info_RemoveKey(char *s, const char *key)
{
    char *start;
    char pkey[MAX_INFO_KEY];
    char value[MAX_INFO_VALUE];
    char *o;

    if (strlen(s) >= MAX_INFO_STRING) {
        Com_Error(ERR_DROP, "Info_RemoveKey: oversize infostring");
    }

    if (strchr(key, '\\')) {
        return;
    }

    while (1) {
        start = s;
        if (*s == '\\') {
            s++;
        }
        o = pkey;
        while (*s != '\\') {
            if (!*s) {
                return;
            }
            *o++ = *s++;
        }
        *o = 0;
        s++;

        o = value;
        while (*s != '\\' && *s) {
            if (!*s) {
                return;
            }
            *o++ = *s++;
        }
        *o = 0;

        if (!strcmp(key, pkey)) {
            strcpy(start, s);
            return;
        }

        if (!*s) {
            return;
        }
    }
}

qboolean Info_Validate(const char *s)
{
    if (strchr(s, '\"')) {
        return qfalse;
    }
    if (strchr(s, ';')) {
        return qfalse;
    }
    return qtrue;
}

void Info_SetValueForKey(char *s, const char *key, const char *value)
{
    char tvalue[MAX_INFO_VALUE];
    char newi[MAX_INFO_STRING];
    int i, len;
    char c;
    char *p;

    if (strlen(s) >= MAX_INFO_STRING) {
        Com_Error(ERR_DROP, "Info_SetValueForKey: oversize infostring");
    }

    if (strchr(key, '\\') || strchr(key, ';') || strchr(key, '\"')) {
        return;
    }

    Q_strncpyz(tvalue, value, sizeof(tvalue));
    len = strlen(tvalue);
    p = tvalue;
    for (i = 0; i < len; i++) {
        c = *p;
        if (c == '\\' || c == ';' || c == '\"') {
            *p = '.';
        }
        p++;
    }

    Info_RemoveKey(s, key);
    if (!value || !len) {
        return;
    }

    Com_sprintf(newi, sizeof(newi), "\\%s\\%s", key, tvalue);

    if (strlen(newi) + strlen(s) > MAX_INFO_STRING) {
        Com_DPrintf("Info string length exceeded\n");
        return;
    }

    strcat(s, newi);
}

void Info_Print(const char *s)
{
    char key[512];
    char value[512];
    char *o;
    int l;

    if (*s == '\\') {
        s++;
    }
    while (*s) {
        o = key;
        while (*s && *s != '\\') {
            *o++ = *s++;
        }

        l = o - key;
        if (l < 20) {
            memset(o, ' ', 20 - l);
            key[20] = 0;
        } else {
            *o = 0;
        }
        Com_Printf("%s", key);

        if (!*s) {
            Com_Printf("MISSING VALUE\n");
            return;
        }

        o = value;
        s++;
        while (*s && *s != '\\') {
            *o++ = *s++;
        }
        *o = 0;

        if (*s) {
            s++;
        }
        Com_Printf("%s\n", value);
    }
}

void Zone_Check(memzone_t *zone)
{
    memblock_t *block;

    if (!zone) {
        return;
    }
    for (block = zone->blocklist.next; block != &zone->blocklist; block = block->next) {
        if (block->id != ZONEID && block->id != FREEID) {
            Com_Error(ERR_FATAL, "Zone_Check: %s Memory corrupted, Bad tag", zone->name);
        }
        if (block->next != &zone->blocklist && (byte *)block + block->size != (byte *)block->next) {
            Com_Error(ERR_FATAL, "Zone_Check: %s Memory corrupted, bad size", zone->name);
        }
        if (block->next->prev != block || block->prev->next != block) {
            Com_Error(ERR_FATAL, "Zone_Check: %s Memory corrupted, bad links", zone->name);
        }
    }
}

void Zone_PrintStats(memzone_t *zone)
{
    memblock_t *block;
    int count, used, free, ready;

    if (!zone) {
        return;
    }
    Zone_Check(zone);
    Com_DPrintf("\n%s Memory\n----------------\n", zone->name);
    ready = 0;
    free = 0;
    used = 0;
    count = 0;
    for (block = zone->blocklist.next; block != &zone->blocklist; block = block->next) {
        if (block->id == ZONEID) {
            used += block->size;
        } else {
            free += block->size;
            if (ready < block->size) {
                ready = block->size;
            }
        }
        count++;
    }
    Com_DPrintf("blocks: %d\n", count);
    Com_DPrintf("used:   %d\n", used);
    Com_DPrintf("free:   %d\n", free);
    Com_DPrintf("ready:  %d\n", ready);
}

void *Zone_Alloc(memzone_t *zone, int size)
{
    memblock_t *rover, *new;

    size = (size + sizeof(memblock_t) + 3) & ~3;
    rover = zone->rover;
    do {
        if (rover->id == FREEID && size <= rover->size) {
            break;
        }
        rover = rover->next;
        if (rover == zone->rover) {
            return NULL;
        }
    } while (1);

    if (rover->size - size >= MINFRAGMENT) {
        new = (memblock_t *)((byte *)rover + size);
        new->id = FREEID;
        new->size = rover->size - size;
        new->next = rover->next;
        new->next->prev = new;
        new->prev = rover;
        rover->size = size;
        rover->next = new;
    }
    rover->id = ZONEID;
    zone->rover = rover->next;
    return (byte *)rover + sizeof(memblock_t);
}

void Zone_Free(memzone_t *zone, void *ptr)
{
    memblock_t *block, *other;

    if (!ptr) {
        Com_Error(ERR_FATAL, "Zone_Free: NULL %s pointer", zone->name);
    }
    block = (memblock_t *)((byte *)ptr - sizeof(memblock_t));
    if (block->id != ZONEID) {
        Com_Error(ERR_FATAL, "Zone_Free: Bad %s tag", zone->name);
    }
    block->id = FREEID;

    other = block->prev;
    if (other != &zone->blocklist && other->id == FREEID) {
        block = block->prev;
        block->size += block->next->size;
        block->next = block->next->next;
        block->next->prev = block;
    }
    other = block->next;
    if (other != &zone->blocklist && other->id == FREEID) {
        block->size += block->next->size;
        block->next = block->next->next;
        block->next->prev = block;
    }
    zone->rover = block;
}

void *Zone_AllocAligned(memzone_t *zone, int size)
{
    memblock_t *rover, *new;

    size = (size + 32 + 31) & ~31;
    rover = zone->rover;
    do {
        if (rover->id == FREEID && size <= rover->size) {
            break;
        }
        rover = rover->next;
        if (rover == zone->rover) {
            return NULL;
        }
    } while (1);

    if (rover->size - size >= MINFRAGMENT) {
        new = (memblock_t *)((byte *)rover + size);
        new->id = FREEID;
        new->size = rover->size - size;
        new->next = rover->next;
        new->next->prev = new;
        new->prev = rover;
        rover->size = size;
        rover->next = new;
    }
    rover->id = ZONEID;
    zone->rover = rover->next;
    memset((byte *)rover + 32, 0, size - 32);
    return (byte *)rover + 32;
}

void Zone_FreeAligned(memzone_t *zone, void *ptr)
{
    memblock_t *block, *other;

    if (!ptr) {
        Com_Error(ERR_FATAL, "Zone_Free: NULL %s pointer", zone->name);
    }
    block = (memblock_t *)((byte *)ptr - 32);
    if (block->id != ZONEID) {
        Com_Error(ERR_FATAL, "Zone_Free: Bad %s tag", zone->name);
    }
    block->id = FREEID;

    other = block->prev;
    if (other != &zone->blocklist && other->id == FREEID) {
        block = block->prev;
        block->size += block->next->size;
        block->next = block->next->next;
        block->next->prev = block;
    }
    other = block->next;
    if (other != &zone->blocklist && other->id == FREEID) {
        block->size += block->next->size;
        block->next = block->next->next;
        block->next->prev = block;
    }
    zone->rover = block;
}

void *Zone_ReallocAligned(memzone_t *zone, void *ptr, int size)
{
    memblock_t *block;
    int oldsize;
    void *newptr;

    block = (memblock_t *)((byte *)ptr - 32);
    if (block->id != ZONEID) {
        Com_Error(ERR_FATAL, "Zone_Free: Bad %s tag", zone->name);
    }
    oldsize = block->size - 32;
    newptr = Zone_AllocAligned(zone, size);
    if (!newptr) {
        return NULL;
    }
    Com_Memcpy(newptr, ptr, size > oldsize ? oldsize : size);
    Zone_FreeAligned(zone, ptr);
    return newptr;
}

memzone_t *Z_CreateZone(void *buf, int size, const char *name)
{
    memzone_t *zone;
    memblock_t *block;
    long base;

    base = ((long)buf + 31) & ~31;
    zone = (memzone_t *)base;
    block = (memblock_t *)(base + 32);
    block->id = FREEID;
    block->size = size - (long)block + (unsigned long)buf;
    block->prev = &zone->blocklist;
    block->next = &zone->blocklist;
    zone->blocklist.next = block;
    zone->blocklist.prev = block;
    zone->blocklist.id = ZONEID;
    zone->blocklist.size = 0;
    Q_strncpyz(zone->name, name, sizeof(zone->name));
    zone->size = size;
    zone->rover = block;
    return zone;
}
