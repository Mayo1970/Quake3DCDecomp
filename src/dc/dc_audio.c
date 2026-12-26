/* CD audio tracks and AICA sound effects through gdFs and Audio64. */
#define DC_ASSERT(x) if (!(x)) fn_8c054f68(__FILE__, __LINE__)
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

Uint32 g_8c2e2bac;
Uint32 g_8c2e2bb0;
float g_8c2e2bb4;
float g_8c2e2bb8;
int g_8c2e2bbc;
int g_8c2e2bc0;
int g_8c2e2bc4;
int g_8c10102c = -1;

float _builtin_fsrra(float x);
void fn_8c054f68(const char *file, int line);
int fn_8c054a02(const char *name, int mode);
int fn_8c054cc4(int f, int offset, int whence);
int fn_8c054b00(int f, void *buf, int len);
int fn_8c054a9a(int f);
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
int fn_8c0bb3ce(Uint32 *base);
int acIntInstallCallbackHandler(void (*fn)(Uint32 voice));
int acIntInit(void);
int acSystemInit(int type, void *driver, int size, int messaging);
int acCdInit(void);
int acSystemSetStereoOrMono(int a);

void fn_8c053f16(void);

void fn_8c053e7c(int track)
{
    int cdTrack;

    if (track <= 0) {
        fn_8c053f16();
        return;
    }
    cdTrack = (track - 1) % 16 + 4;
    if ((g_8c2e2bc4 & 1) && cdTrack == g_8c2e2bc0) {
        return;
    }
    g_8c2e2bc0 = cdTrack;
    gdFsDaPlay(cdTrack, cdTrack, 15);
    acCdSetVolume(g_8c2e2bb8, g_8c2e2bb8);
    if (g_8c2e2bbc) {
        acCdSetPan(0, 127);
    } else {
        acCdSetPan(64, 64);
    }
    g_8c2e2bc4 = 1;
}

void fn_8c053f16(void)
{
    void *gdfs;

    if (g_8c2e2bc4) {
        g_8c2e2bc4 = 0;
        g_8c2e2bc0 = 0;
        while (gdFsDaStop()) {
        }
        gdfs = gdFsGetSysHn();
        while (gdFsGetStat(gdfs) == 4) {
        }
    }
}

void fn_8c053f50(void)
{
    if (!(g_8c2e2bc4 & 1)) {
        return;
    }
    while (gdFsDaPause()) {
    }
    g_8c2e2bc4 = 2;
}

void fn_8c053f72(void)
{
    if (g_8c10102c >= 0) {
        fn_8c053e7c(g_8c10102c);
        g_8c10102c = -1;
        return;
    }
    if (g_8c2e2bc4 & 2) {
        while (gdFsDaRelease(0)) {
        }
        acCdSetVolume(g_8c2e2bb8, g_8c2e2bb8);
        if (g_8c2e2bbc) {
            acCdSetPan(0, 127);
        } else {
            acCdSetPan(64, 64);
        }
        g_8c2e2bc4 = 1;
        return;
    }
}

int fn_8c053fea(void)
{
    if (g_8c2e2bc4) {
        if (g_8c10102c >= 0) {
            return g_8c10102c;
        } else if (g_8c2e2bc0) {
            return g_8c2e2bc0 - 3;
        }
    }
    return 0;
}

void fn_8c054012(int track)
{
    g_8c10102c = track;
}

void fn_8c054018(float volume, float music, int stereo)
{
    int i;

    if (music <= 0) {
        g_8c2e2bb8 = 0;
    } else if (music >= 1) {
        g_8c2e2bb8 = 127;
    } else {
        for (i = 0; i < 2; i++) {
            music = SQRT(music);
        }
        g_8c2e2bb8 = music * 127;
    }
    if (volume <= 0) {
        g_8c2e2bb4 = 0;
    } else if (volume >= 1) {
        g_8c2e2bb4 = 255;
    } else {
        for (i = 0; i < 3; i++) {
            volume = SQRT(volume);
        }
        g_8c2e2bb4 = volume * 255;
    }
    g_8c2e2bbc = stereo;
}

void fn_8c0540ce(float volume)
{
    float v;

    if (volume <= 0) {
        v = 0;
    } else if (volume >= 1) {
        v = 15;
    } else {
        v = 15 / _builtin_fsrra(volume);
    }
    if (g_8c2e2bac) {
        acSystemSetMasterVolume(v);
    }
}

void fn_8c054114(sfx_t *sfx, void *data, int len)
{
    int id;

    sfx->handle = 0;
    sfx->soundLength = 0;
    if (g_8c2e2bac + len - g_8c2e2bb0 > 0x200000) {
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
    sfx->handle = g_8c2e2bac;
    sfx->soundLength = len;
    acG2Write(g_8c2e2bac, data, len);
    len = (len + 3) & ~3;
    g_8c2e2bac = len + g_8c2e2bac;
}

int fn_8c0541f2(channel_t *ch)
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

void fn_8c054246(channel_t *ch)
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
    vol = g_8c2e2bb4 * ch->vol;
    if (g_8c2e2bbc) {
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

void fn_8c05434c(channel_t *ch)
{
    if (!ch->vol || (ch->flags & CF_STOP)) {
        fn_8c0541f2(ch);
    }
    if (ch->flags & CF_PLAYING) {
        fn_8c054246(ch);
    } else if (ch->flags & CF_SPLIT) {
        acDigiSetVolume(ch->index, g_8c2e2bb4 * ch->vol);
        if (g_8c2e2bbc) {
            acDigiSetPan(ch->index, 15.5f * ch->pan + 15.5f);
        } else {
            acDigiSetPan(ch->index, 15);
        }
    } else if (!(ch->flags & CF_ACTIVE)) {
        fn_8c0541f2(ch);
    }
}

int fn_8c05440c(void)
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

void fn_8c05448a(Uint32 voice)
{
    if (voice < 48) {
        s_channels[voice].flags &= ~CF_ACTIVE;
    }
}

void fn_8c0544aa(void)
{
    g_8c2e2bac = acSystemGetFirstFreeSoundMemory();
    fn_8c0bb3ce(&g_8c2e2bb0);
}

void fn_8c0544e0(void)
{
    int stat;
    int f;
    int size;
    char *buf;

    acIntInstallCallbackHandler(fn_8c05448a);
    stat = acIntInit();
#line 470 "dc/dc_audio.c"
    DC_ASSERT(stat == 1);
    f = fn_8c054a02("A:\\QUAKE3\\BASEQ3\\SYSTEM\\AUDIO64.DRV", 512);
#line 474 "dc/dc_audio.c"
    DC_ASSERT(f >= 0);
    size = fn_8c054cc4(f, 0, 2);
    fn_8c054cc4(f, 0, 0);
    buf = Hunk_AllocateTempMemory(size);
    fn_8c054b00(f, buf, size);
    fn_8c054a9a(f);
    stat = acSystemInit(1, buf, size, 0);
#line 487 "dc/dc_audio.c"
    DC_ASSERT(stat == 1);
    stat = acCdInit();
#line 490 "dc/dc_audio.c"
    DC_ASSERT(stat == 1);
    acSystemSetStereoOrMono(0);
    acSystemSetMasterVolume(15);
    g_8c2e2bac = acSystemGetFirstFreeSoundMemory();
    fn_8c0bb3ce(&g_8c2e2bb0);
    Hunk_FreeTempMemory(buf);
}
