/* Shinobi fmMng: flash bank manager. Packets are logged on flash and cached in the caller's work area. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef long Sint32;
typedef unsigned long Uint32;
enum bool { false, true };
typedef enum bool Bool;

#define NULL ((void *)0)
#define PKT 64
#define PKT_DATA 60
#define PKT_CRC_SPAN (PKT - 2)
#define MAP_CLUSTER 32768
#define UNUSED_OFS 0xffff
#define MAGIC "KATANA_FLASH____"
#define MAGIC_LEN 16
#define MAGIC_FREE 4
#define HDR_LEN 18
#define T_LOG 0
#define T_SEALED 1
#define M_IDLE 0
#define M_READ 1
#define M_WRITE 2
#define S_IDLE 0
#define S_DONE 1
#define S_BUSY 2
#define S_ERR 3
#define E_READ (-1)
#define E_WRITE (-2)
#define E_ERASE (-3)
#define E_CRC (-4)
#define E_OFS (-5)
#define E_TYPE (-6)
#define E_BANK (-7)
#define E_FORMAT (-8)
#define E_BUSY (-9)
#define E_FULL (-10)
#define E_CLOSED (-11)
#define MORE 1
#define FL_ERR (-1)
#define BANKS 5
/* write phases: append to the log; if it is full, erase the bank and rewrite it from the cache */
#define W_APPEND 0
#define W_ERASE 1
#define W_REWRITE 2

typedef struct {
    char magic[MAGIC_LEN];
    Sint8 bank;
    Sint8 type;
    Sint8 pad[PKT - HDR_LEN];
} Header;

typedef struct {
    Uint16 ofs;
    Uint8 data[PKT_DATA];
    Uint16 crc;
} Packet;

typedef struct {
    Sint16 bank;
    Sint16 type;
    Sint32 addr;
    Sint32 size;
    void *cache;
    Sint32 used;    /* packets in the log */
    Sint32 slots;   /* log capacity, also the number of offsets */
    Sint32 mapLen;  /* packets taken by the used-bit map */
    Sint32 mode;
    Sint32 stat;
    Sint32 phase;
    Sint32 ofs;
    Sint32 err;
    void *buf;
    Sint8 tmp[PKT];
} Bank;

typedef struct {
    Sint32 addr;
    Sint32 size;
} FlashInfo;

const char *const fmgBuild = "\nfmMng Ver 1.04 Build:Sep 29 2000 10:23:10\n";

Uint32 fmcalccrc(Sint32 size, const Uint8 *data);
Sint32 syBtFlGetInfo(Sint32 part, FlashInfo *info);
Sint32 syBtFlRead(Sint32 addr, void *buf, Sint32 size);
Sint32 syBtFlWrite(Sint32 addr, void *buf, Sint32 size);
Sint32 syBtFlDeleteSct(Sint32 addr);

static Bank *cur = NULL;
static Bank bankRec;

static Bool same(const char *a, const char *b, Sint32 n)
{
    while (n-- > 0) {
        if (*a++ != *b++)
            return false;
    }
    return true;
}

static void copyLongs(const void *from, void *to, Sint32 bytes)
{
    const Sint32 *s = from;
    Sint32 *d = to;

    bytes /= 4;
    while (bytes-- > 0)
        *d++ = *s++;
}

static void copyBytes(const Uint8 *s, Uint8 *d, Sint32 n)
{
    while (n-- > 0)
        *d++ = *s++;
}

static void blank(Sint8 *p, Sint32 n)
{
    for (; n > 0; n--)
        *p++ = -1;
}

/* used packets = clear map bits before the first set one */
static Sint32 countUsed(const Uint8 *map, Sint32 mapLen)
{
    Sint32 cnt = 0;
    Sint32 n;

    for (n = mapLen * PKT; n > 0; n--) {
        Sint8 b = *map++;
        Sint32 k;

        for (k = 8; k > 0; k--) {
            if (b & 0x80)
                return cnt;
            b <<= 1;
            cnt++;
        }
    }
    return cnt;
}

static Sint32 buildMap(Sint32 used, Sint8 *map, Sint32 mapLen)
{
    Sint32 n;
    Sint32 k;

    for (n = mapLen * PKT; n > 0; n--) {
        if (used >= 8) {
            *map++ = 0;
            used -= 8;
        } else if (used > 0) {
            /* left unset as on the disc; the eight shifts discard it */
            Uint8 b;

            for (k = 0; k < 8; k++) {
                b <<= 1;
                if (used > 0)
                    used--;
                else
                    b |= 1;
            }
            *map++ = b;
        } else {
            *map++ = -1;
        }
    }
    return 0;
}

static Bool dropIfBlank(Bank *bk, Packet *pk)
{
    Uint8 *p = pk->data;
    Sint32 n;
    Uint16 crc;

    (void)bk;
    for (n = PKT_DATA; n > 0; n--) {
        if (*p++ != 0xff)
            return false;
    }
    crc = fmcalccrc(PKT_CRC_SPAN, (Uint8 *)pk);
    if (pk->crc != crc)
        return false;
    p = (Uint8 *)pk;
    for (n = PKT; n > 0; n--)
        *p++ = 0xff;
    return true;
}

