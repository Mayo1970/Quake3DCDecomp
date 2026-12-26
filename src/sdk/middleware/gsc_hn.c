/* mwGsc: state and settings of a stream. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define ERR_RANGE (-3)
#define ERR_STREAM (-14)
#define SECTOR 2048
#define TO_END 0x7fffffff

typedef long Sint32;
typedef Sint32 Bool;
typedef void *Sj;
typedef void *Gdfs;

typedef struct {
    Bool used;
    Sint32 stat;
    Sint32 buffer_size;
    Sint32 flow_low;
    Sint32 flow_high;
    Sint32 offset;
    Sint32 size;
    Sint32 read_sectors;
    Sint32 transfer_sectors;
    Sint32 range_start;
    Sint32 range_end;
    Sint32 unknown[4];
    Sj sj;
    Gdfs fs;
} GscStream;

Sint32 mwGscSetErrCode(Sint32 code);
Bool mwGscIsHnNull(void *handle);

Sint32 mwGscGetStat(GscStream *gsc, Sint32 *stat)
{
    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    *stat = gsc->stat;
    return 0;
}

Sint32 mwGscGetCurOfst(GscStream *gsc, Sint32 *offset)
{
    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    *offset = gsc->offset;
    return 0;
}

Sint32 mwGscGetStmSize(GscStream *gsc, Sint32 *size)
{
    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    *size = gsc->size;
    return 0;
}

Sj mwGscGetSjHn(GscStream *gsc)
{
    if (mwGscIsHnNull(gsc)) {
        return NULL;
    }
    return gsc->sj;
}

Sint32 mwGscGetFlowLimit(GscStream *gsc, Sint32 *low, Sint32 *high)
{
    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    *low = gsc->flow_low;
    *high = gsc->flow_high;
    return 0;
}

Sint32 mwGscGetRdSct(GscStream *gsc, Sint32 *sectors)
{
    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    *sectors = gsc->read_sectors;
    return 0;
}

Sint32 mwGscGetTrSct(GscStream *gsc, Sint32 *sectors)
{
    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    *sectors = gsc->transfer_sectors;
    return 0;
}

Sint32 mwGscSetFlowLimit(GscStream *gsc, Sint32 low, Sint32 high)
{
    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    if (high < 0 || high > gsc->buffer_size) {
        return mwGscSetErrCode(ERR_RANGE);
    }
    if (low < 0 || low > gsc->buffer_size) {
        return mwGscSetErrCode(ERR_RANGE);
    }
    if (low > high) {
        return mwGscSetErrCode(ERR_RANGE);
    }
    gsc->flow_low = low;
    gsc->flow_high = high;
    return 0;
}

Sint32 mwGscSetRdSct(GscStream *gsc, Sint32 sectors)
{
    Sint32 most;

    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    most = gsc->buffer_size / SECTOR;
    if (sectors < 0 || sectors > most) {
        return mwGscSetErrCode(ERR_RANGE);
    }
    gsc->read_sectors = sectors;
    return 0;
}

Sint32 mwGscSetTrSct(GscStream *gsc, Sint32 sectors)
{
    Sint32 most;

    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    most = gsc->read_sectors;
    if (sectors < 0 || sectors > most) {
        return mwGscSetErrCode(ERR_RANGE);
    }
    gsc->transfer_sectors = sectors;
    return 0;
}

Sint32 mwGscSetOfstRange(GscStream *gsc, Sint32 start, Sint32 end)
{
    Sint32 size;

    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    size = gsc->size;
    if (end == TO_END) {
        end = size;
    }
    if (start < 0 || start > size) {
        return mwGscSetErrCode(ERR_RANGE);
    }
    if (end < 0 || end > size) {
        return mwGscSetErrCode(ERR_RANGE);
    }
    if (start > end) {
        return mwGscSetErrCode(ERR_RANGE);
    }
    gsc->range_start = start;
    gsc->range_end = end;
    return 0;
}

Bool mwGscIsHnNull(void *handle)
{
    if (handle == NULL) {
        return TRUE;
    }
    return FALSE;
}

Gdfs mwGscGetFsHn(GscStream *gsc)
{
    if (mwGscIsHnNull(gsc)) {
        return NULL;
    }
    return gsc->fs;
}
