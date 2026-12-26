/* CRI middleware mw_sdres (libsg_mwa64): the sound resources of the PCM players. Each one is an AICA port and a buffer of
   16448 bytes at the end of the sound RAM. */
typedef unsigned long Uint32;

#define MAX_PORTS 8
#define PORT_BYTES ((256 + 1) * 64)
#define SOUND_RAM_END 0xa0a00000

typedef struct {
    Uint32 used;
    Uint32 pno;
    Uint32 buf;
    Uint32 bsize;
} MwSndRes;

void mwRnaErrCallFunc(const char *msg, ...);

int mwg_snd_res_setup = 0;
Uint32 mwg_snd_res_sram = SOUND_RAM_END - MAX_PORTS * PORT_BYTES;
Uint32 mwg_snd_res_rsize = MAX_PORTS * PORT_BYTES;
Uint32 mwg_snd_res_nport = MAX_PORTS;
MwSndRes mwg_snd_res[MAX_PORTS];

void mwSndResInit(void)
{
    Uint32 i;

    if (mwg_snd_res_setup == 1) {
        return;
    }
    for (i = 0; i < MAX_PORTS; i++) {
        mwg_snd_res[i].used = 0;
        mwg_snd_res[i].pno = 15 - i;
        mwg_snd_res[i].buf = SOUND_RAM_END - PORT_BYTES - i * PORT_BYTES;
        mwg_snd_res[i].bsize = PORT_BYTES;
    }
}

MwSndRes *mwSndResCreate(void)
{
    MwSndRes *res = 0;
    Uint32 i;

    for (i = 0; i < mwg_snd_res_nport; i++) {
        if (mwg_snd_res[i].used == 0) {
            res = &mwg_snd_res[i];
            res->used = 1;
            break;
        }
    }
    return res;
}

void mwSndResDestroy(MwSndRes *res)
{
    res->used = 0;
}

Uint32 mwSndResGetPno(MwSndRes *res)
{
    return res->pno;
}

Uint32 mwSndResGetBuf(MwSndRes *res)
{
    return res->buf;
}

Uint32 mwSndResGetBsize(MwSndRes *res)
{
    return res->bsize;
}

void mwSetupAudio64(Uint32 sram, Uint32 rsize, Uint32 *port, Uint32 nport)
{
    Uint32 i;

    if (sram == 0) {
        mwRnaErrCallFunc("E1250:mwSetupAudio64 Illigal parameter sound_ram_ptr=0x%x", sram);
    }
    if (nport <= 0) {
        mwRnaErrCallFunc("E1251:mwSetupAudio64 Illigal parameter nport=%d", nport);
    }
    if (rsize < nport * PORT_BYTES) {
        mwRnaErrCallFunc("E1252:mwSetupAudio64 Illigal parameter sound_ram_size=%d", rsize);
    }
    mwg_snd_res_sram = sram;
    mwg_snd_res_rsize = rsize;
    mwg_snd_res_nport = nport;
    for (i = 0; i < mwg_snd_res_nport; i++) {
        mwg_snd_res[i].used = 0;
        mwg_snd_res[i].pno = port[i];
        mwg_snd_res[i].buf = mwg_snd_res_sram + mwg_snd_res_rsize - (i + 1) * PORT_BYTES;
        mwg_snd_res[i].bsize = PORT_BYTES;
    }
    mwg_snd_res_setup = 1;
}
