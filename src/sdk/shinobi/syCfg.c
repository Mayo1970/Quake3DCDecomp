/* Shinobi syCfg: console settings from flash (sound, language) and the boot ROM ID. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef long Sint32;
typedef unsigned long Uint32;
enum bool { false, true };
typedef enum bool Bool;

#define NULL ((void *)0)
/* settings bytes 21 and 22 of the boot ROM ID record at 0x8c000068 */
#define LANG (*(volatile char *)0x8c00007d)
#define SOUND (*(volatile char *)0x8c00007e)
#define OK 0
#define NG (-1)
#define BT_LOAD 0
#define BT_SAVE_SOUND 2
#define STEREO 0
#define MONO 1
#define IID_LEN 6
#define IID_NULL_OUT 0
#define IID_VALID 1
#define IID_BAD_SUM 2

Sint32 syBtCfgSet(Sint32 permit, void *work);
Sint32 kbCfgIni(Sint32 which);
void *kbCfgGetId(void);
void *memcpy(void *d, const void *s, unsigned long n);
Sint32 syCfgGetDefaultLanguage(Sint32 *lang);

void *sygCfgBufAddr = NULL;
const char *sygCfgBuild = "\nsyCfg Ver 1.15 Build:Sep 29 2000 10:24:02\n";

Sint8 *syCfgGetIDAddress(void);
Bool syCfgIIDCheckSum(const Sint8 *id);

Sint32 syCfgInit(void *work)
{
    if (work == NULL)
        return NG;
    sygCfgBufAddr = work;
    return OK;
}

Sint32 syCfgExit(void)
{
    sygCfgBufAddr = NULL;
    return OK;
}

Sint32 syCfgSetSoundMode(Sint32 mode)
{
    Sint32 rc;

    if (sygCfgBufAddr == NULL)
        return NG;
    if (mode != STEREO && mode != MONO)
        return NG;
    SOUND = mode;
    rc = syBtCfgSet(BT_SAVE_SOUND, sygCfgBufAddr);
    if (rc == -1)
        return NG;
    return OK;
}

Sint32 syCfgGetSoundMode(Sint32 *mode)
{
    Sint32 rc;
    char v;

    if (mode == NULL)
        return NG;
    *mode = STEREO;
    if (sygCfgBufAddr == NULL)
        return NG;
    rc = syBtCfgSet(BT_LOAD, sygCfgBufAddr);
    if (rc == -1)
        return NG;
    v = SOUND;
    if (v == STEREO)
        *mode = STEREO;
    else if (v == MONO)
        *mode = MONO;
    else
        return NG;
    return OK;
}

Sint32 syCfgGetCountryCode(Sint32 *code)
{
    Sint8 *id;

    if (code == NULL)
        return NG;
    *code = '0';
    id = syCfgGetIDAddress();
    if (id == NULL)
        return NG;
    *code = id[10];
    return OK;
}

static Sint32 digitValue(Sint32 c)
{
    return c - '0';
}

Sint32 syCfgGetLanguage(Sint32 *lang)
{
    Sint32 rc;
    char v;
    Sint32 def;

    if (lang == NULL)
        return NG;
    *lang = 0;
    if (sygCfgBufAddr == NULL)
        return NG;
    rc = syBtCfgSet(BT_LOAD, sygCfgBufAddr);
    if (rc == -1)
        return NG;
    v = LANG;
    if (v == -1) {
        /* a library bug: the result is unchecked, so a failure gives OK with language -48 (0 - '0') */
        syCfgGetDefaultLanguage(&def);
        if (def == -1)
            *lang = 1;
        else
            *lang = digitValue(def);
    } else {
        *lang = v;
    }
    return OK;
}

Sint32 syCfgGetDefaultLanguage(Sint32 *lang)
{
    Sint8 *id;

    if (lang == NULL)
        return NG;
    *lang = 0;
    id = syCfgGetIDAddress();
    if (id == NULL)
        return NG;
    *lang = id[11];
    return OK;
}

Sint32 syCfgGetBroadcastType(Sint32 *type)
{
    Sint8 *id;

    if (type == NULL)
        return NG;
    *type = '0';
    id = syCfgGetIDAddress();
    if (id == NULL)
        return NG;
    *type = id[12];
    return OK;
}

/* copies IID_LEN bytes to a non-null out, even when the checksum fails */
Sint32 syCfgGetIndividualID(Sint8 *out)
{
    Sint8 *id;
    Sint8 *p;
    Sint32 rc;

    if (out == NULL)
        return IID_NULL_OUT;
    kbCfgIni(0);
    p = (Sint8 *)kbCfgGetId();
    id = p;
    p += 2;
    memcpy(out, p, IID_LEN);
    if (syCfgIIDCheckSum(id))
        rc = IID_VALID;
    else
        rc = IID_BAD_SUM;
    return rc;
}

Sint8 *syCfgGetIDAddress(void)
{
    Sint32 rc;

    rc = kbCfgIni(0);
    if (rc != 0)
        return NULL;
    return (Sint8 *)kbCfgGetId();
}

/* byte 1 is the low byte of the ID sum, byte 0 its complement */
Bool syCfgIIDCheckSum(const Sint8 *id)
{
    Uint8 inv;
    Uint8 chk;
    Uint8 s;
    Sint32 sum;
    Sint32 k;

    inv = id[0];
    chk = id[1];
    sum = 0;
    for (k = 0; k < IID_LEN; k++)
        sum = sum + (Uint8)*(id + k + 2);
    sum &= 0xff;
    s = sum;
    if (s == chk && (~s & 0xff) == inv)
        return true;
    return false;
}
