/* Shinobi pdTmr alarm: four alarm bytes sent to the port's timer as a set-condition. */
typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

Sint32 pdTmrIsReady(Uint32 port);
Sint32 kdSetSetCondition(Sint32 dev, Sint32 func, void *data, Sint32 size);

Sint32 fn_8c11d59c(Uint32 port, Uint8 *data)
{
    Uint32 alarm;
    Uint8 *to;
    Sint32 err;

    if (!pdTmrIsReady(port)) {
        return -2;
    }
    to = (Uint8 *)&alarm;
    *to++ = data[0];
    *to++ = data[1];
    *to++ = data[2];
    *to = data[3];
    err = kdSetSetCondition(port, 8, &alarm, 1);
    if (err < 0) {
        return -1;
    }
    return 0;
}
