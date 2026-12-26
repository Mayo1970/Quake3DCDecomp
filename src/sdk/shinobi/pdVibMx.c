/* Shinobi pdVibMx: single-unit vibration calls over pdVib. pdVibMxStart uses prm->unit;
 * pdVibMxSetStopTime and pdVibMxStop always use unit 1. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Uint8 unit;
    Uint8 flag;
    Sint8 power;
    Uint8 freq;
    Uint8 inc;
    Uint8 reserved[3];
} PDS_VIBPARAM;

Sint32 pdVibIsReady(Uint32 port);
Sint32 pdVibStart(Uint32 port, const PDS_VIBPARAM *prm, Uint32 count);
Sint32 kdSetBlockWrite(Sint32 dev, Sint32 func, Sint32 pt, Sint32 phase, Sint32 block,
                       const void *src, Sint32 size);

static const PDS_VIBPARAM halt = {1, 0, 0, 0, 0, {0, 0, 0}};

Sint32 pdVibMxIsReady(Uint32 port)
{
    return pdVibIsReady(port);
}

/* one-word block: unit mask 0x0002 (high byte first), then unit 1's time */
Sint32 pdVibMxSetStopTime(Uint32 port, Uint32 time)
{
    Uint32 blk;
    Uint8 *p;
    Sint32 rc;

    if (!pdVibMxIsReady(port))
        return -2;
    blk = 0;
    p = (Uint8 *)&blk;
    *p++ = 0;
    *p++ = 2;
    *p++ = time;
    rc = kdSetBlockWrite(port, 0x100, 0, 0, 0, &blk, 1);
    if (rc < 0)
        return -1;
    return 0;
}

Sint32 pdVibMxStart(Uint32 port, const PDS_VIBPARAM *prm)
{
    if (!pdVibMxIsReady(port))
        return -2;
    return pdVibStart(port, prm, 1);
}

Sint32 pdVibMxStop(Uint32 port)
{
    if (!pdVibMxIsReady(port))
        return -2;
    return pdVibStart(port, &halt, 1);
}
