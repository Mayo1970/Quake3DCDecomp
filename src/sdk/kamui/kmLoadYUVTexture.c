/* Kamui2 kmLoadYUVTexture (INTRO.BIN 0xd60c): sends a YUV 4:2:0 or 4:2:2 picture through the converter of the PVR
   into a YUV texture. In the multi format, width and height count textures of one macroblock. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD type;
    KMDWORD depth;
    KMDWORD pixel_format;
    KMDWORD width;
    KMDWORD height;
    KMDWORD size;
    KMDWORD flags;
    KMDWORD surface;
} KmSurfaceDesc;

#define FORMAT_YUV422 0x18000000
#define YUV_MULTI 0x100
#define YUV_SINGLE 0x200
#define TEXTURE_YUV420 6
#define CALLBACK_END_OF_YUV 6
#define DMA_FINISHED 0x101
#define MODE_MULTI 0x10000
#define MODE_YUV422 0x1000000

void kmyRequestCallback(int index);
void *kmyGetDMAHANDLE(int queue);
int kmySetDMACallback(void *handle, void (*callback)(void));
int kmySetYUVDMA(void *handle, KMDWORD base, void *source, KMDWORD size, KMDWORD mode, KMDWORD columns, KMDWORD rows);
int kmyRequestDMA(void *handle);
int kmyQueryFinishDMA(int id);

/* The callback of the transfer; invented name. */
void kmy_yuv_finished(void)
{
    kmyRequestCallback(CALLBACK_END_OF_YUV);
}

int kmLoadYUVTexture(KmSurfaceDesc *desc, KMDWORD *texture, int width, int height, KMDWORD format, int wait)
{
    /* columns first holds the YUV layout, and rows later holds the DMA number. */
    KMDWORD rows;
    KMDWORD columns;
    void *handle;
    KMDWORD target;
    KMDWORD mode;
    KMDWORD size;

    if ((KMDWORD)texture & 31) {
        return 7;
    }
    if ((desc->flags & 0x80000000) || !(desc->flags & 0x4000000) || (desc->flags & 0x40000000)
        || (desc->flags & 0x8000) || !(desc->pixel_format & FORMAT_YUV422)) {
        return 4;
    }
    columns = format & 0xff00;
    if (columns == YUV_MULTI) {
        if (width < 1 || width > 64) {
            return 4;
        }
        if (height < 1 || height > 64) {
            return 4;
        }
    } else {
        if (width < 16 || width > 1024) {
            return 4;
        }
        if (height < 16 || height > 1024) {
            return 4;
        }
    }
    if ((format & 0xff) == TEXTURE_YUV420) {
        mode = 0;
        if (columns == YUV_SINGLE) {
            columns = width / 16;
            rows = height / 16;
        } else {
            mode = MODE_MULTI;
            columns = width;
            rows = height;
        }
        size = rows * columns * 384;
    } else {
        mode = MODE_YUV422;
        if (columns == YUV_SINGLE) {
            columns = width / 16;
            rows = height / 16;
        } else {
            mode = MODE_YUV422 | MODE_MULTI;
            columns = width;
            rows = height;
        }
        size = rows * columns * 512;
    }
    target = desc->surface & 0xfffff8;
    while ((handle = kmyGetDMAHANDLE(1)) == 0) {
    }
    kmySetDMACallback(handle, kmy_yuv_finished);
    kmySetYUVDMA(handle, target, texture, size, mode, columns, rows);
    rows = kmyRequestDMA(handle);
    if (wait == 1) {
        while (kmyQueryFinishDMA(rows) != DMA_FINISHED) {
        }
    }
    return 0;
}
