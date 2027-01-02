/* Audio64 amUtil (offset 0xd251c in the main program, 1424 bytes, compiled for size):
   sample format, rate, length and volume conversions. */
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;
#define NULL 0
#define TRUE 1
#define FALSE 0

extern void amErrorSet(Sint32 code, const char *msg);

Bool amUtilGetNibblesPerFrame(Sint32 aicaSampleType, Uint32 *nibblesPerFrame);
Bool amUtilGetSampleRate(Sint32 aicaSampleRate, Uint32 *sampleRate);

Bool amUtilGetAicaVolume(Uint32 midiVolume, Uint32 *aicaVolume)
{
    if (aicaVolume == NULL) {
        amErrorSet(101, "amUtilGetAicaVolume - aicaVolume is NULL");
        return FALSE;
    }
    if (midiVolume > 127) {
        amErrorSet(401, "amUtilGetAicaVolume - Warning: midiVolume is out of range, truncated to 127");
        midiVolume = 127;
    }
    *aicaVolume = midiVolume >> 2;
    return TRUE;
}

Bool amUtilAlignNumber(Uint32 number, Uint32 alignment, Uint32 *result)
{
    Uint32 remainder;

    if (alignment == 0) {
        amErrorSet(104, "amUtilAlignNumber - theAlignment is 0, cant divide by 0");
        return FALSE;
    }
    if (result == NULL) {
        amErrorSet(101, "amUtilAlignNumber - theResult is NULL");
        return FALSE;
    }
    remainder = number % alignment;
    if (remainder) {
        number -= remainder;
        number += alignment;
    }
    *result = number;
    return TRUE;
}

Bool amUtilGetLengthInFrames(Sint32 aicaSampleType, Uint32 channels, Uint32 size, Uint32 *lengthInFrames)
{
    Uint32 nibblesPerFrame = 0;

    if (channels == 0) {
        amErrorSet(105, "amUtilGetLengthInFrames - channels is 0, can't divide by 0");
        return FALSE;
    }
    if (!amUtilGetNibblesPerFrame(aicaSampleType, &nibblesPerFrame)) {
        return FALSE;
    }
    if (nibblesPerFrame == 0) {
        amErrorSet(801, "amUtilGetLengthInFrames - nibblesPerFrame is 0, can't divide by 0");
        return FALSE;
    }
    *lengthInFrames = size / channels / nibblesPerFrame;
    return TRUE;
}

Bool amUtilGetNibblesPerFrame(Sint32 aicaSampleType, Uint32 *nibblesPerFrame)
{
    if (nibblesPerFrame == NULL) {
        amErrorSet(101, "amUtilGetNibblesPerFrame - nibblesPerFrame is NULL");
        return FALSE;
    }
    if (aicaSampleType == 0) {
        *nibblesPerFrame = 4;
    } else if (aicaSampleType == 1) {
        *nibblesPerFrame = 2;
    } else if (aicaSampleType == 2 || aicaSampleType == 3) {
        *nibblesPerFrame = 1;
    } else {
        amErrorSet(802, "amUtilGetNibblesPerFrame - unsupported aica audio type");
        return FALSE;
    }
    return TRUE;
}

Bool amUtilGetSampleRate(Sint32 aicaSampleRate, Uint32 *sampleRate)
{
    if (sampleRate == NULL) {
        amErrorSet(101, "amUtilGetSampleRate - sampleRate is NULL");
        return FALSE;
    }
    if (aicaSampleRate == 0) {
        *sampleRate = 44100;
    } else if (aicaSampleRate == -1) {
        *sampleRate = 22050;
    } else if (aicaSampleRate == -2) {
        *sampleRate = 11025;
    } else if (aicaSampleRate == -3) {
        *sampleRate = 5012;
    } else if (aicaSampleRate == -4) {
        *sampleRate = 2056;
    } else if (aicaSampleRate == -5) {
        *sampleRate = 1253;
    } else if (aicaSampleRate == -6) {
        *sampleRate = 626;
    } else if (aicaSampleRate == -7) {
        *sampleRate = 313;
    } else if (aicaSampleRate == -8) {
        *sampleRate = 156;
    } else {
        amErrorSet(803, "amUtilGetSampleRate - unsupported aica sample rate");
        return FALSE;
    }
    return TRUE;
}

Bool amUtilGetLengthInMs(Sint32 aicaSampleType, Uint32 channels, Uint32 size, Sint32 aicaSampleRate, Uint32 *lengthInMs)
{
    Uint32 bytes;
    Uint32 perChannel;
    Uint32 nibblesPerFrame = 0;
    Uint32 sampleRate = 0;
    float rate;
    float frames;
    float seconds;

    if (lengthInMs == NULL) {
        amErrorSet(101, "amUtilGetLengthInMs - lengthInMs is NULL");
        return FALSE;
    }
    if (channels == 0) {
        amErrorSet(105, "amUtilGetLengthInMs - channels is 0, can't divide by 0");
        return FALSE;
    }
    if (size == 0) {
        amErrorSet(103, "amUtilGetLengthInMs - size is 0");
        return FALSE;
    }
    perChannel = size / channels;
    bytes = perChannel * 2;
    if (!amUtilGetNibblesPerFrame(aicaSampleType, &nibblesPerFrame)) {
        return FALSE;
    }
    if (!amUtilGetSampleRate(aicaSampleRate, &sampleRate)) {
        return FALSE;
    }
    rate = (float)sampleRate;
    frames = (float)(bytes / nibblesPerFrame);
    seconds = frames / rate;
    *lengthInMs = (Uint32)(seconds * 1000.0f);
    return TRUE;
}

