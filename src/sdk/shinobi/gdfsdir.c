/* Shinobi gdFs 1.11 directories: ISO 9660 directory records and path table search. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef long Bool;

#define SECTOR 2048
#define IS_DIR 2

typedef struct {
    Sint32 fad;
    Sint32 fsize;
    Uint8 flag;
    Uint8 sid;
    Sint8 name[32];
    Sint8 pad[2];
} DirEnt;

typedef struct {
    Sint32 count;
    Sint32 max;
    Sint32 fad;
    Sint32 pad;
    DirEnt ent[1];
} DirTbl, *GDFS_DIRREC;

/* ISO 9660 path table record: name length, extended attribute length, little-endian extent, parent record
   number from 1, then the name, padded to an even length */
typedef struct {
    Uint8 len;
    Uint8 ext;
    Uint8 extent[4];
    Uint8 parent[2];
    char name[1];
} PathRec;

Sint32 gdFsReadWG(Sint32 fad, Sint32 nsct, void *buf);
Sint32 gdFsGetLE4(const Uint8 *p);
void gdFsMemcpy(const void *src, void *dst, Sint32 n);

static char upper(char c)
{
    if (c >= 'a' && c <= 'z') {
        c -= 'a' - 'A';
    }
    return c;
}

void gdFsMemcpy(const void *src, void *dst, Sint32 n)
{
    const char *s = src;
    char *d = dst;

    while (n > 0) {
        *d++ = *s++;
        n--;
    }
}

/* Return 1 if the first n chars of rec and str match, ignoring case. If rec ends before
   n chars, str must end there too. */
static Bool prefixEq(const char *rec, const char *str, Sint32 n)
{
    while (n > 0) {
        if (*rec != '\0') {
            if (upper(*rec++) != upper(*str++)) {
                return 0;
            }
        } else {
            if (*str == '\0') {
                return 1;
            }
            return 0;
        }
        n--;
    }
    return 1;
}

static Bool exactEq(const char *a, const char *b)
{
    while (*a != '\0') {
        if (*a++ != *b++) {
            return 0;
        }
    }
    if (*b != '\0') {
        return 0;
    }
    return 1;
}

static Bool caseEq(const char *a, const char *b)
{
    while (*a != '\0') {
        if (upper(*a++) != upper(*b++)) {
            return 0;
        }
    }
    if (*b != '\0') {
        return 0;
    }
    return 1;
}

static Sint32 partLen(const char *p, const char *seps)
{
    const char *s;
    Sint32 n = 0;

    while (*p != '\0') {
        for (s = seps; *s != '\0'; s++) {
            if (*p == *s) {
                return n;
            }
        }
        p++;
        n++;
    }
    return n;
}

#define NAME_KEY_SEED 218

/* Names that differ only in case share a key, so gdFsSearchName compares only the names whose key matches. */
static Sint32 nameKey(const char *p)
{
    Uint32 sum = NAME_KEY_SEED;

    while (*p != '\0') {
        sum += (Uint8)upper(*p++);
    }
    return (Uint8)(sum >> 2);
}

/* Decode one directory record into e; returns its length, 0 at the sector's padding. */
static Sint32 readRec(Uint8 *r, DirEnt *e)
{
    Sint32 n;

    if (r[0] < 34) {
        return 0;
    }
    gdFsMemcpy(r + 2, &e->fad, 4);
    gdFsMemcpy(r + 10, &e->fsize, 4);
    e->flag = r[25];
    n = r[32];
    if (!(e->flag & IS_DIR)) {
        n -= 2;
    }
    gdFsMemcpy(r + 33, e->name, n);
    e->name[n] = '\0';
    if (e->flag & IS_DIR) {
        if (e->name[0] == 0) {
            e->name[0] = '.';
        } else if (e->name[0] == 1) {
            e->name[0] = '.';
            e->name[1] = '.';
            e->name[2] = '\0';
        }
    }
    e->sid = nameKey((const char *)e->name);
    return r[0];
}

Sint32 gdFsGetDirEnt(Uint8 *buf, Sint32 fad, GDFS_DIRREC d, Sint32 size)
{
    Uint8 *r;
    DirEnt *e = d->ent;
    Uint8 *end;
    Sint32 n;
    Sint32 max;
    Sint32 rc;

    if (d->fad == fad) {
        return 0;
    }
    d->fad = fad;
    n = 0;
    max = d->max;
    end = buf + SECTOR;
    while (size > 0) {
        rc = gdFsReadWG(fad, 1, buf);
        if (rc != 0) {
            d->fad = 0;
            return rc;
        }
        r = buf;
        while (n < max) {
            if ((rc = readRec(r, e)) == 0) {
                break;
            }
            /* the "." record carries the directory's real size */
            if (n == 0 && e->fsize != size) {
                size = e->fsize;
            }
            r += rc;
            e++;
            n++;
            if (r >= end) {
                break;
            }
        }
        if (n >= max) {
            break;
        }
        size -= SECTOR;
        fad++;
    }
    d->count = n;
    if (n == max && size != 0) {
        if (size != SECTOR) {
            goto over;
        }
        if (r < end) {
            if (*r != 0) {
            over:
                d->fad = 0;
                return -12;
            }
        }
    }
    return 0;
}

