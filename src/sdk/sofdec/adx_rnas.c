/* CRI ADXRNA: forwards the sound output calls to mwRna. */
typedef long Sint32;

typedef struct MwRna *Rna;

void mwRnaInit(void);
void mwRnaFinish(void);
void mwRnaExecServer(void);
void mwRnaDestroy(Rna rna);
void mwRnaSetStmHdInfo(Rna rna, char *header, Sint32 *used);
Rna mwRnaCreate(void **sj, Sint32 channels);
void mwRnaStart(Rna rna);
void mwRnaStop(Rna rna);
void mwRnaSetTransSw(Rna rna, Sint32 on);
void mwRnaSetPlaySw(Rna rna, Sint32 on);
void mwRnaGetTime(Rna rna, Sint32 *count, Sint32 *scale);
Sint32 mwRnaGetNumData(Rna rna);
Sint32 mwRnaGetStat(Rna rna);
void mwRnaSetStartSmpl(Rna rna, Sint32 sample);
void mwRnaSetNumChan(Rna rna, Sint32 channels);
void mwRnaSetSfreq(Rna rna, Sint32 rate);
void mwRnaSetOutVol(Rna rna, Sint32 volume);
void mwRnaSetOutPan(Rna rna, Sint32 channel, Sint32 pan);
void mwRnaSetBitPerSmpl(Rna rna, Sint32 bits);
Sint32 mwRnaGetSfreq(Rna rna);
Sint32 mwRnaGetOutVol(Rna rna);
Sint32 mwRnaGetOutPan(Rna rna, Sint32 channel);
Sint32 mwRnaGetBitPerSmpl(Rna rna);
Sint32 mwRnaDiscardData(Rna rna, Sint32 samples);

void ADXRNA_Init(void)
{
    mwRnaInit();
}

void ADXRNA_Finish(void)
{
    mwRnaFinish();
}

Rna ADXRNA_Create(void **sj, Sint32 channels)
{
    return mwRnaCreate(sj, channels);
}

void ADXRNA_Destroy(Rna rna)
{
    mwRnaStop(rna);
    mwRnaDestroy(rna);
}

void ADXRNA_Start(Rna rna)
{
    mwRnaStart(rna);
}

void ADXRNA_Stop(Rna rna)
{
    mwRnaStop(rna);
}

void ADXRNA_SetTransSw(Rna rna, Sint32 on)
{
    mwRnaSetTransSw(rna, on);
}

void ADXRNA_SetPlaySw(Rna rna, Sint32 on)
{
    mwRnaSetPlaySw(rna, on);
}

void ADXRNA_GetTime(Rna rna, Sint32 *count, Sint32 *scale)
{
    mwRnaGetTime(rna, count, scale);
}

Sint32 ADXRNA_GetNumData(Rna rna)
{
    return mwRnaGetNumData(rna);
}

/* mwRna takes what it needs from the stream, so there is always room. */
Sint32 ADXRNA_GetNumRoom(Rna rna)
{
    (void)rna;
    return 0x7fffffff;
}

Sint32 ADXRNA_GetStat(Rna rna)
{
    return mwRnaGetStat(rna);
}

void ADXRNA_ExecServer(void)
{
    mwRnaExecServer();
}

void ADXRNA_SetStartSmpl(Rna rna, Sint32 sample)
{
    mwRnaSetStartSmpl(rna, sample);
}

void ADXRNA_SetNumChan(Rna rna, Sint32 channels)
{
    mwRnaSetNumChan(rna, channels);
}

void ADXRNA_SetSfreq(Rna rna, Sint32 rate)
{
    mwRnaSetSfreq(rna, rate);
}

void ADXRNA_SetOutVol(Rna rna, Sint32 volume)
{
    mwRnaSetOutVol(rna, volume);
}

void ADXRNA_SetOutPan(Rna rna, Sint32 channel, Sint32 pan)
{
    mwRnaSetOutPan(rna, channel, pan);
}

void ADXRNA_SetBitPerSmpl(Rna rna, Sint32 bits)
{
    mwRnaSetBitPerSmpl(rna, bits);
}

Sint32 ADXRNA_GetSfreq(Rna rna)
{
    return mwRnaGetSfreq(rna);
}

Sint32 ADXRNA_GetOutVol(Rna rna)
{
    return mwRnaGetOutVol(rna);
}

Sint32 ADXRNA_GetOutPan(Rna rna, Sint32 channel)
{
    return mwRnaGetOutPan(rna, channel);
}

Sint32 ADXRNA_GetBitPerSmpl(Rna rna)
{
    return mwRnaGetBitPerSmpl(rna);
}

Sint32 ADXRNA_DiscardData(Rna rna, Sint32 samples)
{
    return mwRnaDiscardData(rna, samples);
}

void ADXRNA_ClearBuf(Rna rna)
{
    (void)rna;
}

void ADXRNA_SetPcmType(Rna rna, Sint32 type)
{
    (void)rna;
    (void)type;
}

void ADXRNA_SetTotalNumSmpl(Rna rna, Sint32 samples)
{
    (void)rna;
    (void)samples;
}

void ADXRNA_SetWavFname(Rna rna, char *name)
{
    (void)rna;
    (void)name;
}

Sint32 ADXRNA_SetStmHdInfo(Rna rna, char *header)
{
    Sint32 used;

    mwRnaSetStmHdInfo(rna, header, &used);
    return used;
}
