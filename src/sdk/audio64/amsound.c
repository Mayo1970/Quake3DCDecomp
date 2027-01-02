/* Audio64 amSound (0xcfe40): one-shot sounds, from the sample bank to the driver commands. */
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;
typedef unsigned long size_t;
#define NULL 0
#define TRUE 1
#define FALSE 0
extern void *memset(void *d, int c, size_t n);
extern void amErrorSet(Sint32 code, const char *msg);
extern Bool acDigiStop(Uint32 port);
extern Bool acDigiClose(Uint32 port);
extern Bool acDspSetQSoundAngle(Uint32 qChannel, Uint32 angle);
extern Bool acDigiMultiStop(Sint32 a, Sint32 b);
extern Bool acDigiOpen(Uint32 voiceChannel, Uint32 address, Uint32 size, Sint32 type, Uint32 rate);
extern Bool acDigiPlayWithParameters(Uint32 voiceChannel, Uint32 volume, Uint32 pan, Uint32 mixerChannel,
                        Uint32 wet, Uint32 dry, Uint32 a, Uint32 b, Uint32 loopStart, Uint32 c,
                        Uint32 loopEnd);
extern Bool acDigiSetSampleRate(Uint32 voiceChannel, Uint32 rate);
extern Bool acDigiSetVolume(Uint32 voiceChannel, Uint32 volume);
extern Bool acDigiSetPan(Uint32 voiceChannel, Uint32 pan);
extern void acSystemDelay(Uint32 wait);
extern Uint32 libRand(void);
extern Bool amBankFetchWaveLoopFlag(void *bank, Uint32 index, Uint32 *out);
extern Bool amBankFetchWaveRandomPitch(void *bank, Uint32 index, Uint32 *out);
extern Bool amBankFetchWaveSampleRate(void *bank, Uint32 index, Uint32 *out);
extern Bool amBankFetchWaveBitDepth(void *bank, Uint32 index, Uint32 *out);
extern Bool amBankGetAssetSize(void *bank, Uint32 index, Uint32 *out);
extern Bool amUtilGetAicaSampleType(Uint32 format, Uint32 *out);

typedef void (*AM_VOICE_CALLBACK)(Uint32 voiceChannel);
extern Bool amVoiceFree(Uint32 voiceChannel);
extern Bool amVoiceAllocate(Uint32 *voiceChannel, Sint32 voiceType, void *owner);
extern Bool amVoiceInstallUserCallback(Uint32 voiceChannel, AM_VOICE_CALLBACK callback);

#define AM_VOICES 64
#define AM_ONESHOT_VOICE 1
#define AM_NO_VOICE 0x666

typedef struct {
    Uint32 sampleRate;
    Sint32 audioType;
    Uint32 volume;
    Uint32 pan;
    Uint32 sourceMix;
    Uint32 mixerChannel;
    Sint32 effectsOn;
    Uint32 f1c;
    Sint32 loop;
    Uint32 f24;
    Uint32 size;
    Uint32 voiceChannel;
    Uint32 pitchRange;
    Uint32 address;
    Sint32 playing;
    AM_VOICE_CALLBACK callback;
} AM_SOUND;

typedef struct {
    Uint32 f0;
    Uint32 offset;
    char pad[36];
} AM_BANK_ENTRY;

typedef struct {
    AM_VOICE_CALLBACK systemCallback;
    AM_VOICE_CALLBACK userCallback[AM_VOICES];
    void *streamIsr[AM_VOICES];
    Sint32 inUse[AM_VOICES];
    Sint32 type[AM_VOICES];
    void *owner[AM_VOICES];
} AM_VOICE_STATE;

typedef struct {
    char other[0x10c0];
    AM_VOICE_STATE voice;
    Uint32 qFirst;
    Uint32 qLast;
    Sint32 qEnabled;
} AM_GLOBALS;
extern AM_GLOBALS gAmSystem;

extern Uint32 gInternalError;

