/* Shinobi syBtCfg: copy console settings between flash bank 2 packet 5 and the boot ROM ID. */
typedef unsigned long Uint32;
typedef long Sint32;

#define BANK 2
#define PACKET 5
#define PACKET_DATA 60
#define FM_OK 0
#define FM_BAD_HEADER (-8)
#define FM_BUSY 2
#define FM_DONE 1
#define FAIL (-1)

/* The doubled g is in the SDK symbol. */
const char *syBtCfggBuild = "\nsyBtCfg Ver 1.03 Build:Sep 29 2000 10:23:02\n";

Sint32 fmMngInit(Sint32 bank, void *work);
Sint32 fmMngFormat(Sint32 type);
Sint32 fmMngRead(Sint32 offset, void *buf);
Sint32 fmMngWrite(Sint32 offset, void *buf);
Sint32 fmMngExecServer(void);
void *kbCfgGetId(void);

/* permit 0 loads the 8 settings bytes; otherwise bits 0 to 3 pick bytes 7 to 4 to save, and bit 4 picks 3 to 0.
   Either way, a bank with a bad header is formatted first. */
Sint32 syBtCfgSet(Sint32 permit, void *work)
{
    char buf[PACKET_DATA];
    char *cfg;
    Sint32 rc;
    Sint32 st;

    rc = fmMngInit(BANK, work);
    if (rc == FM_BAD_HEADER) {
        Sint32 frc = fmMngFormat(0);
        if (frc != FM_OK)
            return FAIL;
    } else if (rc != FM_OK) {
        return FAIL;
    }
    rc = fmMngRead(PACKET, buf);
    if (rc != FM_OK)
        return FAIL;
    while ((st = fmMngExecServer()) == FM_BUSY) {
    }
    if (st != FM_DONE)
        return FAIL;

    goto locate;
locate:
    cfg = (char *)kbCfgGetId() + 16;
    goto apply;
apply:
    if (permit == 0) {
        char *src = buf;
        Sint32 left = 8;
        while (left != 0) {
            --left;
            *cfg = *src;
            ++src;
            ++cfg;
        }
    } else {
        char *dst = buf + 7;
        Sint32 i;
        cfg += 7;
        for (i = 0; i < 5; i++) {
            if (permit & 1) {
                *dst = *cfg;
                if (i == 4) {
                    *--dst = *--cfg;
                    *--dst = *--cfg;
                    *--dst = *--cfg;
                }
            }
            permit = permit >> 1;
            /* integer step: the pointer may end one byte before buf */
            dst = (char *)((Uint32)dst - 1);
            --cfg;
        }
        goto save;
    save:
        rc = fmMngWrite(PACKET, buf);
        if (rc != FM_OK)
            return FAIL;
        while ((st = fmMngExecServer()) == FM_BUSY) {
        }
        if (st != FM_DONE)
            return FAIL;
    }
    return 0;
}
