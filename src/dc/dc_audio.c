/* CD audio tracks and AICA sound effects through gdFs and Audio64. */
#define DC_ASSERT(x) if (!(x)) DC_AssertFailed(__FILE__, __LINE__)
#define SQRT(x) (1.0f / _builtin_fsrra(x))

#define CF_ACTIVE 1
#define CF_SPLIT 2
#define CF_LOOP 4
#define CF_PLAYING 16
#define CF_STOP 32
#define CF_VOICE 64

typedef unsigned long Uint32;

typedef struct sfx_s {
    char soundName[32];
    int handle;
    int lastTimeUsed;
    short rate;
    short soundLength;
} sfx_t;

typedef struct {
    sfx_t *thesfx;
    int allocTime;
    float vol;
    float pan;
    int entnum;
    int entchannel;
    int fixed_origin;
    float origin[3];
    int flags;
    int index;
} channel_t;

extern channel_t s_channels[48];
extern channel_t loop_channels[16];

Uint32 sfxMemNext;
Uint32 sfxMemBase;
float sfxVolume;
float cdVolume;
int stereoSound;
int cdCurrentTrack;
int cdState;
int cdQueuedTrack = -1;

float _builtin_fsrra(float x);
void DC_AssertFailed(const char *file, int line);
int DC_open(const char *name, int mode);
int DC_lseek(int f, int offset, int whence);
int DC_read(int f, void *buf, int len);
int DC_close(int f);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
void Com_DPrintf(const char *fmt, ...);

int gdFsDaPlay(int start, int end, int repeat);
int gdFsDaStop(void);
int gdFsDaPause(void);
int gdFsDaRelease(int flag);
void *gdFsGetSysHn(void);
int gdFsGetStat(void *gdfs);
int acCdSetVolume(Uint32 left, Uint32 right);
int acCdSetPan(int left, int right);
int acSystemSetMasterVolume(Uint32 volume);
long acG2Write(Uint32 dst, void *src, int size);
int acDigiStop(int voice);
int acDigiClose(int voice);
int acDigiOpen(int voice, Uint32 addr, int length, int type, int rate);
int acDigiSetVolume(int voice, Uint32 volume);
int acDigiSetPan(int voice, Uint32 pan);
int acDigiPlay(int voice, int a, int b);
int acDigiPlayWithParameters(int voice, Uint32 volume, Uint32 pan, int a, int b, int c, int rate,
                int d, int loopEnd, int e, int f);
Uint32 acSystemGetFirstFreeSoundMemory(void);
int acSystemGetBaseOfSoundMemory(Uint32 *base);
int acIntInstallCallbackHandler(void (*fn)(Uint32 voice));
int acIntInit(void);
int acSystemInit(int type, void *driver, int size, int messaging);
int acCdInit(void);
int acSystemSetStereoOrMono(int a);

void DC_StopCDTrack(void);

void DC_PlayCDTrack(int track)
{
    int cdTrack;

    if (track <= 0) {
        DC_StopCDTrack();
        return;
    }
    cdTrack = (track - 1) % 16 + 4;
    if ((cdState & 1) && cdTrack == cdCurrentTrack) {
        return;
    }
    cdCurrentTrack = cdTrack;
    gdFsDaPlay(cdTrack, cdTrack, 15);
    acCdSetVolume(cdVolume, cdVolume);
    if (stereoSound) {
        acCdSetPan(0, 127);
    } else {
        acCdSetPan(64, 64);
    }
    cdState = 1;
}

void DC_StopCDTrack(void)
{
    void *gdfs;

    if (cdState) {
        cdState = 0;
        cdCurrentTrack = 0;
        while (gdFsDaStop()) {
        }
        gdfs = gdFsGetSysHn();
        while (gdFsGetStat(gdfs) == 4) {
        }
    }
}

void DC_PauseCDTrack(void)
{
    if (!(cdState & 1)) {
        return;
    }
    while (gdFsDaPause()) {
    }
    cdState = 2;
}

void DC_ResumeCDTrack(void)
{
    if (cdQueuedTrack >= 0) {
        DC_PlayCDTrack(cdQueuedTrack);
        cdQueuedTrack = -1;
        return;
    }
    if (cdState & 2) {
        while (gdFsDaRelease(0)) {
        }
        acCdSetVolume(cdVolume, cdVolume);
        if (stereoSound) {
            acCdSetPan(0, 127);
        } else {
            acCdSetPan(64, 64);
        }
        cdState = 1;
        return;
    }
}

int DC_GetCDTrack(void)
{
    if (cdState) {
        if (cdQueuedTrack >= 0) {
            return cdQueuedTrack;
        } else if (cdCurrentTrack) {
            return cdCurrentTrack - 3;
        }
    }
    return 0;
}

void DC_QueueCDTrack(int track)
{
    cdQueuedTrack = track;
}

void DC_SetVolumes(float volume, float music, int stereo)
{
    int i;

    if (music <= 0) {
        cdVolume = 0;
    } else if (music >= 1) {
        cdVolume = 127;
    } else {
        for (i = 0; i < 2; i++) {
            music = SQRT(music);
        }
        cdVolume = music * 127;
    }
    if (volume <= 0) {
        sfxVolume = 0;
    } else if (volume >= 1) {
        sfxVolume = 255;
    } else {
        for (i = 0; i < 3; i++) {
            volume = SQRT(volume);
        }
        sfxVolume = volume * 255;
    }
    stereoSound = stereo;
}

void DC_SetMasterVolume(float volume)
{
    float v;

    if (volume <= 0) {
        v = 0;
    } else if (volume >= 1) {
        v = 15;
    } else {
        v = 15 / _builtin_fsrra(volume);
    }
    if (sfxMemNext) {
        acSystemSetMasterVolume(v);
    }
}