Bool amSoundStop(AM_SOUND *theSound);
Bool _amSoundCloseVoiceChannel(AM_SOUND *theSound);
Bool amSoundPlayRaw(Uint32 voiceChannel, Uint32 sizeInBytes, Uint32 address, Uint32 sampleRate,
                    Sint32 aicaAudioType, Uint32 f24, Sint32 loop, AM_VOICE_CALLBACK callback,
                    Uint32 dryVolume, Uint32 wetVolume, Uint32 channelVolume, Uint32 pan,
                    Uint32 mixerChannel, Sint32 effectsOnOrOff);

Bool amSoundSetQChannels(Uint32 firstQChannel, Uint32 numberOfQChannels)
{
    if (firstQChannel > 15) {
        amErrorSet(102, "amSoundSetQChannels - firstQChannel is out of range (0-15)");
        return FALSE;
    }
    if (numberOfQChannels > 16) {
        amErrorSet(102, "amSoundSetQChannels - numberOfQChannels is out of range (0-16)");
        return FALSE;
    }
    if (numberOfQChannels == 0) {
        gAmSystem.qFirst = 0;
        gAmSystem.qLast = 0;
        gAmSystem.qEnabled = 0;
    } else {
        gAmSystem.qFirst = firstQChannel;
        gAmSystem.qLast = firstQChannel + numberOfQChannels;
        gAmSystem.qEnabled = 1;
    }
}

Bool amSoundSetEffectsBuss(AM_SOUND *theSound, Uint32 dspMixerChannel, Uint32 sourceMix)
{
    if (theSound == NULL) {
        amErrorSet(101, "amSoundSetEffectsBuss - theSound is NULL");
        return FALSE;
    }
    if (dspMixerChannel > 15) {
        amErrorSet(102, "amSoundSetEffectsBuss - dspMixerChannel is out of range (0-15)");
        return FALSE;
    }
    if (sourceMix > 100) {
        amErrorSet(102, "amSoundSetEffectsBuss - sourceMix is out of range (0-100)");
        return FALSE;
    }
    if (theSound->playing == 1) {
        amErrorSet(0x4b2, "amSoundSetEffectsBuss - effects buss can not be set while playing");
        return FALSE;
    }
    if (theSound->address == 0) {
        amErrorSet(0x4b1, "amSoundSetEffectsBuss - theSound is not initialized, call amSoundFetchSample() first");
        return FALSE;
    }
    theSound->effectsOn = 1;
    theSound->sourceMix = sourceMix;
    return TRUE;
}

const Uint32 g_8c0fd9b8[16] = {
    0, 3, 4, 4, 5, 5, 6, 6, 7, 9, 11, 12, 18, 25, 50, 100
};

Bool amSoundIsQChannel(Uint32 mixerChannel)
{
    if (!gAmSystem.qEnabled) {
        return FALSE;
    }
    if (mixerChannel >= gAmSystem.qFirst && mixerChannel <= gAmSystem.qLast) {
        return TRUE;
    }
    return FALSE;
}

Bool amSoundGetMixLevels(Uint32 sourceMix, Uint32 *wetLevel, Uint32 *dryLevel)
{
    if (wetLevel == NULL) {
        amErrorSet(101, "amSoundSetEffectsBuss - wetLevel is NULL");
        return FALSE;
    }
    if (dryLevel == NULL) {
        amErrorSet(101, "amSoundSetEffectsBuss - dryLevel is NULL");
        return FALSE;
    }
    if (sourceMix > 100) {
        amErrorSet(102, "amSoundSetEffectsBuss - sourceMix is out of range (0-100)");
        return FALSE;
    }
    if (sourceMix == 0) {
        *wetLevel = 0;
        *dryLevel = 15;
    } else if (sourceMix > 0 && sourceMix < 10) {
        *wetLevel = 2;
        *dryLevel = 15;
    } else if (sourceMix >= 10 && sourceMix < 20) {
        *wetLevel = 4;
        *dryLevel = 15;
    } else if (sourceMix >= 20 && sourceMix < 30) {
        *wetLevel = 6;
        *dryLevel = 15;
    } else if (sourceMix >= 30 && sourceMix < 40) {
        *wetLevel = 8;
        *dryLevel = 15;
    } else if (sourceMix >= 40 && sourceMix < 50) {
        *wetLevel = 9;
        *dryLevel = 15;
    } else if (sourceMix >= 50 && sourceMix < 60) {
        *wetLevel = 10;
        *dryLevel = 15;
    } else if (sourceMix >= 60 && sourceMix < 70) {
        *wetLevel = 11;
        *dryLevel = 14;
    } else if (sourceMix >= 70 && sourceMix < 80) {
        *wetLevel = 12;
        *dryLevel = 14;
    } else if (sourceMix >= 80 && sourceMix < 90) {
        *wetLevel = 13;
        *dryLevel = 14;
    } else if (sourceMix >= 90 && sourceMix < 100) {
        *wetLevel = 14;
        *dryLevel = 14;
    } else if (sourceMix == 100) {
        *wetLevel = 15;
        *dryLevel = 0;
    } else {
        return FALSE;
    }
    return TRUE;
}