static Sint32 loadCache(Bank *bk)
{
    Sint32 base = bk->addr;
    Uint8 *c = bk->cache;
    Sint32 rc;
    Sint32 mapAt;
    Sint32 left;
    Sint32 at;
    Uint16 crc;
    Packet *pk;

    rc = syBtFlRead(base, c, PKT);
    if (rc == FL_ERR)
        return E_READ;
    mapAt = (bk->slots + 1) * PKT;
    rc = syBtFlRead(base + mapAt, c + mapAt, bk->mapLen * PKT);
    if (rc == FL_ERR)
        return E_READ;
    bk->used = left = countUsed(c + mapAt, bk->mapLen);
    at = base + PKT;
    if (bk->type == T_LOG) {
        pk = (Packet *)bk->tmp;
        for (; left > 0; left--, at += PKT) {
            rc = syBtFlRead(at, pk, PKT);
            if (rc == FL_ERR)
                return E_READ;
            if (pk->ofs == UNUSED_OFS)
                break;
            crc = fmcalccrc(PKT_CRC_SPAN, (Uint8 *)pk);
            if (pk->crc == crc && pk->ofs < bk->slots)
                copyLongs(pk, c + ((pk->ofs + 1) * PKT), PKT);
        }
        return 0;
    }
    return E_TYPE;
}

static Sint32 storeCache(Bank *bk)
{
    Sint32 base = bk->addr;
    Sint32 at;
    Sint32 mapAt;
    Sint32 rc;
    Sint32 n;
    Sint32 left;
    Packet *pk;

    if (bk->type == T_LOG) {
        pk = bk->cache;
        at = base;
        rc = syBtFlWrite(base, pk++, PKT);
        if (rc != PKT)
            return E_WRITE;
        at += PKT;
        n = 0;
        for (left = bk->slots; left > 0; left--, pk++) {
            if (pk->ofs != UNUSED_OFS) {
                if (!dropIfBlank(bk, pk)) {
                    rc = syBtFlWrite(at, pk, PKT);
                    if (rc != PKT)
                        return E_WRITE;
                    at += PKT;
                    n++;
                }
            }
        }
        mapAt = (bk->slots + 1) * PKT;
        buildMap(n, (Sint8 *)pk, bk->mapLen);
        rc = syBtFlWrite(base + mapAt, pk, bk->mapLen * PKT);
        if (rc != bk->mapLen * PKT)
            return E_WRITE;
        bk->used = n;
        return 0;
    }
    return E_TYPE;
}

static Sint32 append(Bank *bk)
{
    Packet *pk;
    Sint32 rc;
    Sint32 at;
    Sint32 mapAt;
    Uint16 crc;

    if (bk->type == T_LOG) {
        pk = (Packet *)bk->tmp;
        pk->ofs = bk->ofs;
        copyBytes(bk->buf, pk->data, PKT_DATA);
        crc = fmcalccrc(PKT_CRC_SPAN, (Uint8 *)pk);
        pk->crc = crc;
        at = (bk->ofs + 1) * PKT;
        copyLongs(pk, (Uint8 *)bk->cache + at, PKT);
        if (bk->used >= bk->slots)
            return E_FULL;
        mapAt = (bk->slots + 1) * PKT;
        buildMap(bk->used + 1, (Sint8 *)bk->cache + mapAt, bk->mapLen);
        rc = syBtFlWrite(bk->addr + mapAt, (Uint8 *)bk->cache + mapAt, bk->mapLen * PKT);
        if (rc != bk->mapLen * PKT)
            return E_WRITE;
        at = (bk->used + 1) * PKT;
        bk->used++;
        rc = syBtFlWrite(bk->addr + at, pk, PKT);
        if (rc != PKT)
            return E_WRITE;
        return 0;
    }
    return E_TYPE;
}

static Sint32 fetch(Bank *bk)
{
    Packet *slot;
    Uint16 crc;

    if (bk->type == T_LOG) {
        slot = (Packet *)((Uint8 *)bk->cache + ((bk->ofs + 1) * PKT));
        copyBytes(slot->data, bk->buf, PKT_DATA);
        if (slot->ofs != UNUSED_OFS) {
            crc = fmcalccrc(PKT_CRC_SPAN, (Uint8 *)slot);
            if (slot->crc != crc)
                return E_CRC;
        }
        return 0;
    }
    return E_TYPE;
}

