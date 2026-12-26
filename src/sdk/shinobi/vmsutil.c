/* Shinobi vmsutil: build and parse VMU backup file images, guarded by a CRC-16. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;

#define NULL ((void *)0)
#define BLK 512
#define E_OK 0
#define E_PARAM ((Sint32)0xffffff00)
#define E_CRC ((Sint32)0xffffff20)
#define E_BADFILE ((Sint32)0xffffff21)
/* Largest image accepted on parse, in bytes before padding. */
#define IMG_MAX (1800 * BLK)

typedef struct {
    char vmsText[18];
    char menuText[34];
    Uint8 app[16];
    void *pal;
    void *icons;
    Uint16 nIcon;
    Uint16 speed;
    void *eyecatch;
    Uint16 eyeType;
    Uint16 rsv;
    void *data;
    Uint32 bytes;
} BuHeader;

/* On-card header: vmsText and menuText are space padded with no NUL, app is zero padded. crc covers the whole
   image before padding, with crc itself as 0. */
typedef struct {
    char vmsText[16];
    char menuText[32];
    Uint8 app[16];
    Uint16 nIcon;
    Uint16 speed;
    Uint16 eyeType;
    Uint16 crc;
    Uint32 bytes;
    Uint8 rsv[20];
    Uint16 pal[16];
} Image;

extern void *memset(void *d, int c, unsigned long n);
extern void *memcpy(void *d, const void *s, unsigned long n);

Uint16 buCalcCRC(const void *buf, Uint32 size);

static Uint32 iconLen[4] = {0, BLK, 2 * BLK, 3 * BLK};
static Uint32 eyeLen[4] = {0, 8064, 4544, 2048};

Sint32 buMakeBackupFileImage(void *buf, const BuHeader *h)
{
    Image *im;
    const char *s;
    char *d;
    int k;
    Uint32 nIco;
    Uint32 nEye;
    Uint32 total;
    Uint32 icoAt;
    Uint32 eyeAt;
    Uint32 datAt;
    Uint32 tail;

    if (h->nIcon == 0) {
        return E_PARAM;
    }
    if (h->nIcon > 3) {
        return E_PARAM;
    }
    if (h->eyeType > 3) {
        return E_PARAM;
    }
    if (h->pal == NULL) {
        return E_PARAM;
    }
    if (h->icons == NULL) {
        return E_PARAM;
    }
    if (h->eyeType != 0 && h->eyecatch == NULL) {
        return E_PARAM;
    }
    im = buf;
    memset(im, 0, 96);
    memset(im->vmsText, ' ', sizeof(im->vmsText));
    memset(im->menuText, ' ', sizeof(im->menuText));
    memset(im->app, 0, sizeof(im->app));
    d = im->vmsText;
    s = h->vmsText;
    for (k = 0; k < (int)sizeof(im->vmsText); k++) {
        if (!*s) {
            break;
        }
        *d++ = *s++;
    }
    d = im->menuText;
    s = h->menuText;
    for (k = 0; k < (int)sizeof(im->menuText); k++) {
        if (!*s) {
            break;
        }
        *d++ = *s++;
    }
    d = (char *)im->app;
    s = (const char *)h->app;
    for (k = 0; k < (int)sizeof(im->app); k++) {
        if (!*s) {
            break;
        }
        *d++ = *s++;
    }
    nIco = iconLen[h->nIcon & 3];
    nEye = eyeLen[h->eyeType & 3];
    total = sizeof(*im) + nIco + nEye + h->bytes;
    im->speed = h->speed;
    im->nIcon = h->nIcon;
    icoAt = sizeof(*im);
    if (h->eyeType == 0 || h->eyecatch == NULL) {
        im->eyeType = 0;
        eyeAt = 0;
    } else {
        im->eyeType = h->eyeType;
        eyeAt = sizeof(*im) + nIco;
    }
    if (h->bytes == 0 || h->data == NULL) {
        im->bytes = 0;
        datAt = 0;
    } else {
        im->bytes = h->bytes;
        datAt = sizeof(*im) + nIco + nEye;
    }
    if (nIco) {
        memcpy((char *)buf + 96, h->pal, sizeof(im->pal));
        memcpy((char *)buf + icoAt, h->icons, nIco);
    }
    if (nEye) {
        memcpy((char *)buf + eyeAt, h->eyecatch, nEye);
    }
    /* With data NULL but bytes set, the library still copies from address 0, and over the header because datAt is 0. */
    if (h->bytes) {
        memcpy((char *)buf + datAt, h->data, h->bytes);
    }
    tail = total & (BLK - 1);
    if (tail) {
        memset((char *)buf + total, 0, BLK - tail);
    }
    im->crc = buCalcCRC(buf, total);
    return total / BLK + (tail ? 1 : 0);
}