Bool amSoundReleaseVoiceChannel(AM_SOUND *theSound)
{
    if (theSound == NULL) {
        amErrorSet(101, "amSoundReleaseVoiceChannel - theSound is NULL");
        return FALSE;
    }
    if (theSound->voiceChannel != AM_NO_VOICE) {
        if (theSound->playing == 1) {
            amSoundStop(theSound);
        } else {
            amVoiceFree(theSound->voiceChannel);
            theSound->voiceChannel = AM_NO_VOICE;
        }
    }
    return TRUE;
}

Bool amSoundRandomizeSampleRate(Uint32 sampleRate, Uint32 percent, Uint32 *result)
{
    Uint32 range;
    Uint32 r;

    range = sampleRate / 100 * percent;
    if (percent == 0) {
        *result = sampleRate;
        return TRUE;
    } else {
        r = libRand() % range;
        if (r & 1) {
            *result = sampleRate + r;
        } else {
            *result = sampleRate - r;
        }
    }
    return TRUE;
}

Bool amSoundFetchSample(void *theBank, Uint32 index, AM_SOUND *theSound)
{
    Uint32 offset;
    Uint32 format;
    Uint32 loop;
    Uint32 type;
    Uint32 rate;
    Uint32 pitch;
    Uint32 size;
    AM_BANK_ENTRY *entries;

    entries = (AM_BANK_ENTRY *)((char *)theBank + 4);
    format = 0;
    rate = 0;
    loop = 0;
    pitch = 0;
    size = 0;
    type = 0;

    if (theSound == NULL) {
        amErrorSet(101, "amSoundFetchSample - theSound is NULL");
        return FALSE;
    }
    memset(theSound, 0, sizeof(AM_SOUND));
    if (theBank == NULL) {
        amErrorSet(101, "amSoundFetchSample - theBank is NULL");
        return FALSE;
    }
    if (!amBankFetchWaveSampleRate(theBank, index, &rate)) {
        return FALSE;
    }
    if (!amBankFetchWaveBitDepth(theBank, index, &format)) {
        return FALSE;
    }
    if (!amBankFetchWaveRandomPitch(theBank, index, &pitch)) {
        return FALSE;
    }
    if (!amBankFetchWaveLoopFlag(theBank, index, &loop)) {
        return FALSE;
    }
    if (!amBankGetAssetSize(theBank, index, &size)) {
        return FALSE;
    }
    if (!amUtilGetAicaSampleType(format, &type)) {
        return FALSE;
    }
    if (format == 4 && loop == 0) {
        type = 2;
    }
    theSound->audioType = type;
    theSound->sampleRate = rate;
    theSound->size = size;
    if (loop == 1) {
        theSound->loop = 0xff;
    } else {
        theSound->loop = 0;
    }
    theSound->pitchRange = pitch;
    offset = entries[index].offset;
    theSound->address = (Uint32)theBank + offset;
    theSound->voiceChannel = AM_NO_VOICE;
    theSound->volume = 127;
    theSound->pan = 63;
    theSound->playing = 0;
    return TRUE;
}

