/* Shinobi lcdvms: write 48x32 one-bit images to a VMU screen through Kaede block writes. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;

#define F_STORAGE 2
#define F_LCD 4
#define F_TIMER 8
/* A VMU reports exactly these functions. */
#define VMU_FUNCS (F_STORAGE | F_LCD | F_TIMER)
#define IMG_BYTES 192
#define LCD_OK 0
#define LCD_BUSY (-1)
#define LCD_NONE (-2)

typedef struct {
    Uint32 function;
    Uint8 fd[3][4];
    Uint8 is_root;
    Uint8 area_code;
    Uint8 connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} KDS_DEVICEINFO;

typedef struct {
    Uint16 parts;
    Uint16 bytes;
    Uint16 writes;
    Uint8 dir;
    Uint8 white;
} LcdInfo;

extern const KDS_DEVICEINFO *kdGetDeviceInfo(Uint32 port);
extern Sint32 kdDevGetLCDInfo(LcdInfo *li, const KDS_DEVICEINFO *di);
extern Sint32 kdSetBlockWrite(Sint32 dev, Sint32 func, Sint32 pt, Sint32 phase, Sint32 block, void *src,
                              Sint32 words);
extern const Uint8 pdgLcdNo[24];
extern void pdVmsLcdBltAsm(void *dst, void *src);
extern void pdVmsLcdBltAsmFlipH(void *dst, void *src);
extern void pdVmsLcdBltAsmFlipV(void *dst, void *src);
extern void pdVmsLcdBltAsmFlipHV(void *dst, void *src);

Sint32 pdVmsLcdIsReady(Uint32 port);
void pdVmsLcdBlt(void *dst, void *src, Uint32 flag);

/* Last packed image per LCD number. */
Uint8 pdgVmsWork[8][IMG_BYTES];

Sint32 pdVmsLcdWrite(Uint32 port, void *pix, Uint32 flag)
{
    Sint32 rc;
    Uint8 *img;

    if (!pdVmsLcdIsReady(port)) {
        return LCD_NONE;
    }
    img = pdgVmsWork[pdgLcdNo[port]];
    pdVmsLcdBlt(img, pix, flag);
    rc = kdSetBlockWrite(port, F_LCD, 0, 0, 0, img, IMG_BYTES / 4);
    if (rc < 0) {
        return LCD_BUSY;
    }
    return LCD_OK;
}

Sint32 pdVmsLcdWrite1(Uint32 port, void *img)
{
    Sint32 rc;

    if (!pdVmsLcdIsReady(port)) {
        return LCD_NONE;
    }
    rc = kdSetBlockWrite(port, F_LCD, 0, 0, 0, img, IMG_BYTES / 4);
    if (rc < 0) {
        return LCD_BUSY;
    }
    return LCD_OK;
}

Sint32 pdVmsLcdIsReady(Uint32 port)
{
    const KDS_DEVICEINFO *di;
    volatile Uint32 at;
    LcdInfo li;
    Sint32 rc;

    /* Q3's build keeps a stack copy of the port that nothing reads. */
    at = port;
    di = kdGetDeviceInfo(port);
    rc = kdDevGetLCDInfo(&li, di);
    if (rc < 0) {
        return 0;
    }
    if (di->function != VMU_FUNCS) {
        return 0;
    }
    if (li.parts != 1) {
        return 0;
    }
    if (li.bytes != IMG_BYTES) {
        return 0;
    }
    if (li.writes != 1) {
        return 0;
    }
    if (li.dir != 0) {
        return 0;
    }
    if (li.white != 0) {
        return 0;
    }
    return 1;
}

void pdVmsLcdBlt(void *dst, void *src, Uint32 flag)
{
    switch (flag) {
    case 1:
        pdVmsLcdBltAsmFlipH(dst, src);
        break;
    case 2:
        pdVmsLcdBltAsmFlipV(dst, src);
        break;
    case 3:
        pdVmsLcdBltAsmFlipHV(dst, src);
        break;
    default:
        pdVmsLcdBltAsm(dst, src);
        break;
    }
}