Bool amUtilGetMsPerIrq(Sint32 aicaSampleType, Sint32 aicaSampleRate, Uint32 size, Uint32 *msPerIrq)
{
    Uint32 nibblesPerFrame = 0;
    Uint32 sampleRate = 0;
    float msPerFrame;
    float a = 2.0f;
    float nibbles;
    float b;
    float frames;
    float result;

    b = 2.0f;
    if (msPerIrq == NULL) {
        amErrorSet(101, "amUtilGetMsPerIrq - msPerIrq is NULL");
        return FALSE;
    }
    if (!amUtilGetNibblesPerFrame(aicaSampleType, &nibblesPerFrame)) {
        return FALSE;
    }
    nibbles = (float)nibblesPerFrame;
    if (!amUtilGetSampleRate(aicaSampleRate, &sampleRate)) {
        return FALSE;
    }
    result = (float)sampleRate;
    msPerFrame = 1000.0f / result;
    frames = (float)size * a;
    result = frames / nibbles;
    frames = result / b;
    result = msPerFrame * frames;
    *msPerIrq = (Uint32)result;
    return TRUE;
}

Bool amUtilGetAicaSampleType(Uint32 bitDepth, Sint32 *aicaSampleType)
{
    if (aicaSampleType == NULL) {
        *aicaSampleType = 0;
        amErrorSet(101, "amUtilGetAicaSampleType - aicaSampleType is NULL");
        return FALSE;
    }
    if (bitDepth == 16) {
        *aicaSampleType = 0;
    } else if (bitDepth == 8) {
        *aicaSampleType = 1;
    } else if (bitDepth == 4) {
        *aicaSampleType = 3;
    } else {
        *aicaSampleType = 0;
        amErrorSet(804, "amUtilGetAicaSampleType - unsupported bit depth");
        return FALSE;
    }
    return TRUE;
}

Bool amUtilGetAicaSampleRate(Uint32 sampleRate, Sint32 *aicaSampleRate)
{
    if (aicaSampleRate == NULL) {
        *aicaSampleRate = 0;
        amErrorSet(101, "amUtilGetAicaSampleRate - aicaSampleRate is NULL");
        return FALSE;
    }
    if (sampleRate == 44100) {
        *aicaSampleRate = 0;
    } else if (sampleRate == 22050) {
        *aicaSampleRate = -1;
    } else if (sampleRate == 11025) {
        *aicaSampleRate = -2;
    } else if (sampleRate == 5012) {
        *aicaSampleRate = -3;
    } else {
        *aicaSampleRate = 0;
        amErrorSet(803, "amUtilGetAicaSampleRate - unsupported aica sample rate");
        return FALSE;
    }
    return TRUE;
}

Bool amUtilGetMiddleOfBufferInFrames(Uint32 bitDepthOfSample, Uint32 sizeOfBufferInBytes, Uint32 *middleInFrames)
{
    Uint32 middle;

    if (middleInFrames == NULL) {
        amErrorSet(101, "amUtilGetMiddleOfBufferInFrames - middleInFrames is NULL");
        return FALSE;
    }
    if (bitDepthOfSample != 4 && bitDepthOfSample != 8 && bitDepthOfSample != 16) {
        amErrorSet(804, "amUtilGetMiddleOfBufferInFrames - bitDepthOfSample must be >= 4");
        return FALSE;
    }
    if (sizeOfBufferInBytes == 0) {
        amErrorSet(103, "amUtilGetMiddleOfBufferInFrames - sizeOfBufferInBytes must be > 0");
        return FALSE;
    }
    if (bitDepthOfSample == 16) {
        middle = sizeOfBufferInBytes >> 2;
    } else if (bitDepthOfSample == 8) {
        middle = sizeOfBufferInBytes >> 1;
    } else if (bitDepthOfSample == 4) {
        middle = sizeOfBufferInBytes;
    } else {
        amErrorSet(804, "amUtilGetMiddleOfBufferInFrames - bitDepthOfSample must be 4,8 or 16");
        return FALSE;
    }
    *middleInFrames = middle;
    return TRUE;
}

Bool amUtilGetEndOfBufferInFrames(Uint32 bitDepthOfSample, Uint32 sizeOfBufferInBytes, Uint32 *frames)
{
    Uint32 result;

    if (bitDepthOfSample != 4 && bitDepthOfSample != 8 && bitDepthOfSample != 16) {
        amErrorSet(804, "amUtilGetMiddleOfBufferInFrames - bitDepthOfSample must be 4,8 or 16");
        return FALSE;
    }
    if (sizeOfBufferInBytes == 0) {
        amErrorSet(103, "amUtilGetMiddleOfBufferInFrames - sizeOfBufferInBytes must be > 0");
        return FALSE;
    }
    if (frames == NULL) {
        amErrorSet(101, "amUtilGetMiddleOfBufferInFrames - middleInFrames is NULL");
        return FALSE;
    }
    if (bitDepthOfSample == 16) {
        result = sizeOfBufferInBytes >> 1;
    } else if (bitDepthOfSample == 8) {
        result = sizeOfBufferInBytes;
    } else if (bitDepthOfSample == 4) {
        result = sizeOfBufferInBytes << 1;
    } else {
        amErrorSet(804, "amUtilGetMiddleOfBufferInFrames - bitDepthOfSample must be 4,8 or 16");
        return FALSE;
    }
    *frames = result;
    return TRUE;
}