void A_LoadSound(sfx_t *sfx, void *data, int len)
{
    int id;

    sfx->handle = 0;
    sfx->soundLength = 0;
    if (sfxMemNext + len - sfxMemBase > 0x200000) {
        Com_DPrintf("A_LoadSound: no sound mem for %s\n", sfx->soundName);
        return;
    }
    id = *(int *)data;
    if (id == 0x31504441) {
        sfx->rate = 11025;
    } else if (id == 0x32504441) {
        sfx->rate = 22050;
    } else {
        Com_DPrintf("A_LoadSound: invalid rate for sound %s\n", sfx->soundName);
        return;
    }
    len -= 4;
    data = (char *)data + 4;
    if (len >= 32767) {
        Com_DPrintf("A_LoadSound: invalid length for sound %s\n", sfx->soundName);
        return;
    }
    sfx->handle = sfxMemNext;
    sfx->soundLength = len;
    acG2Write(sfxMemNext, data, len);
    len = (len + 3) & ~3;
    sfxMemNext = len + sfxMemNext;
}

int A_StopChannel(channel_t *ch)
{
    int ok;

    ch->flags |= CF_STOP;
    ch->flags &= ~CF_SPLIT;
    if (ch->flags & CF_VOICE) {
        if (ch->flags & CF_ACTIVE) {
            ok = acDigiStop(ch->index);
            if (!ok) {
                return 0;
            }
        }
        ch->flags &= ~(CF_ACTIVE | CF_SPLIT | CF_LOOP);
        ok = acDigiClose(ch->index);
        if (!ok) {
            return 0;
        }
    }
    ch->flags = 0;
    ch->thesfx = 0;
    return 1;
}

void A_StartChannel(channel_t *ch)
{
    sfx_t *sfx;
    int vol;
    int pan;
    int ok;

    sfx = ch->thesfx;
    ok = acDigiOpen(ch->index, sfx->handle, sfx->soundLength, 2, sfx->rate);
    if (!ok) {
        ch->flags = 0;
        return;
    }
    ch->flags |= CF_VOICE;
    vol = sfxVolume * ch->vol;
    if (stereoSound) {
        pan = 15.5f * ch->pan + 15.5f;
    } else {
        pan = 15;
    }
    if (ch->flags & CF_LOOP) {
        acDigiSetVolume(ch->index, vol);
        acDigiSetPan(ch->index, pan);
        ok = acDigiPlay(ch->index, 0, 255);
    } else {
        ok = acDigiPlayWithParameters(ch->index, vol, pan, 0, 0, 15, ch->thesfx->rate, 0,
                         ch->thesfx->soundLength << 2, 0, 0);
    }
    if (ok) {
        ch->flags &= ~CF_PLAYING;
        ch->flags |= CF_ACTIVE;
    } else {
        ch->flags &= CF_VOICE;
    }
}

void A_UpdateChannel(channel_t *ch)
{
    if (!ch->vol || (ch->flags & CF_STOP)) {
        A_StopChannel(ch);
    }
    if (ch->flags & CF_PLAYING) {
        A_StartChannel(ch);
    } else if (ch->flags & CF_SPLIT) {
        acDigiSetVolume(ch->index, sfxVolume * ch->vol);
        if (stereoSound) {
            acDigiSetPan(ch->index, 15.5f * ch->pan + 15.5f);
        } else {
            acDigiSetPan(ch->index, 15);
        }
    } else if (!(ch->flags & CF_ACTIVE)) {
        A_StopChannel(ch);
    }
}

int A_CountActiveChannels(void)
{
    int i;
    int n;

    n = 0;
    for (i = 0; i < 48; i++) {
        if (s_channels[i].flags & (CF_ACTIVE | CF_PLAYING | CF_STOP)) {
            n++;
        }
    }
    for (i = 0; i < 16; i++) {
        if (loop_channels[i].flags & (CF_ACTIVE | CF_PLAYING | CF_STOP)) {
            n++;
        }
    }
    return n;
}

void A_VoiceFinished(Uint32 voice)
{
    if (voice < 48) {
        s_channels[voice].flags &= ~CF_ACTIVE;
    }
}

void A_ResetSoundMemory(void)
{
    sfxMemNext = acSystemGetFirstFreeSoundMemory();
    acSystemGetBaseOfSoundMemory(&sfxMemBase);
}

void DC_InitAudio(void)
{
    int stat;
    int f;
    int size;
    char *buf;

    acIntInstallCallbackHandler(A_VoiceFinished);
    stat = acIntInit();
#line 470 "dc/dc_audio.c"
    DC_ASSERT(stat == 1);
    f = DC_open("A:\\QUAKE3\\BASEQ3\\SYSTEM\\AUDIO64.DRV", 512);
#line 474 "dc/dc_audio.c"
    DC_ASSERT(f >= 0);
    size = DC_lseek(f, 0, 2);
    DC_lseek(f, 0, 0);
    buf = Hunk_AllocateTempMemory(size);
    DC_read(f, buf, size);
    DC_close(f);
    stat = acSystemInit(1, buf, size, 0);
#line 487 "dc/dc_audio.c"
    DC_ASSERT(stat == 1);
    stat = acCdInit();
#line 490 "dc/dc_audio.c"
    DC_ASSERT(stat == 1);
    acSystemSetStereoOrMono(0);
    acSystemSetMasterVolume(15);
    sfxMemNext = acSystemGetFirstFreeSoundMemory();
    acSystemGetBaseOfSoundMemory(&sfxMemBase);
    Hunk_FreeTempMemory(buf);
}