Sint32 buCalcBackupFileSize(Uint32 nIcon, Uint32 eyeType, Uint32 bytes)
{
    Uint32 total;

    if (nIcon == 0) {
        return E_PARAM;
    }
    if (nIcon > 3) {
        return E_PARAM;
    }
    if (eyeType > 3) {
        return E_PARAM;
    }
    total = iconLen[nIcon] + eyeLen[eyeType] + bytes + sizeof(Image);
    return total / BLK + ((total % BLK) ? 1 : 0);
}

Sint32 buAnalyzeBackupFileImage(BuHeader *h, const void *buf)
{
    Image *im = (Image *)buf;
    char *s;
    char *d;
    char *at;
    Uint32 nIco;
    Uint32 nEye;
    Uint32 total;
    int k;
    Uint16 want;
    Uint16 got;

    if (im->nIcon == 0) {
        return E_BADFILE;
    }
    if (im->nIcon > 3) {
        return E_BADFILE;
    }
    if (im->eyeType > 3) {
        return E_BADFILE;
    }
    if (im->bytes > IMG_MAX) {
        return E_BADFILE;
    }
    nIco = iconLen[im->nIcon];
    nEye = eyeLen[im->eyeType];
    total = nIco + nEye + im->bytes + sizeof(*im);
    if (total > IMG_MAX) {
        return E_BADFILE;
    }
    d = h->vmsText;
    s = im->vmsText;
    for (k = 0; k < (int)sizeof(im->vmsText); k++) {
        *d++ = *s++;
    }
    *d = 0;
    d = h->menuText;
    s = im->menuText;
    for (k = 0; k < (int)sizeof(im->menuText); k++) {
        *d++ = *s++;
    }
    *d = 0;
    d = (char *)h->app;
    s = (char *)im->app;
    for (k = 0; k < (int)sizeof(im->app); k++) {
        *d++ = *s++;
    }
    /* app has no room for the NUL: it lands on pal, which is set just below. */
    *d = 0;
    h->speed = im->speed;
    h->nIcon = im->nIcon;
    at = (char *)buf;
    h->pal = (char *)buf + 96;
    at += sizeof(*im);
    h->icons = at;
    at += nIco;
    h->eyeType = im->eyeType;
    if (!im->eyeType) {
        h->eyecatch = NULL;
    } else {
        h->eyecatch = at;
        at += nEye;
    }
    h->bytes = im->bytes;
    if (im->bytes == 0) {
        h->data = NULL;
    } else {
        h->data = at;
    }
    want = im->crc;
    im->crc = 0;
    got = buCalcCRC(buf, total);
    im->crc = want;
    if (got != want) {
        return E_CRC;
    }
    return E_OK;
}

/* CRC-16/XMODEM: polynomial 0x1021, zero seed, MSB first. */
Uint16 buCalcCRC(const void *buf, Uint32 size)
{
    Uint32 n;
    int b;
    Uint32 crc;
    const char *p;

    p = buf;
    crc = 0;
    for (n = 0; n < size; n++) {
        crc ^= (Uint32)*p++ << 8;
        for (b = 0; b < 8; b++) {
            if (crc & 0x8000) {
                crc = (crc << 1) ^ 0x1021;
            } else {
                crc = crc << 1;
            }
        }
    }
    return crc;
}
