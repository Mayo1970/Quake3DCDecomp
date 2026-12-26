#ifdef __GNUC__
/* Host build only: the original object contains static functions that nothing calls, so they stay. */
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;
typedef unsigned long size_t;
#define NULL 0
#define TRUE 1
#define FALSE 0
extern void *memset(void *d, int c, size_t n);
extern void amErrorSet(Sint32 code, const char *msg);
extern Sint32 acCkset_imask(Sint32 mask);
extern Bool amIntInstallCallbackHandler(void (*callback)(Uint32 voiceChannel));
extern Bool acDigiStop(Uint32 port);
extern Bool acDigiClose(Uint32 port);
extern Bool acMidiStop(Uint32 port);
extern Bool acMidiClose(Uint32 port);
extern Bool acMidiRequestEvent(Uint32 port, Sint32 event);

#define AM_VOICES 64
#define AM_ONESHOT_VOICE 1
#define AM_MIDI_VOICE 2
#define AM_STREAM_VOICE 3

typedef void (*AM_VOICE_CALLBACK)(Uint32 voiceChannel);
typedef void (*AM_STREAM_ISR)(void *stream);

typedef struct {
    char pad0[32];
    Sint32 f20;
    char pad1[8];
    Sint32 f2c;
    char pad2[8];
    Sint32 f38;
} AM_SOUND;

typedef struct {
    Sint32 f0;
    Uint32 port;
    char pad0[16];
    Sint32 f18;
    char pad1[12];
    Sint32 f28;
} AM_SEQUENCE;

typedef struct {
    char pad0[0x3cc];
    Sint32 f3cc;
    Sint32 f3d0;
} AM_STREAM;

typedef struct {
    AM_VOICE_CALLBACK systemCallback;
    AM_VOICE_CALLBACK userCallback[AM_VOICES];
    AM_STREAM_ISR streamIsr[AM_VOICES];
    Sint32 inUse[AM_VOICES];
    Sint32 type[AM_VOICES];
    void *owner[AM_VOICES];
} AM_VOICE_STATE;

typedef struct {
    char other[0x10c0];
    AM_VOICE_STATE voice;
} AM_GLOBALS;
extern AM_GLOBALS g_8c52b400;
#define amg g_8c52b400

typedef struct {
    char pad0[0x74];
    Uint32 voices;
    char pad1[4];
    Sint32 mode;
} AC_SYSTEM;
extern AC_SYSTEM g_8c526c0c;
extern AM_VOICE_CALLBACK g_8c10f398;

void _amVoiceDefaultSystemCallbackProc(Uint32 voiceChannel);

Bool amVoiceFree(Uint32 voiceChannel)
{
    Sint32 old;

    if (voiceChannel >= g_8c526c0c.voices) {
        amErrorSet(102, "amVoiceFree - voiceChannel is out of range");
        return FALSE;
    }
    old = acCkset_imask(15);
    amg.voice.userCallback[voiceChannel] = NULL;
    amg.voice.streamIsr[voiceChannel] = NULL;
    amg.voice.inUse[voiceChannel] = 0;
    amg.voice.type[voiceChannel] = 0;
    amg.voice.owner[voiceChannel] = NULL;
    _builtin_set_imask(old);
    return TRUE;
}

static void _amVoiceIssueOneShotSystemCallback(Uint32 voiceChannel)
{
    if (voiceChannel >= g_8c526c0c.voices) {
        amErrorSet(102, "_amVoiceIssueOneShotSystemCallback - voiceChannel is out of range");
        return;
    }
    if (amg.voice.systemCallback) {
        amg.voice.systemCallback(voiceChannel);
    }
}

static void _amVoiceIssueOneShotUserCallback(Uint32 voiceChannel)
{
    if (voiceChannel >= g_8c526c0c.voices) {
        amErrorSet(102, "_amVoiceIssueOneShotUserCallback - voiceChannel is out of range");
        return;
    }
    if (amg.voice.userCallback[voiceChannel]) {
        amg.voice.userCallback[voiceChannel](voiceChannel);
    }
}

void fn_8c0e0b5c(Uint32 voiceChannel)
{
    AM_VOICE_CALLBACK user;
    AM_STREAM *stream;
    Uint32 address;

    if (voiceChannel < g_8c526c0c.voices) {
        user = amg.voice.userCallback[voiceChannel] ? amg.voice.userCallback[voiceChannel] : NULL;
        if (amg.voice.type[voiceChannel] == AM_ONESHOT_VOICE || amg.voice.type[voiceChannel] == AM_MIDI_VOICE) {
            if (!amg.voice.inUse[voiceChannel]) {
                return;
            }
            if (amg.voice.systemCallback) {
                amg.voice.systemCallback(voiceChannel);
            }
        } else {
            if (!amg.voice.streamIsr[voiceChannel]) {
                return;
            }
            stream = amg.voice.owner[voiceChannel];
            address = (Uint32)stream;
            amg.voice.streamIsr[voiceChannel](stream);
            if (((AM_STREAM *)address)->f3cc != ((AM_STREAM *)address)->f3d0) {
                return;
            }
        }
        if (user) {
            user(voiceChannel);
        }
    } else if (g_8c10f398) {
        g_8c10f398(voiceChannel);
    }
}