Bool amSoundIsLooping(AM_SOUND *theSound, Bool *loopFlag)
{
    if (loopFlag == NULL) {
        amErrorSet(101, "amSoundIsLooping - loopFlag is NULL");
        return FALSE;
    }
    *loopFlag = FALSE;
    if (theSound == NULL) {
        amErrorSet(101, "amSoundIsLooping - theSound is NULL");
        return FALSE;
    }
    *loopFlag = theSound->loop == 1 ? TRUE : FALSE;
    return TRUE;
}

Bool amSoundAllocateVoiceChannel(AM_SOUND *theSound)
{
    if (theSound == NULL) {
        amErrorSet(101, "amSoundAllocateVoiceChannel - theSound is NULL");
        return FALSE;
    }
    if (!amVoiceAllocate(&theSound->voiceChannel, AM_ONESHOT_VOICE, theSound)) {
        return FALSE;
    }
    return TRUE;
}

Bool amSoundGetSampleRate(AM_SOUND *theSound, Uint32 *realWorldSampleRate)
{
    if (realWorldSampleRate == NULL) {
        amErrorSet(101, "amSoundGetSampleRate - realWorldSampleRate is NULL");
        return FALSE;
    }
    *realWorldSampleRate = 0;
    if (theSound == NULL) {
        amErrorSet(101, "amSoundGetSampleRate - theSound is NULL");
        return FALSE;
    }
    *realWorldSampleRate = theSound->sampleRate;
    return TRUE;
}

Bool amSoundGetVolume(AM_SOUND *theSound, Uint32 *aicaVolume)
{
    if (aicaVolume == NULL) {
        amErrorSet(101, "amSoundGetVolume - aicaVolume is NULL");
        return FALSE;
    }
    *aicaVolume = 0;
    if (theSound == NULL) {
        amErrorSet(101, "amSoundGetVolume - theSound is NULL");
        return FALSE;
    }
    *aicaVolume = theSound->volume;
    return TRUE;
}

Bool amSoundGetPan(AM_SOUND *theSound, Uint32 *pan)
{
    if (pan == NULL) {
        amErrorSet(101, "amSoundGetPan - pan is NULL");
        return FALSE;
    }
    *pan = 0;
    if (theSound == NULL) {
        amErrorSet(101, "amSoundGetPan - theSound is NULL");
        return FALSE;
    }
    *pan = theSound->pan;
    return TRUE;
}

Bool amSoundGetVoiceChannel(AM_SOUND *theSound, Uint32 *voiceChannel)
{
    if (voiceChannel == NULL) {
        amErrorSet(101, "amSoundGetVoiceChannel - voiceChannel is NULL");
        return FALSE;
    }
    *voiceChannel = 0;
    if (theSound == NULL) {
        amErrorSet(101, "amSoundGetVoiceChannel - theSound is NULL");
        return FALSE;
    }
    *voiceChannel = theSound->voiceChannel;
    return TRUE;
}

Bool amSoundGetCallback(AM_SOUND *theSound, AM_VOICE_CALLBACK *theCallback)
{
    if (*theCallback == NULL) {
        amErrorSet(101, "amSoundGetCallback - *theCallback is NULL");
        return FALSE;
    }
    *theCallback = NULL;
    if (theSound == NULL) {
        amErrorSet(101, "amSoundGetCallback - theSound is NULL");
        return FALSE;
    }
    *theCallback = theSound->callback;
    return TRUE;
}

Bool amSoundSetCurrentPlaybackRate(AM_SOUND *theSound, Uint32 sampleRate)
{
    if (theSound == NULL) {
        amErrorSet(101, "amSoundSetCurrentPlaybackRate - theSound is NULL");
        return FALSE;
    }
    if (sampleRate > 0x1139c4) {
        amErrorSet(0x3e9, "amSoundSetCurrentPlaybackRate - sampleRate is out of range");
        return FALSE;
    }
    if (!acDigiSetSampleRate(theSound->voiceChannel, sampleRate)) {
        amErrorSet(0x12d, "amSoundSetCurrentPlaybackRate - can't send command to driver");
        return FALSE;
    }
    return TRUE;
}

