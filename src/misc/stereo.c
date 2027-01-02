/* Returns 1 if the syCfg sound mode is stereo, otherwise 0. */
extern void *Hunk_AllocateTempMemory(int);
extern long syCfgInit(void *);
extern long syCfgGetSoundMode(int *);
extern long syCfgExit(void);
extern void Hunk_FreeTempMemory(void *);

int DC_IsStereo(void)
{
    void *buf;
    int result;

    buf = Hunk_AllocateTempMemory(0x4000);
    syCfgInit(buf);
    syCfgGetSoundMode(&result);
    syCfgExit();
    Hunk_FreeTempMemory(buf);
    return result == 0;
}