Bool amVoiceSetStreamIsr(Uint32 voiceChannel, AM_STREAM_ISR isr)
{
    if (voiceChannel >= g_8c526c0c.voices) {
        amErrorSet(102, "amVoiceSetStreamIsr - voiceChannel is out of range");
        return FALSE;
    }
    amg.voice.streamIsr[voiceChannel] = isr;
    return TRUE;
}

Bool amVoiceInstallUserCallback(Uint32 voiceChannel, AM_VOICE_CALLBACK callback)
{
    if (voiceChannel >= g_8c526c0c.voices) {
        amErrorSet(102, "amVoiceInstallUserCallback - voiceChannel is out of range");
        return FALSE;
    }
    amg.voice.userCallback[voiceChannel] = callback;
    return TRUE;
}

void fn_8c0e0c7e(void)
{
    memset(&amg.voice, 0, sizeof(amg.voice));
    amg.voice.systemCallback = _amVoiceDefaultSystemCallbackProc;
    amIntInstallCallbackHandler(fn_8c0e0b5c);
}

Bool amVoiceAllocate(Uint32 *voiceChannel, Sint32 voiceType, void *owner)
{
    Uint32 first;
    Uint32 last;
    Uint32 i;
    Sint32 old;

    if (voiceChannel == NULL) {
        amErrorSet(101, "amVoiceAllocate - voiceChannel is NULL");
        return FALSE;
    }
    if (voiceType != AM_ONESHOT_VOICE && voiceType != AM_MIDI_VOICE && voiceType != AM_STREAM_VOICE) {
        amErrorSet(0x2be, "amVoiceAllocate - voiceType must be AM_ONESHOT_VOICE, AM_MIDI_VOICE or AM_STREAM_VOICE");
        return FALSE;
    }
    if (g_8c526c0c.mode == 2) {
        if (voiceType == AM_MIDI_VOICE) {
            first = 16;
            last = 32;
        } else if (voiceType == AM_ONESHOT_VOICE || voiceType == AM_STREAM_VOICE) {
            first = 0;
            last = 16;
        } else {
            amErrorSet(0x2be, "amVoiceAllocate - voiceType must be AM_ONESHOT_VOICE, AM_MIDI_VOICE or AM_STREAM_VOICE");
            return FALSE;
        }
    } else {
        first = 0;
        last = g_8c526c0c.voices;
    }
    old = acCkset_imask(15);
    for (i = first; i < last; i++) {
        if (amg.voice.inUse[i] == 0) {
            amg.voice.inUse[i] = 1;
            amg.voice.type[i] = voiceType;
            amg.voice.owner[i] = owner;
            _builtin_set_imask(old);
            *voiceChannel = i;
            return TRUE;
        }
    }
    _builtin_set_imask(old);
    amErrorSet(0x2bd, "amVoiceAllocate - TOTAL CACAPHONY&@*&@*&^@$ all voices are in use");
    return FALSE;
}

void _amVoiceDefaultSystemCallbackProc(Uint32 voiceChannel)
{
    AM_SOUND *sound;
    AM_SEQUENCE *sequence;

    if (voiceChannel >= g_8c526c0c.voices) {
        amErrorSet(102, "_amVoiceDefaultSystemCallbackProc - voice channel is out of range");
        return;
    }
    if (amg.voice.type[voiceChannel] == AM_ONESHOT_VOICE) {
        sound = (AM_SOUND *)amg.voice.owner[voiceChannel];
        if (sound->f20 != 0) {
            return;
        }
        sound->f38 = 0;
        if (!acDigiStop(voiceChannel)) {
            amErrorSet(0x12d, "_amVoiceDefaultSystemCallbackProc - Unable to stop port");
        }
        if (!acDigiClose(voiceChannel)) {
            amErrorSet(0x12d, "_amVoiceDefaultSystemCallbackProc - Unable to close port");
        }
        sound->f2c = 0x666;
        amVoiceFree(voiceChannel);
    } else if (amg.voice.type[voiceChannel] == AM_MIDI_VOICE) {
        sequence = (AM_SEQUENCE *)amg.voice.owner[voiceChannel];
        if (sequence->f18 == 0) {
            if (!acMidiStop(sequence->port)) {
                amErrorSet(0x12d, "_amVoiceDefaultSystemCallbackProc - Unable to stop port");
            }
            if (!acMidiClose(sequence->port)) {
                amErrorSet(0x12d, "_amVoiceDefaultSystemCallbackProc - Unable to close port");
            }
            sequence->port = 0x666;
            sequence->f0 = 0x666;
            amVoiceFree(voiceChannel);
        } else if (!acMidiRequestEvent(sequence->port, sequence->f28)) {
            amErrorSet(0x12d, "_amVoiceDefaultSystemCallbackProc - can't send driver command");
        }
    } else if (amg.voice.type[voiceChannel] == AM_STREAM_VOICE) {
        amVoiceFree(voiceChannel);
    } else {
        amErrorSet(0x2be, "_amVoiceDefaultSystemCallbackProc - voiceType must be AM_STREAM_VOICE, AM_MIDI_VOICE or AM_ONESHOT_VOICE");
    }
}