Bool amSoundSetVolume(AM_SOUND *theSound, Uint32 newVolume)
{
    if (theSound == NULL) {
        amErrorSet(101, "amSoundSetVolume - theSound is NULL");
        return FALSE;
    }
    if (newVolume > 127) {
        amErrorSet(0x191, "amSoundSetVolume - Warning: newVolume is out of range, reset to AM_MAX_VOLUME");
        newVolume = 127;
    }
    theSound->volume = newVolume;
    if (theSound->playing) {
        if (!acDigiSetVolume(theSound->voiceChannel, theSound->volume * 2 + 1)) {
            amErrorSet(0x12d, "amSoundSetVolume - can't send driver command");
            return FALSE;
        }
    }
    return TRUE;
}

Bool amSoundSetPan(AM_SOUND *theSound, Uint32 newPan)
{
    if (theSound == NULL) {
        amErrorSet(101, "amSoundSetPan - theSound is NULL");
        return FALSE;
    }
    if (newPan > 127) {
        amErrorSet(0x191, "amSoundSetPan - Warning: newPan is out of range, reset to AM_MAX_PAN");
        newPan = 127;
    }
    theSound->pan = newPan;
    if (theSound->playing) {
        if (!acDigiSetPan(theSound->voiceChannel, theSound->pan >> 2)) {
            amErrorSet(0x12d, "amSoundSetPan - can't send driver command");
            return FALSE;
        }
    }
    return TRUE;
}

Bool amSoundSetCallback(AM_SOUND *theSound, AM_VOICE_CALLBACK theCallback)
{
    if (theSound == NULL) {
        amErrorSet(101, "amSoundSetCallback - theSound is NULL");
        return FALSE;
    }
    if (theSound->playing) {
        amErrorSet(0x3eb, "amSoundSetPan - can't set the callback while sound is playing");
        return FALSE;
    }
    amVoiceInstallUserCallback(theSound->voiceChannel, theCallback);
    theSound->callback = theCallback;
    return TRUE;
}

Bool amSoundIsPlaying(AM_SOUND *theSound)
{
    if (theSound == NULL) {
        amErrorSet(101, "amSoundIsPlaying - theSound is NULL");
        return FALSE;
    }
    if (theSound->playing) {
        return TRUE;
    }
    return FALSE;
}

Bool amSoundStop(AM_SOUND *theSound)
{
    AM_VOICE_CALLBACK callback = NULL;
    Uint32 voiceChannel;
    Uint32 retries = 0;

    if (theSound == NULL) {
        amErrorSet(101, "amSoundStop - theSound is NULL");
        return FALSE;
    }
    if (!theSound->playing) {
        return FALSE;
    }
    if (theSound->voiceChannel == AM_NO_VOICE) {
        return FALSE;
    }
    if (!acDigiStop(theSound->voiceChannel)) {
retry:
        retries++;
        acSystemDelay(2000);
        if (!theSound->playing) {
            return TRUE;
        }
        if (retries > 20) {
            amErrorSet(0x12d, "amSoundStop - unable to stop sound after 20 retries");
            return FALSE;
        }
        if (!acDigiStop(theSound->voiceChannel)) {
            goto retry;
        }
    }
    if (!theSound->loop && theSound->playing == 1) {
        if (!_amSoundCloseVoiceChannel(theSound)) {
            return FALSE;
        }
        if (gAmSystem.voice.userCallback[theSound->voiceChannel]) {
            callback = gAmSystem.voice.userCallback[theSound->voiceChannel];
        }
        voiceChannel = theSound->voiceChannel;
        amVoiceFree(theSound->voiceChannel);
        theSound->playing = 0;
        theSound->voiceChannel = AM_NO_VOICE;
        if (callback) {
            callback(voiceChannel);
        }
    }
    if (theSound->loop == 0xff) {
        if (!_amSoundCloseVoiceChannel(theSound)) {
            return FALSE;
        }
        if (gAmSystem.voice.userCallback[theSound->voiceChannel]) {
            callback = gAmSystem.voice.userCallback[theSound->voiceChannel];
        }
        voiceChannel = theSound->voiceChannel;
        amVoiceFree(theSound->voiceChannel);
        theSound->voiceChannel = AM_NO_VOICE;
        theSound->playing = 0;
        if (callback) {
            callback(voiceChannel);
        }
    }
    return TRUE;
}

