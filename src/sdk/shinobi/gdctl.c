/* Shinobi gdctl: the drive control table gdFsGetGdDcf returns, over the gdGdc calls. */
typedef unsigned long Uint32;
typedef long Sint32;
typedef long Bool;

#define NULL ((void *)0)

typedef struct {
    Sint32 (*init_system)(void);
    Sint32 (*read)(Sint32, Sint32, void *, Sint32);
    Sint32 (*req_gd_read)(Sint32, Sint32);
    Sint32 (*trans)(Sint32, void *, Sint32);
    Sint32 (*get_cmd_stat)(Sint32, Sint32 *);
    void (*read_abort)(Sint32);
    Sint32 (*seek)(Sint32);
    Sint32 (*init_drive)(void);
    Bool (*get_drv_stat)(Sint32 *);
    Sint32 (*check_trans)(Sint32, Sint32 *);
    Sint32 (*da_play)(Sint32, Sint32, Sint32);
    Sint32 (*da_play_sct)(Sint32, Sint32, Sint32);
    Sint32 (*da_pause)(void);
    Sint32 (*da_release)(Sint32);
    Sint32 (*get_toc)(Sint32, void *);
    Sint32 (*get_scd)(Sint32, Sint32, void *);
    Bool (*exec_server)(void);
    void (*reset)(void);
    Sint32 (*get_pos)(Sint32 *, Sint32 *, Sint32 *, Sint32 *);
    Sint32 (*get_ver)(char *);
} Dcf;

void gdGdcInitSystem(void);
Sint32 gdGdcReqCmd(Sint32 cmd, Sint32 *param);
Sint32 gdGdcGetCmdStat(Sint32 gdchn, Sint32 *stat);
Sint32 gdGdcReqDmaTrans(Sint32 gdchn, Sint32 *param);
void gdGdcReadAbort(Sint32 gdchn);
Sint32 gdGdcGetDrvStat(Sint32 *info);
Sint32 gdGdcCheckDmaTrans(Sint32 gdchn, Sint32 *size);
void gdGdcExecServer(void);
void gdGdcReset(void);
void syCacheOCBI(void *buf, Uint32 size);
void syCacheOCBP(void *buf, Uint32 size);

static Sint32 gdc_init_system(void)
{
    gdGdcInitSystem();
    return 1;
}

static Sint32 gdc_read(Sint32 fad, Sint32 nsct, void *buf, Sint32 tmode)
{
    Sint32 param[4];
    Sint32 cmd;
    Sint32 gdchn;

    param[0] = fad;
    param[1] = nsct;
    param[3] = 0;
    if (tmode == 1) {
        cmd = 17;
        param[2] = (Sint32)buf & 0x1fffffff;
    } else if (tmode == 0) {
        cmd = 16;
        param[2] = ((Sint32)buf & 0x1fffffff) | 0xa0000000;
    } else {
        return -18;
    }
    gdchn = gdGdcReqCmd(cmd, param);
    if (gdchn != 0 && (((Sint32)buf >> 28) & 0x0e) != 0x0a) {
        Uint32 size = nsct * 2048;

        if (((Sint32)buf & 0x1f) == 0) {
            syCacheOCBI(buf, size);
        } else {
            syCacheOCBP(buf, size);
        }
    }
    return gdchn;
}

static Sint32 gdc_req_gd_read(Sint32 fad, Sint32 nsct)
{
    Sint32 param[2];

    param[0] = fad;
    param[1] = nsct;
    return gdGdcReqCmd(28, param);
}

static Sint32 gdc_trans(Sint32 gdchn, void *buf, Sint32 nbytes)
{
    Sint32 param[2];
    Sint32 result;

    param[0] = (Sint32)buf;
    param[1] = nbytes;
    result = gdGdcReqDmaTrans(gdchn, param);
    if (result == 0 && nbytes != 0 && (((Sint32)buf >> 28) & 0x0f) != 0x0a) {
        if (((Sint32)buf & 0x1f) == 0) {
            syCacheOCBI(buf, nbytes);
        } else {
            syCacheOCBP(buf, nbytes);
        }
    }
    return result;
}

