/* snd_dma.c; DC rewrite: AICA voices driven per channel, .wav names load .adp files. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define ERR_FATAL 0
#define ERR_DROP 1
#define CVAR_ARCHIVE 1
#define MAX_SFX 256
#define MAX_CHANNELS 48
#define MAX_LOOP_CHANNELS 16
#define MAX_GENTITIES 1024
#define SOUND_FULLVOLUME 80

#define CF_PLAYING 16
#define CF_SPLIT 2
#define CF_LOOP 4
#define CF_LOOPTOUCHED 8

typedef int qboolean;
typedef int sfxHandle_t;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct sfx_s {
    char soundName[32];
    int handle;
    int lastTimeUsed;
    short unknown40;
    short soundLength;
} sfx_t;

typedef struct {
    sfx_t *thesfx;
    int allocTime;
    float vol;
    float pan;
    int entnum;
    int entchannel;
    qboolean fixed_origin;
    vec3_t origin;
    int flags;
    int index;
} channel_t;

typedef struct {
    char pad0[4];
    int eType;
    char pad8[656];
} centity_t;

typedef struct {
    char pad0[148];
    int unknown148;
    int framecount;
    char pad156[4];
    int realtime;
    char pad164[0x9e78c - 164];
    int splitscreen;
} clientStatic_t;

extern clientStatic_t g_8c232be0;
extern int g_8c17d7a0;
extern cvar_t *cl_paused;
extern centity_t cg_entities[];

channel_t s_channels[MAX_CHANNELS];
channel_t loop_channels[MAX_LOOP_CHANNELS];
cvar_t *s_volume;
cvar_t *s_musicVolume;
cvar_t *s_stereo;
int listener_number;
vec3_t listener_origin;
vec3_t listener_right;
cvar_t *s_debug;
vec3_t s_entityOrigins[MAX_GENTITIES];
sfx_t s_knownSfx[MAX_SFX];
int s_numSfx;
int numLoopSounds;

unsigned long strlen(const char *s);
#define strcpy _builtin_strcpy
int strncmp(const char *a, const char *b, unsigned long n);
void *memset(void *s, int c, unsigned long n);
int Q_stricmp(const char *a, const char *b);
void Q_strncpyz(char *dest, const char *src, int destsize);
void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
cvar_t *Cvar_Get(const char *name, const char *value, int flags);
void Cmd_AddCommand(const char *name, void (*fn)(void));
int Cmd_Argc(void);
char *Cmd_Argv(int arg);
int FS_ReadFile(const char *name, void **buf);
int FS_FreeFile(void *buf);
vec_t VectorNormalize(vec3_t v);
int fn_8c0531d8(void);
void fn_8c053f16(void);
void fn_8c054018(float volume, float music, int stereo);
void fn_8c054114(sfx_t *sfx, void *data, int len);
int fn_8c0541f2(channel_t *ch);
void fn_8c054246(channel_t *ch);
void fn_8c05434c(channel_t *ch);
void fn_8c0544aa(void);

sfx_t *S_FindName(const char *name, qboolean load) {
    int i;
    int len;
    sfx_t *sfx;
    const char *filename;
    const char *shortname;
    void *buffer;
    char adpname[64];

    if (!name || !name[0]) {
        Com_Error(ERR_FATAL, "S_FindName: bad name\n");
    }

    len = strlen(name);
    if (!Q_stricmp(name + len - 4, ".wav")) {
        strcpy(adpname, name);
        adpname[len - 3] = 'a';
        adpname[len - 2] = 'd';
        adpname[len - 1] = 'p';
        filename = adpname;
    } else {
        filename = name;
    }

    shortname = filename;
    if (len > 31) {
        shortname = filename + len - 31;
    }

    for (i = 0; i < s_numSfx; i++) {
        if (!Q_stricmp(s_knownSfx[i].soundName, shortname)) {
            return &s_knownSfx[i];
        }
    }

    s_numSfx++;
    if (s_numSfx > MAX_SFX) {
        Com_Error(ERR_FATAL, "S_FindName: out of sfx_t");
    }

    sfx = &s_knownSfx[i];
    strcpy(sfx->soundName, shortname);

    if (load) {
        len = FS_ReadFile(filename, &buffer);
        if (buffer) {
            fn_8c054114(sfx, buffer, len);
            FS_FreeFile(buffer);
        }
    }

    return sfx;
}

sfxHandle_t fn_8c0507cc(const char *name) {
    sfx_t *sfx;
    qboolean load;

    load = !(g_8c232be0.unknown148 && !g_8c17d7a0);
    sfx = S_FindName(name, load);
    if (!sfx->handle) {
        return 0;
    }
    return sfx - s_knownSfx;
}

channel_t *S_PickLoopChannel(int entnum, int entchannel) {
    int i;
    int oldest;
    channel_t *ch;
    channel_t *chosen;

    chosen = NULL;
    oldest = 0x7fffffff;
    for (i = 0, ch = loop_channels; i < MAX_LOOP_CHANNELS; i++, ch++) {
        if (entchannel && ch->entnum == entnum && ch->entchannel == entchannel) {
            chosen = ch;
            break;
        }
        if (!ch->flags && oldest > ch->allocTime) {
            oldest = ch->allocTime;
            chosen = ch;
        }
    }
    return chosen;
}

channel_t *S_PickChannel(int entnum, int entchannel) {
    int i;
    int oldest;
    channel_t *ch;
    channel_t *chosen;

    oldest = 0x7fffffff;
    chosen = NULL;
    for (ch = s_channels, i = 0; i < MAX_CHANNELS; i++, ch++) {
        if (entchannel && ch->entnum == entnum && ch->entchannel == entchannel && ch->flags) {
            fn_8c0541f2(ch);
            continue;
        }
        if (!ch->flags && oldest > ch->allocTime) {
            oldest = ch->allocTime;
            chosen = ch;
        }
    }
    return chosen;
}

void S_SpatializeOrigin(vec3_t origin, float *vol, float *pan) {
    vec_t dist;
    vec3_t source_vec;

    source_vec[0] = origin[0] - listener_origin[0];
    source_vec[1] = origin[1] - listener_origin[1];
    source_vec[2] = origin[2] - listener_origin[2];

    dist = VectorNormalize(source_vec) - SOUND_FULLVOLUME;
    if (dist <= 0) {
        *vol = 1.0f;
    } else {
        *vol = 1.0f - dist * 0.0003f;
        if (*vol < 0) {
            *vol = 0;
            return;
        }
    }

    *pan = source_vec[0] * listener_right[0] + source_vec[1] * listener_right[1] +
           source_vec[2] * listener_right[2];
}

void fn_8c050994(vec3_t origin, int entnum, int entchannel, sfxHandle_t sfxHandle) {
    sfx_t *sfx;
    channel_t *ch;

    if (sfxHandle < 0 || sfxHandle >= s_numSfx) {
        return;
    }

    if (!origin && (entnum < 0 || entnum > MAX_GENTITIES)) {
        Com_Error(ERR_DROP, "S_StartSound: bad entitynum %i", entnum);
    }

    sfx = &s_knownSfx[sfxHandle];
    if (!sfx->soundLength) {
        return;
    }

    if (g_8c232be0.splitscreen > 1 && sfx->lastTimeUsed == g_8c232be0.framecount) {
        return;
    }

    ch = S_PickChannel(entnum, entchannel);
    if (!ch) {
        return;
    }

    sfx->lastTimeUsed = g_8c232be0.framecount;

    if (origin) {
        ch->origin[0] = origin[0];
        ch->origin[1] = origin[1];
        ch->origin[2] = origin[2];
        ch->fixed_origin = qtrue;
    } else {
        ch->fixed_origin = qfalse;
    }

    ch->thesfx = sfx;
    ch->vol = 1.0f;
    ch->pan = 0;
    ch->entnum = entnum;
    ch->entchannel = entchannel;
    ch->allocTime = g_8c232be0.realtime;
    if (g_8c232be0.splitscreen == 1) {
        ch->flags = CF_PLAYING | CF_SPLIT;
    } else {
        ch->flags = CF_PLAYING;
    }
}

void fn_8c050a88(sfxHandle_t sfxHandle, int channelNum) {
    sfx_t *sfx;
    channel_t *ch;

    if (sfxHandle < 0 || sfxHandle >= s_numSfx) {
        return;
    }

    sfx = &s_knownSfx[sfxHandle];
    if (!sfx->soundLength) {
        return;
    }

    if (sfx->lastTimeUsed == g_8c232be0.framecount) {
        return;
    }

    ch = S_PickChannel(-1, channelNum);
    if (!ch) {
        return;
    }

    sfx->lastTimeUsed = g_8c232be0.framecount;

    ch->fixed_origin = qfalse;
    ch->thesfx = sfx;
    ch->vol = 1.0f;
    ch->pan = 0;
    ch->entnum = -1;
    ch->entchannel = channelNum;
    ch->flags = CF_PLAYING;
    ch->allocTime = g_8c232be0.realtime;
    fn_8c054246(ch);
}

void fn_8c050b08(void) {
    int i;

    for (i = 0; i < MAX_LOOP_CHANNELS; i++) {
        fn_8c0541f2(&loop_channels[i]);
    }
    for (i = 0; i < MAX_CHANNELS; i++) {
        fn_8c0541f2(&s_channels[i]);
    }
}

void fn_8c050b80(int entnum, const vec3_t origin, sfxHandle_t sfxHandle) {
    sfx_t *sfx;
    channel_t *ch;

    if (cl_paused->integer || numLoopSounds >= MAX_LOOP_CHANNELS) {
        return;
    }

    sfx = &s_knownSfx[sfxHandle];
    if (!sfx->soundLength) {
        return;
    }

    ch = S_PickLoopChannel(entnum, CF_LOOP);
    if (!ch) {
        return;
    }

    if (ch->thesfx != sfx || !(ch->flags & CF_LOOP)) {
        if (ch->flags && !fn_8c0541f2(ch)) {
            return;
        }
        ch->fixed_origin = qtrue;
        ch->thesfx = sfx;
        ch->vol = 1.0f;
        ch->pan = 0;
        ch->entnum = entnum;
        ch->entchannel = CF_LOOP;
        ch->allocTime = g_8c232be0.realtime;
        if (g_8c232be0.splitscreen == 1) {
            ch->flags = CF_PLAYING | CF_LOOP | CF_SPLIT;
        } else {
            ch->flags = CF_PLAYING | CF_LOOP;
        }
    }

    ch->origin[0] = origin[0];
    ch->origin[1] = origin[1];
    ch->origin[2] = origin[2];
    ch->flags |= CF_LOOPTOUCHED;
    numLoopSounds++;
}

void fn_8c050c40(int entnum, const vec3_t origin) {
    if (entnum < 0 || entnum >= MAX_GENTITIES) {
        Com_Error(ERR_DROP, "S_UpdateEntityPosition: bad entitynum %i", entnum);
    }
    s_entityOrigins[entnum][0] = origin[0];
    s_entityOrigins[entnum][1] = origin[1];
    s_entityOrigins[entnum][2] = origin[2];
}

void fn_8c050cb0(int entnum, const vec3_t origin, vec3_t axis[3]) {
    listener_number = entnum;
    listener_origin[0] = origin[0];
    listener_origin[1] = origin[1];
    listener_origin[2] = origin[2];
    listener_right[0] = axis[1][0];
    listener_right[1] = axis[1][1];
    listener_right[2] = axis[1][2];
}

void S_Update(void) {
    int i;
    channel_t *ch;

    for (i = 0, ch = s_channels; i < MAX_CHANNELS; i++, ch++) {
        if (!ch->flags) {
            continue;
        }
        if (ch->flags & CF_SPLIT) {
            if (ch->entnum == listener_number) {
                ch->vol = 1.0f;
                ch->pan = 0;
            } else if (ch->fixed_origin) {
                S_SpatializeOrigin(ch->origin, &ch->vol, &ch->pan);
            } else {
                S_SpatializeOrigin(s_entityOrigins[ch->entnum], &ch->vol, &ch->pan);
            }
            ch->flags &= ~CF_SPLIT;
        }
        fn_8c05434c(ch);
    }

    for (i = 0, ch = loop_channels; i < MAX_LOOP_CHANNELS; i++, ch++) {
        if (!ch->flags) {
            continue;
        }
        if (ch->flags & CF_LOOP) {
            if (ch->flags & CF_LOOPTOUCHED) {
                ch->flags &= ~CF_LOOPTOUCHED;
            } else {
                fn_8c0541f2(ch);
                continue;
            }
        }
        if (ch->flags & CF_SPLIT) {
            if (g_8c232be0.framecount & 1) {
                continue;
            }
            if (ch->entnum == listener_number) {
                ch->vol = 1.0f;
                ch->pan = 0;
            } else {
                if (ch->fixed_origin) {
                    S_SpatializeOrigin(ch->origin, &ch->vol, &ch->pan);
                } else {
                    S_SpatializeOrigin(s_entityOrigins[ch->entnum], &ch->vol, &ch->pan);
                }
                if (cg_entities[ch->entnum].eType == 7) {
                    ch->vol *= 2.0f;
                    if (ch->vol > 1.0f) {
                        ch->vol = 1.0f;
                    }
                    ch->pan = 0;
                }
            }
        }
        fn_8c05434c(ch);
    }

    numLoopSounds = 0;
}

void S_Play_f(void) {
    int i;
    sfxHandle_t h;
    char name[128];

    for (i = 1; i < Cmd_Argc(); i++) {
        Q_strncpyz(name, Cmd_Argv(i), sizeof(name));
        h = fn_8c0507cc(name);
        if (h) {
            fn_8c050a88(h, 6);
        }
    }
}

void S_BeginRegistration(void) {
    fn_8c053f16();
    fn_8c050b08();
    fn_8c0544aa();
    s_numSfx = 0;
    memset(s_knownSfx, 0, sizeof(s_knownSfx));
    S_FindName("***DEFAULT***", qfalse);
    fn_8c054018(s_volume->value, s_musicVolume->value, s_stereo->integer);
}

void S_Init(void) {
    int i;
    int stereo;

    Com_DPrintf("S_Init:\n");
    stereo = fn_8c0531d8();
    s_stereo = Cvar_Get("s_stereo", stereo ? "1" : "0", CVAR_ARCHIVE);
    s_volume = Cvar_Get("s_volume", "1", CVAR_ARCHIVE);
    s_musicVolume = Cvar_Get("s_musicvolume", "1", CVAR_ARCHIVE);
    s_debug = Cvar_Get("s_debug", "0", 0);
    Cmd_AddCommand("play", S_Play_f);

    for (i = 0; i < MAX_CHANNELS; i++) {
        s_channels[i].index = i;
    }
    for (i = 0; i < MAX_LOOP_CHANNELS; i++) {
        loop_channels[i].index = i + MAX_CHANNELS;
    }

    S_BeginRegistration();
}