Bool amSoundStopAll(void)
{
    Uint32 voiceChannel;
    /* volatile only to match: the disc code keeps this counter in memory. */
    volatile Uint32 retries = 0;

    if (!acDigiMultiStop(-1, -1)) {
        return FALSE;
    }
    for (voiceChannel = 0; voiceChannel < AM_VOICES; voiceChannel++) {
        retries = 0;
        if (gAmSystem.voice.inUse[voiceChannel] == 1) {
retry:
            if (!acDigiClose(voiceChannel)) {
                acSystemDelay(3000);
                if (++retries > 20) {
                    goto next;
                }
                goto retry;
            }
            amVoiceFree(voiceChannel);
        }
next:
        ;
    }
    return TRUE;
}

Bool _amSoundCloseVoiceChannel(AM_SOUND *theSound)
{
    if (theSound == NULL) {
        amErrorSet(101, "_amSoundCloseVoiceChannel - theSound is NULL");
        return FALSE;
    }
    if (!acDigiClose(theSound->voiceChannel)) {
        amErrorSet(0x12d, "_amSoundCloseVoiceChannel - can't send driver command");
        return FALSE;
    }
    return TRUE;
}

Bool amSoundPlay(AM_SOUND *theSound)
{
    Uint32 rate = 0;
    Uint32 dry = 0;
    Uint32 wet = 0;

    if (theSound == NULL) {
        amErrorSet(101, "amSoundPlay - theSound is NULL");
        return FALSE;
    } else if (theSound->voiceChannel == AM_NO_VOICE) {
        amErrorSet(0x2bf, "amSoundPlay - uninitialized voice channel");
        return FALSE;
    } else if (!amSoundRandomizeSampleRate(theSound->sampleRate, theSound->pitchRange, &rate)) {
        amVoiceFree(theSound->voiceChannel);
        theSound->voiceChannel = AM_NO_VOICE;
        amErrorSet(0x321, "amSoundPlay - unable to get random pitch amount");
        return FALSE;
    }
    if (!amSoundGetMixLevels(theSound->sourceMix, &wet, &dry) || !amSoundPlayRaw(theSound->voiceChannel,
        theSound->size, theSound->address, rate,
                           theSound->audioType, theSound->f24, theSound->loop, theSound->callback,
                           dry, wet, theSound->volume, theSound->pan, theSound->mixerChannel,
                           theSound->effectsOn)) {
        amVoiceFree(theSound->voiceChannel);
        theSound->voiceChannel = AM_NO_VOICE;
        return FALSE;
    }
    theSound->playing = 1;
    return TRUE;
}

