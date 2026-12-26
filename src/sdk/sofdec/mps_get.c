/* CRI MPS: copies the last decoded headers to the caller. */
#define NULL 0
#define ERR_PACK ((Sint32)0xff020201)
#define ERR_SYSTEM ((Sint32)0xff020202)
#define ERR_PACKET ((Sint32)0xff020203)

typedef long Sint32;

typedef struct {
    Sint32 words[3];
} PackHeader;

typedef struct {
    Sint32 words[8];
} SystemHeader;

typedef struct {
    Sint32 words[8];
} PacketHeader;

typedef struct {
    Sint32 state[5];
    PackHeader pack;
    SystemHeader last_system;
    SystemHeader systems[3];
    PacketHeader packet;
} Mps;

Sint32 MPSLIB_CheckHn(Mps *mps);
Sint32 MPSLIB_SetErr(Mps *mps, Sint32 code);

void MPSGET_Init(void)
{
}

void MPSGET_Finish(void)
{
}

Sint32 MPS_GetPackHd(Mps *mps, PackHeader *out)
{
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(NULL, ERR_PACK);
    }
    *out = mps->pack;
    return 0;
}

Sint32 MPS_GetSysHd(Mps *mps, SystemHeader *out, Sint32 index)
{
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(NULL, ERR_SYSTEM);
    }
    *out = mps->systems[index];
    return 0;
}

Sint32 MPS_GetLastSysHd(Mps *mps, SystemHeader *out)
{
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(NULL, ERR_SYSTEM);
    }
    *out = mps->last_system;
    return 0;
}

Sint32 MPS_GetPketHd(Mps *mps, PacketHeader *out)
{
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(NULL, ERR_PACKET);
    }
    *out = mps->packet;
    return 0;
}