Sint32 gdFsSearchName(const char *name, GDFS_DIRREC d, Bool exact)
{
    Sint32 count = d->count;
    DirEnt *e = d->ent;
    Uint8 key = nameKey(name);
    Sint32 n;

    for (n = 0; n < count; n++, e++) {
        if (e->sid == key) {
            if (exact == 1) {
                if (exactEq(name, (const char *)e->name) == 1) {
                    return n + 1;
                }
            } else {
                if (caseEq(name, (const char *)e->name) == 1) {
                    return n + 1;
                }
            }
        }
    }
    return 0;
}

/* Find path in the path table; 0 if it isn't there or a read fails. Records may straddle sectors, so the tail
   is copied in front of buf, which needs room there for one record. */
Sint32 gdFsSearchPath(Uint8 *buf, Sint32 fad, Sint32 size, const char *path)
{
    Sint32 parent;
    Sint32 no;
    Sint32 len;
    const char *name;
    Uint8 *p;
    Uint8 *end;
    PathRec *cur;
    PathRec *rec;
    Uint16 up;
    Sint32 rc;
    Sint32 step;
    Sint32 done;

    parent = 1;
    done = 0;
    no = 1;
    name = path + 1;
    p = buf + SECTOR;
    len = 0;
    cur = (PathRec *)p;
    end = (Uint8 *)cur;
    for (;;) {
        cur = (PathRec *)p;
        if (p >= end || cur->len + (cur->len & 1) + 8 + p >= end) {
            step = buf + SECTOR - p;
            cur = (PathRec *)(buf - step);
            gdFsMemcpy(p, cur, step);
            rc = gdFsReadWG(fad, 1, buf);
            if (rc != 0) {
                break;
            }
            p = (Uint8 *)cur;
            fad++;
        }
        rec = cur;
        gdFsMemcpy(rec->parent, &up, 2);
        if (up == parent && (no == 1 || (rec->len == len && prefixEq(rec->name, name, len)))) {
            name += len;
            parent = no;
            if (*name == '\0') {
                return gdFsGetLE4(rec->extent);
            }
            if (no != 1) {
                name++;
            }
            len = partLen(name, "/\\");
        }
        no++;
        done += step = rec->len + (rec->len & 1) + 8;
        p += step;
        if (done >= size) {
            break;
        }
    }
    return 0;
}

/* Same walk, but path starts inside first, the app root's directory, instead of the disc's root. */
Sint32 gdFsSearchPath_dds(Uint8 *buf, Sint32 fad, Sint32 size, const char *path, const char *first)
{
    Sint32 parent;
    Sint32 no;
    Sint32 done;
    Sint32 len;
    Bool atRoot;
    Sint32 rootLen;
    Sint32 want;
    const char *match;
    const char *s;
    const char *name;
    Uint8 *p;
    Uint8 *end;
    PathRec *cur;
    PathRec *rec;
    Uint16 up;
    Sint32 step;
    Sint32 rc;

    name = path;
    atRoot = 1;
    rootLen = 0;
    s = first;
    while (*s++ != '\0') {
        rootLen++;
    }
    name++;
    parent = 1;
    no = 1;
    done = 0;
    p = buf + SECTOR;
    cur = (PathRec *)p;
    end = (Uint8 *)cur;
    len = 0;
    do {
        cur = (PathRec *)p;
        if (p >= end || cur->len + (cur->len & 1) + 8 + p >= end) {
            step = buf + SECTOR - p;
            cur = (PathRec *)(buf - step);
            gdFsMemcpy(p, cur, step);
            rc = gdFsReadWG(fad, 1, buf);
            if (rc != 0) {
                break;
            }
            p = (Uint8 *)cur;
            fad++;
        }
        rec = cur;
        gdFsMemcpy(rec->parent, &up, 2);
        if (up == parent) {
            if (no == 1) {
                parent = no;
            } else {
                if (atRoot == 1) {
                    want = rootLen;
                    match = first;
                } else {
                    want = len;
                    match = name;
                }
                if (rec->len == want && prefixEq((const char *)rec->name, match, want)) {
                    if (!atRoot) {
                        name += len;
                    }
                    if (*name == '\0') {
                        return gdFsGetLE4(rec->extent);
                    }
                    /* the one-pass loops, here and around no++, are only there to match SHC's branches */
                    if (atRoot == 1) {
                        for (;;) {
                            atRoot = 0;
                            break;
                        }
                    } else if (no != 1) {
                        name++;
                    }
                    len = partLen(name, "/\\");
                    parent = no;
                }
            }
        }
        for (;;) {
            no++;
            break;
        }
        step = rec->len + (rec->len & 1) + 8, done += step;
        p += step;
    } while (done < size);
    return 0;
}