Bool amSoundPlayRaw(Uint32 voiceChannel, Uint32 sizeInBytes, Uint32 address, Uint32 sampleRate,
                    Sint32 aicaAudioType, Uint32 f24, Sint32 loop, AM_VOICE_CALLBACK callback,
                    Uint32 dryVolume, Uint32 wetVolume, Uint32 channelVolume, Uint32 pan,
                    Uint32 mixerChannel, Sint32 effectsOnOrOff)
{
    Uint32 samples;
    Uint32 last;
    AM_VOICE_CALLBACK userCallback;
    Uint32 loopStart;
    /* After acDigiOpen, type is reused for acDigiPlayWithParameters's loopEnd and sizeInBytes for its c, always 0. */
    Sint32 type = aicaAudioType;
    Uint32 mixer = mixerChannel;
    Uint32 zeroHigh = 0;
    Uint32 zeroLow = 0;
    /* Inferred dead store: it gives pan the register rank that the disc code shows. */
    if (0) {
        pan = 0;
    }
    (void)f24;

    if (voiceChannel == AM_NO_VOICE) {
        amErrorSet(0x2bf, "amSoundPlayRaw - voice channel not initialized");
        return FALSE;
    }
    if (sizeInBytes == 0) {
        amErrorSet(103, "amSoundPlayRaw - sizeInBytes is 0");
        return FALSE;
    }
    if (address == 0) {
        amErrorSet(101, "amSoundPlayRaw - address is 0x00");
        return FALSE;
    }
    if (sampleRate > 0x1139c4) {
        amErrorSet(0x3e9, "amSoundPlayRaw - sampleRate is out of range");
        return FALSE;
    }
    if (type < 0 || type > 3) {
        amErrorSet(0x322, "amSoundPlayRaw - aicaAudioType is out of range");
        return FALSE;
    }
    if (dryVolume > 127) {
        dryVolume = 127;
        amErrorSet(0x191, "amSoundPlayRaw - dryVolume is out of range, reset to AM_MAX_VOLUME");
    }
    if (wetVolume > 127) {
        wetVolume = 127;
        amErrorSet(0x191, "amSoundPlayRaw - wetVolume is out of range, reset to AM_MAX_VOLUME");
    }
    if (channelVolume > 255) {
        channelVolume = 255;
        amErrorSet(0x191, "amSoundPlayRaw - channelVolume is out of range, reset to AM_MAX_CHANNEL_VOLUME");
    }
    if (pan > 127) {
        pan = 127;
        amErrorSet(0x191, "amSoundPlayRaw - pan is out of range, reset to AM_MAX_PAN");
    }
    if (mixer > 15) {
        amErrorSet(102, "amSoundPlayRaw - mixerChannel is out of range");
        return FALSE;
    }
    if (effectsOnOrOff != 0 && effectsOnOrOff != 1) {
        amErrorSet(102, "amSoundPlayRaw - effectsOnOrOff is out of range");
        return FALSE;
    }
    address &= 0x3fffff;
    if (type == 0) {
        samples = sizeInBytes >> 1;
    } else if (type == 1) {
        samples = sizeInBytes;
    } else if (type == 2 || type == 3) {
        samples = sizeInBytes << 1;
    } else {
        amErrorSet(0x321, "amSoundPlayRaw - aicaAudioType is out of range");
        return FALSE;
    }
    userCallback = callback;
    amVoiceInstallUserCallback(voiceChannel, userCallback);
    if (!acDigiOpen(voiceChannel, address, sizeInBytes, type, sampleRate)) {
        amErrorSet(0x12d, "amSoundPlayRaw - can't send driver command");
        return FALSE;
    }
    if (effectsOnOrOff == 0) {
        wetVolume = 0;
        mixer = 0;
    }
    if (effectsOnOrOff == 1) {
        if (amSoundIsQChannel(mixer) == 1) {
            pan = 64;
        }
    }
    if (!loop) {
        loopStart = last = samples - 10;
        if (last > 0xffff) {
            gInternalError = AM_NO_VOICE;
        }
        sizeInBytes = 0;
        type = 0;
    } else {
        loopStart = 0;
        sizeInBytes = 0;
        type = samples;
    }
    if (!acDigiPlayWithParameters(voiceChannel, channelVolume * 2 + 1, pan >> 2, mixer, wetVolume,
                     dryVolume, zeroHigh, zeroLow, loopStart, sizeInBytes, type)) {
        amErrorSet(0x12d, "amSoundPlayRaw - play failed can't send driver command");
        return FALSE;
    }
    if (amSoundIsQChannel(mixer) == 1) {
        if (!acDspSetQSoundAngle(mixer - gAmSystem.qFirst, pan)) {
            amErrorSet(0x12d, "amSoundPlayRaw - Warning: acDspSetQSoundAngle() failed");
        }
    }
    return TRUE;
}