static Sint32 writeStep(Bank *bk)
{
    Sint32 rc;
    Sint32 r;

    switch (bk->phase) {
    case W_APPEND:
        r = append(bk);
        if (r == E_FULL) {
            bk->phase = W_ERASE;
            rc = MORE;
        } else {
            rc = r;
        }
        break;
    case W_ERASE:
        rc = syBtFlDeleteSct(bk->addr);
        if (rc == FL_ERR) {
            rc = E_ERASE;
        } else {
            bk->phase = W_REWRITE;
            rc = MORE;
        }
        break;
    case W_REWRITE:
        rc = storeCache(bk);
        break;
    default:
        rc = E_WRITE;
        break;
    }
    return rc;
}

Sint32 fmMngInit(Sint32 bank, void *work)
{
    FlashInfo fi;
    Sint32 rc;
    Header *h;

    if (bank < 1 || bank >= BANKS)
        return E_BANK;
    cur = &bankRec;
    syBtFlGetInfo(bank, &fi);
    cur->bank = bank;
    cur->addr = fi.addr;
    cur->size = fi.size;
    cur->mapLen = (cur->size + (MAP_CLUSTER - 1)) >> 15;
    cur->slots = (cur->size >> 6) - cur->mapLen - 1;
    cur->cache = work;
    cur->mode = M_IDLE;
    cur->stat = S_IDLE;
    cur->err = 0;
    rc = syBtFlRead(cur->addr, cur->tmp, PKT);
    if (rc == FL_ERR)
        return E_READ;
    h = (Header *)cur->tmp;
    rc = same(h->magic, MAGIC, MAGIC_LEN - MAGIC_FREE);
    if (!rc)
        return E_FORMAT;
    if (cur->bank != h->bank)
        return E_FORMAT;
    cur->type = h->type;
    if (cur->type != T_LOG && cur->type != T_SEALED)
        return E_FORMAT;
    blank(cur->cache, cur->size);
    rc = loadCache(cur);
    if (rc != 0)
        return rc;
    return 0;
}

Sint32 fmMngFormat(Sint32 type)
{
    Header *h;
    Sint32 rc;

    if (cur == NULL)
        return E_CLOSED;
    if (type != T_LOG && type != T_SEALED)
        return E_TYPE;
    rc = syBtFlDeleteSct(cur->addr);
    if (rc != 0)
        return E_ERASE;
    h = (Header *)cur->tmp;
    copyBytes((const Uint8 *)MAGIC, (Uint8 *)h->magic, MAGIC_LEN);
    cur->type = type;
    h->type = type;
    h->bank = cur->bank;
    rc = syBtFlWrite(cur->addr, h, HDR_LEN);
    if (rc != HDR_LEN)
        return E_WRITE;
    blank(cur->cache, cur->size);
    rc = loadCache(cur);
    if (rc != 0)
        return rc;
    return 0;
}

Sint32 fmMngRead(Sint32 ofs, void *buf)
{
    if (cur == NULL)
        return E_CLOSED;
    if (cur->mode != M_IDLE)
        return E_BUSY;
    if (ofs < 0 || ofs >= cur->slots)
        return E_OFS;
    cur->mode = M_READ;
    cur->stat = S_BUSY;
    cur->ofs = ofs;
    cur->buf = buf;
    return 0;
}

Sint32 fmMngWrite(Sint32 ofs, void *buf)
{
    if (cur == NULL)
        return E_CLOSED;
    if (cur->mode != M_IDLE)
        return E_BUSY;
    if (ofs < 0 || ofs >= cur->slots)
        return E_OFS;
    cur->mode = M_WRITE;
    cur->stat = S_BUSY;
    cur->ofs = ofs;
    cur->buf = buf;
    cur->phase = W_APPEND;
    return 0;
}

Sint32 fmMngExecServer(void)
{
    if (cur == NULL)
        return S_IDLE;
    switch (cur->mode) {
    case M_IDLE:
        break;
    case M_READ: {
        Sint32 r = fetch(cur);

        cur->mode = M_IDLE;
        if (r != 0)
            cur->stat = S_ERR;
        else
            cur->stat = S_DONE;
        cur->err = r;
        break;
    }
    case M_WRITE: {
        Sint32 r = writeStep(cur);

        if (r == MORE)
            break;
        cur->mode = M_IDLE;
        if (r != 0)
            cur->stat = S_ERR;
        else
            cur->stat = S_DONE;
        cur->err = r;
        break;
    }
    default:
        cur->mode = M_IDLE;
        cur->stat = S_IDLE;
        break;
    }
    return cur->stat;
}

Sint32 fmMngGetErr(void)
{
    if (cur == NULL)
        return E_CLOSED;
    return cur->err;
}

void fmMngFinish(void)
{
    cur = NULL;
}

Sint32 fmMngRefresh(void)
{
    Sint32 rc;

    if (cur == NULL)
        return E_CLOSED;
    rc = syBtFlDeleteSct(cur->addr);
    if (rc == FL_ERR)
        rc = E_ERASE;
    else
        rc = storeCache(cur);
    return rc;
}

Sint32 fmMngGetFree(void)
{
    if (cur == NULL)
        return E_CLOSED;
    return cur->slots - cur->used;
}