static Sint32 gdc_get_cmd_stat(Sint32 gdchn, Sint32 *info)
{
    struct {
        Sint32 err;
        Sint32 ex_errcode;
        Sint32 trnsed;
        Sint32 wait;
    } stat;
    Sint32 result = gdGdcGetCmdStat(gdchn, (Sint32 *)&stat);

    switch (result) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 4;
        info[0] = stat.trnsed;
        info[2] = stat.wait;
        break;
    case 2:
        result = 1;
        info[0] = stat.trnsed;
        break;
    case 3:
        result = 65;
        break;
    case 4:
        result = 67;
        break;
    case -1:
        info[1] = stat.ex_errcode;
        result = 5;
        switch (stat.err) {
        case 0:
            info[0] = -27;
            break;
        case 1:
            info[0] = -28;
            break;
        case 2:
            info[0] = -29;
            break;
        case 3:
            info[0] = -30;
            break;
        case 4:
            info[0] = -31;
            break;
        case 5:
            info[0] = -32;
            break;
        case 6:
            info[0] = -33;
            break;
        case 7:
            info[0] = -34;
            break;
        case 11:
            info[0] = -35;
            break;
        case 16:
            info[0] = -36;
            break;
        case 32:
            info[0] = -38;
            break;
        default:
            info[0] = -26;
            break;
        }
        break;
    }
    return result;
}

static void gdc_read_abort(Sint32 gdchn)
{
    gdGdcReadAbort(gdchn);
}

static Sint32 gdc_seek(Sint32 fad)
{
    Sint32 param[2];

    param[0] = fad;
    param[1] = 0;
    return gdGdcReqCmd(27, param);
}

static Sint32 gdc_init_drive(void)
{
    Sint32 gdchn = gdGdcReqCmd(24, NULL);

    return gdchn;
}

static Bool gdc_get_drv_stat(Sint32 *info)
{
    Sint32 result = gdGdcGetDrvStat(info);

    if (result == 1) {
        return 0;
    }
    return 1;
}

static Sint32 gdc_check_trans(Sint32 gdchn, Sint32 *size)
{
    Sint32 result = gdGdcCheckDmaTrans(gdchn, size);

    return result;
}

static Sint32 gdc_da_play(Sint32 st_track, Sint32 end_track, Sint32 reptime)
{
    Sint32 param[4];

    param[0] = st_track;
    param[1] = end_track;
    param[2] = reptime;
    param[3] = 0;
    return gdGdcReqCmd(20, param);
}

static Sint32 gdc_da_play_sct(Sint32 st_sct, Sint32 end_sct, Sint32 reptime)
{
    Sint32 param[4];

    param[0] = st_sct;
    param[1] = end_sct;
    param[2] = reptime;
    param[3] = 0;
    return gdGdcReqCmd(21, param);
}

static Sint32 gdc_da_pause(void)
{
    Sint32 gdchn = gdGdcReqCmd(22, NULL);

    return gdchn;
}

static Sint32 gdc_da_release(Sint32 reptime)
{
    Sint32 param[2];

    param[0] = reptime;
    param[1] = 0;
    return gdGdcReqCmd(23, param);
}

static Sint32 gdc_get_toc(Sint32 type, void *buf)
{
    Sint32 param[2];

    param[0] = type;
    param[1] = (Sint32)buf;
    return gdGdcReqCmd(19, param);
}

static Sint32 gdc_get_scd(Sint32 type, Sint32 size, void *buf)
{
    Sint32 param[4];

    param[0] = type;
    param[1] = size;
    param[2] = (Sint32)buf;
    param[3] = 0;
    return gdGdcReqCmd(34, param);
}

static Bool gdc_exec_server(void)
{
    gdGdcExecServer();
    return 1;
}

static void gdc_reset(void)
{
    gdGdcReset();
}

static Sint32 gdc_get_pos(Sint32 *stat, Sint32 *track, Sint32 *fad, Sint32 *index)
{
    Sint32 param[4];

    param[0] = (Sint32)stat;
    param[1] = (Sint32)track;
    param[2] = (Sint32)fad;
    param[3] = (Sint32)index;
    return gdGdcReqCmd(36, param);
}

static Sint32 gdc_get_ver(char *ver)
{
    Sint32 param[2];

    param[0] = (Sint32)ver;
    param[1] = 0;
    return gdGdcReqCmd(40, param);
}

static const Dcf gdc_dcf = {
    gdc_init_system, gdc_read, gdc_req_gd_read, gdc_trans,
    gdc_get_cmd_stat, gdc_read_abort, gdc_seek, gdc_init_drive,
    gdc_get_drv_stat, gdc_check_trans, gdc_da_play, gdc_da_play_sct,
    gdc_da_pause, gdc_da_release, gdc_get_toc, gdc_get_scd,
    gdc_exec_server, gdc_reset, gdc_get_pos, gdc_get_ver
};

Dcf *gdFsGetGdDcf(void)
{
    return (Dcf *)&gdc_dcf;
}
