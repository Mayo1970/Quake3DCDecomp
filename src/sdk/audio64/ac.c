/* Audio64 ac layer (0xa8f00): driver commands for digital audio, MIDI, CD and DSP.
   The dead if (0) blocks are inferred; they make SHC assign registers in the disc's order. */
typedef long Sint32;
typedef short Sint16;
typedef unsigned long Uint32;
typedef unsigned short Uint16;
typedef unsigned char Uint8;
typedef Sint32 Bool;

typedef union {
    Uint32 init[4];
    struct {
        Uint16 number;
        Uint8 parameter[14];
    } cmd;
} AC_COMMAND;

typedef struct {
    Uint32 unk0;
    Uint32 *ipc;
    Uint8 pad0[0x74];
    Uint32 mode;
    Uint8 pad1[0x10];
    Uint16 mask[4];
} AC_STATE;

extern void acErrorSet(Sint32 code, const char *msg);
extern Bool (*gAcCmdQueueHandler)(AC_COMMAND *cmd);
extern Uint32 gAcSystemFlag;
char *audio64Build = "\nAudio64 Ver 11.0.h.2 Build:Sep 26 2000 21:51:48\n";
volatile Uint32 gAcInterruptsRequested = 0;
volatile Uint32 gAcInterruptsReceived = 0;
extern AC_STATE gAcSystem;
extern Bool acG2ReadLong(Uint32 *address, Uint32 *value);
extern Uint32 acTranslateVolume(Uint32 volume);
extern float floorf(float x);
extern float powf(float x, float y);
extern float log10f(float x);

/* ipc[AC_READ_POSITION] is the byte offset from ipc to the read position table,
   which holds one Uint32 per port. */
#define AC_READ_POSITION 58

#define AC_CLEAR(c) (c)->init[0] = (c)->init[1] = (c)->init[2] = (c)->init[3] = 0;
#define AC_PUT32(p, v) \
    (p)[0] = (Uint8)(v); (p)[1] = (Uint8)((v) >> 8); \
    (p)[2] = (Uint8)((v) >> 16); (p)[3] = (Uint8)((v) >> 24)
#define AC_PUT16(p, v) (p)[0] = (Uint8)(v); (p)[1] = (Uint8)((v) >> 8)

Bool acCalcOctaveAndFnum(Uint32 rate, Sint32 *octave, Uint32 *fnum);
void acMarkPortOpen(Uint32 port);
void acMarkPortClosed(Uint32 port);

Bool acSystemSetMasterVolume(Uint32 masterVolume)
{
    AC_COMMAND cmd;

    if (masterVolume > 15) {
        acErrorSet(0x191,
            "acSystemSetMasterVolume - Warning: masterVolume is out of range, has been truncated to AC_MAX_SEND_LEVEL");
        masterVolume = 15;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x81;
    cmd.cmd.parameter[0] = masterVolume;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acSystemSetMasterVolume - can't send driver command");
    return 0;
}

Bool acDigiGetCurrentReadPosition(Uint32 port, Uint32 *position)
{
    if (gAcSystemFlag == 0) {
        acErrorSet(0x12f, "acDigiGetCurrentReadPosition - Driver not installed");
        *position = 0;
        return 0;
    }
    if (port >= 64) {
        acErrorSet(102, "acDigiGetCurrentReadPosition - port is out of range");
        *position = 0;
        return 0;
    }
    return acG2ReadLong((Uint32 *)(gAcSystem.ipc[AC_READ_POSITION] + (Uint32)gAcSystem.ipc + port * 4), position);
}

void acGetFreePortCounts(Uint32 *digi, Uint32 *midi)
{
    Uint32 count;
    Uint32 i;
    Uint32 first;
    Uint32 last;
    Uint16 bit;

    if (digi) {
        count = 0;
        if (gAcSystem.mode == 2) {
            first = 0;
            last = 1;
        } else {
            first = 0;
            last = 4;
        }
        for (i = first; i < last; i++) {
            for (bit = 1; bit != 0; bit <<= 1) {
                count += (gAcSystem.mask[i] & bit) == 0;
            }
        }
        *digi = count;
    }
    if (midi) {
        count = 0;
        if (gAcSystem.mode == 2) {
            for (bit = 1; bit != 0; bit <<= 1) {
                count += (gAcSystem.mask[1] & bit) == 0;
            }
        }
        *midi = count;
    }
}

void acMarkPortOpen(Uint32 port)
{
    if (gAcSystem.mode == 2) {
        if (port < 16) {
            gAcSystem.mask[0] |= 1 << port;
        } else if (port < 32) {
            gAcSystem.mask[1] |= 1 << (port - 16);
        }
    } else {
        if (port < 16) {
            gAcSystem.mask[0] |= 1 << port;
        } else if (port < 32) {
            gAcSystem.mask[1] |= 1 << (port - 16);
        } else if (port < 48) {
            gAcSystem.mask[2] |= 1 << (port - 32);
        } else if (port < 64) {
            gAcSystem.mask[3] |= 1 << (port - 48);
        }
    }
}

void acMarkPortClosed(Uint32 port)
{
    if (gAcSystem.mode == 2) {
        if (port < 16) {
            gAcSystem.mask[0] &= ~(1 << port);
        } else if (port < 32) {
            gAcSystem.mask[1] &= ~(1 << (port - 16));
        }
    } else {
        if (port < 16) {
            gAcSystem.mask[0] &= ~(1 << port);
        } else if (port < 32) {
            gAcSystem.mask[1] &= ~(1 << (port - 16));
        } else if (port < 48) {
            gAcSystem.mask[2] &= ~(1 << (port - 32));
        } else if (port < 64) {
            gAcSystem.mask[3] &= ~(1 << (port - 48));
        }
    }
}

Bool acDigiSetFilterEnvelope(Uint32 port, Uint32 voff, Uint32 lpslnk, Uint32 a0,
    Uint32 a1, Uint32 a2, Uint32 a3, Uint32 a4, Uint32 b0, Uint32 b1,
    Uint8 b2, Uint32 b3)
{
    AC_COMMAND cmd;
    Uint32 low;
    Uint32 w;

    if (port >= 64) {
        acErrorSet(102, "acDigiSetFilterEnvelope - port is out of range");
        return 0;
    }
    if (a0 < 8) a0 = 8;
    if (a0 > 0x1ff8) a0 = 0x1ff8;
    if (0) { a2++; }
    if (a1 < 8) a1 = 8;
    if (a1 > 0x1ff8) a1 = 0x1ff8;
    if (a2 < 8) a2 = 8;
    if (a2 > 0x1ff8) a2 = 0x1ff8;
    if (a3 < 8) a3 = 8;
    if (a3 > 0x1ff8) a3 = 0x1ff8;
    if (a4 < 8) a4 = 8;
    if (0) { low = 0; }
    if (a4 > 0x1ff8) a4 = 0x1ff8;
    low = lpslnk & 7;
    lpslnk &= 0x18;
    lpslnk |= ((voff ^= 1) & 1) << 5;
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xae;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = b2 & 31;
    w = (low << 29) | (a0 << 16) | (lpslnk << 10) | a1;
    AC_PUT32(&cmd.cmd.parameter[2], w);
    w = (a2 << 16) | a3;
    AC_PUT32(&cmd.cmd.parameter[6], w);
    w = (a4 << 16) | (b0 << 10) | (b1 << 5) | b3;
    AC_PUT32(&cmd.cmd.parameter[10], w);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiSetFilterEnvelope - can't send driver command");
    return 0;
}

Bool acDigiSetAmplitudeEnvelope(Uint32 port, Uint32 ar, Uint32 d1r, Uint32 d2r,
    Uint32 rr, Uint32 dl, Uint32 krs, Uint32 lpslnk)
{
    AC_COMMAND cmd;

    if (port >= 64) {
        acErrorSet(102, "acDigiSetFilterEnvelope - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 49;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = ar & 31;
    cmd.cmd.parameter[2] = d1r & 31;
    cmd.cmd.parameter[3] = d2r & 31;
    cmd.cmd.parameter[4] = rr & 31;
    cmd.cmd.parameter[5] = dl & 31;
    cmd.cmd.parameter[6] = krs & 15;
    cmd.cmd.parameter[7] = lpslnk & 1;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiSetAmplitudeEnvelope - can't send driver command");
    return 0;
}

Bool acDigiSetLfoRegisters(Uint32 port, Uint32 reset, Uint32 freq, Uint32 pwave,
    Uint32 plevel, Uint32 awave, Uint32 alevel)
{
    AC_COMMAND cmd;

    if (port >= 64) {
        acErrorSet(102, "acDigiSetFilterEnvelope - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 50;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = reset & 1;
    cmd.cmd.parameter[2] = freq & 31;
    cmd.cmd.parameter[3] = pwave & 3;
    cmd.cmd.parameter[4] = plevel & 7;
    cmd.cmd.parameter[5] = awave & 3;
    cmd.cmd.parameter[6] = alevel & 7;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiSetLfoRegisters - can't send driver command");
    return 0;
}

Bool acSystemSetStereoOrMono(Uint32 mode)
{
    AC_COMMAND cmd;

    if (mode > 1) {
        acErrorSet(0x191, "acSystemSetStereoOrMono - Warning: playback mode is undefined, reset to stereo");
        mode = 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x8a;
    cmd.cmd.parameter[0] = mode;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acSystemSetStereoOrMono - can't send driver command");
    return 0;
}

Bool acDigiSetLoopPoints(Uint32 port, Uint32 loopStart, Uint32 loopEnd)
{
    AC_COMMAND cmd;

    if (loopStart > 0xffff || loopEnd > 0xffff) {
        acErrorSet(0x191, "acDigiSetLoopPoints - Loop Start or Loop End > 64k, values truncated");
        loopStart = (Uint16)loopStart;
        loopEnd = (Uint16)loopEnd;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 48;
    cmd.cmd.parameter[0] = port;
    AC_PUT32(&cmd.cmd.parameter[2], loopStart);
    AC_PUT32(&cmd.cmd.parameter[6], loopEnd);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiSetLoopPoints - can't send driver command");
    return 0;
}

Bool acDigiPlay(Uint32 port, Uint32 startOffset, Sint16 aicaLoopFlag)
{
    AC_COMMAND cmd;

    if (port >= 64) {
        acErrorSet(102, "acDigiPlay - port is out of range");
        return 0;
    }
    if (aicaLoopFlag != 0xff && aicaLoopFlag != 0) {
        aicaLoopFlag = 0;
        acErrorSet(0x191, "acDigiPlay - Warning: aicaLoopFlag is out of range, has been set to AC_LOOP_OFF");
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x93;
    cmd.cmd.parameter[0] = port;
    AC_PUT32(&cmd.cmd.parameter[2], startOffset);
    AC_PUT32(&cmd.cmd.parameter[6], aicaLoopFlag);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiPlay - can't send driver command");
    return 0;
}

Bool acDigiPlayWithLoopParameters(Uint32 port, Uint32 startOffset, Sint32 aicaLoopFlag,
    Uint16 loopStart, Uint16 loopEnd)
{
    AC_COMMAND cmd;

    if (port >= 64) {
        acErrorSet(102, "acDigiPlayWithLoopParameters - port is out of range");
        return 0;
    }
    if (aicaLoopFlag != 0xff && aicaLoopFlag != 0) {
        aicaLoopFlag = 0;
        acErrorSet(0x191,
            "acDigiPlayWithLoopParameters - Warning: aicaLoopFlag is out of range, has been set to AC_LOOP_OFF");
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x93;
    cmd.cmd.parameter[0] = port;
    AC_PUT32(&cmd.cmd.parameter[2], startOffset);
    AC_PUT32(&cmd.cmd.parameter[6], aicaLoopFlag);
    AC_PUT16(&cmd.cmd.parameter[10], loopStart);
    AC_PUT16(&cmd.cmd.parameter[12], loopEnd);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiPlayWithLoopParameters - can't send driver command");
    return 0;
}

Bool acDigiPlayWithParameters(Uint32 port, Uint32 volume, Uint32 pan, Uint32 a3,
    Uint32 a4, Uint32 a5, Sint32 rate, Sint32 rateMode, Uint32 a8, Uint16 a9,
    Uint16 a10)
{
    float fl;
    AC_COMMAND cmd;
    Sint32 octave;
    Uint32 pitch;
    float f;
    Uint32 v;
    Uint32 fnum;
    Sint32 z;

    z = 0;
    fnum = octave = z;
    if (port >= 64) {
        acErrorSet(102, "acDigiPlayWithParameters - port is out of range");
        return 0;
    }
    gAcInterruptsRequested++;
    if (0) { pan++; }
    if (rateMode == 1) {
        acCalcOctaveAndFnum(rate, &octave, &fnum);
    }
    if (rateMode == 2) {
        f = (float)rate / 1200.0f;
        fl = floorf(f);
        octave = (Sint32)fl;
        f -= fl;
        fnum = (Uint32)((powf(2.0f, f) - 1.0f) * 1024.0f + 0.5f);
        if (fnum > 0x3ff) {
            fnum -= 0x400;
            octave++;
        }
    }
    if (octave < -4) {
        acErrorSet(102, "acDigiPlayWithParameters - Warning: can't play sample rates of < 2506");
        octave = -4;
    }
    octave = (octave & 15) << 11;
    fnum &= 0x3ff;
    pitch = octave | fnum;
    if (rateMode == 1) {
        pitch |= 0x400;
    }
    v = (Uint8)volume;
    v = v ^ 0xff;
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xad;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = v;
    cmd.cmd.parameter[2] = pan;
    cmd.cmd.parameter[3] = (a4 << 4) | a3;
    cmd.cmd.parameter[4] = pitch >> 8;
    cmd.cmd.parameter[5] = pitch;
    AC_PUT16(&cmd.cmd.parameter[6], a8);
    cmd.cmd.parameter[8] = a5;
    AC_PUT16(&cmd.cmd.parameter[10], a9);
    AC_PUT16(&cmd.cmd.parameter[12], a10);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiPlayWithParameters - can't send driver command");
    return 0;
}

Bool acCalcOctaveAndFnum(Uint32 rate, Sint32 *octave, Uint32 *fnum)
{
    float r;
    float q;
    float x;
    Sint32 oct;
    Uint32 n;

    if (rate < 2506) {
        rate = 2506;
    }
    r = (float)rate / 44100.0f;
    q = log10f(r) / log10f(2.0f);
    if (q < 0.0f) {
        oct = (Sint32)q;
        if ((float)oct > q) {
            oct--;
        }
    } else {
        oct = (Sint32)q;
    }
    x = powf(2.0f, (float)oct);
    x = (float)rate / (x * 44100.0f);
    x = x - 1.0f;
    x *= 1024.0f;
    if (x > 0.0f && x < 1023.0f) {
        x += 1.0f;
    }
    n = x;
    *fnum = n;
    *octave = oct;
    return 1;
}

Bool acSystemRequestArmInterrupt(Uint32 port)
{
    AC_COMMAND cmd;

    if (port >= 255) {
        acErrorSet(102, "acSystemRequestArmInterrupt - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x9e;
    cmd.cmd.parameter[0] = port;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acSystemRequestArmInterrupt - can't send driver command");
    return 0;
}

Bool acSetMultiPlayMask(Uint32 port, Uint32 *upperMask, Uint32 *lowerMask)
{
    if (upperMask == 0 || lowerMask == 0) {
        acErrorSet(101, "acSetMultiPlayMask - upperMask or lowerMask is NULL");
        return 0;
    }
    if (port >= 64) {
        acErrorSet(102, "acSetMultiPlayMask - port is out of range");
        return 0;
    }
    if (port > 31) {
        *upperMask |= 1 << (port - 32);
    } else {
        *lowerMask |= 1 << port;
    }
    return 1;
}

Bool acDigiMultiPlay(Sint32 aicaLoopFlag, Uint32 upperMask, Uint32 lowerMask)
{
    AC_COMMAND cmd;

    if (aicaLoopFlag != 0xff && aicaLoopFlag != 0) {
        acErrorSet(0x191, "acDigiMultiPlay - Warning: aicaLoopFlag is out of range, set to AC_LOOP_OFF");
        aicaLoopFlag = 0.0f ? 1 : 0;
    }
    if (upperMask == 0 && lowerMask == 0) {
        acErrorSet(102, "acDigiMultiPlay- masks are 0");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x9d;
    AC_PUT32(&cmd.cmd.parameter[2], upperMask);
    AC_PUT32(&cmd.cmd.parameter[6], lowerMask);
    if (gAcCmdQueueHandler(&cmd)) {
        AC_CLEAR(&cmd);
        cmd.cmd.number = 0x9c;
        cmd.cmd.parameter[0] = aicaLoopFlag;
        AC_PUT32(&cmd.cmd.parameter[2], upperMask);
        AC_PUT32(&cmd.cmd.parameter[6], lowerMask);
        if (gAcCmdQueueHandler(&cmd)) {
            return 1;
        }
    }
    acErrorSet(0x12d, "acDigiMultiPlay - can't send driver command");
    return 0;
}

Bool acDigiMultiStop(Uint32 upperMask, Uint32 lowerMask)
{
    AC_COMMAND cmd;

    if (upperMask == 0 && lowerMask == 0) {
        acErrorSet(102, "acDigiMultiStop - masks are 0");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x9d;
    AC_PUT32(&cmd.cmd.parameter[2], upperMask);
    AC_PUT32(&cmd.cmd.parameter[6], lowerMask);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiMultiStop - can't send driver command");
    return 0;
}

Bool acDigiOpen(Uint32 port, Uint32 address, Uint32 sizeInBytes, Uint32 audioType,
    Uint32 sampleRate)
{
    AC_COMMAND cmd;
    Uint32 pitch;
    Sint32 octave = 0;
    Uint32 fnum = 0;

    if (port >= 64) {
        acErrorSet(102, "acDigiOpen - port is out of range");
        return 0;
    }
    if (address == 0) {
        acErrorSet(102, "acDigiOpen - address is NULL");
        return 0;
    }
    if (audioType != 0 && audioType != 1 && audioType != 3 && audioType != 2) {
        acErrorSet(102, "acDigiOpen - audioType is out of range");
        return 0;
    }
    if (sizeInBytes == 0) {
        acErrorSet(103, "acDigiOpen - sizeInBytes is 0");
        return 0;
    }
    if ((audioType == 0 ? sizeInBytes >> 1 : audioType == 2 ? sizeInBytes << 1
        : audioType == 3 ? sizeInBytes << 1 : sizeInBytes) > 0xffff) {
        acErrorSet(102, "acDigiOpen - Buffersize in Samples is > 64k");
        return 0;
    }
    if (sampleRate > 1128900) {
        acErrorSet(104, "acDigiOpen - sampleRate is out of range");
        return 0;
    }
    acCalcOctaveAndFnum(sampleRate, &octave, &fnum);
    octave &= 15;
    octave <<= 11;
    fnum &= 0x3ff;
    pitch = octave | fnum;
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x90;
    cmd.cmd.parameter[0] = port;
    AC_PUT32(&cmd.cmd.parameter[2], address);
    AC_PUT32(&cmd.cmd.parameter[6], sizeInBytes);
    cmd.cmd.parameter[10] = audioType;
    cmd.cmd.parameter[11] = pitch >> 8;
    cmd.cmd.parameter[12] = pitch;
    if (gAcCmdQueueHandler(&cmd)) {
        acMarkPortOpen(port);
        return 1;
    }
    acErrorSet(0x12d, "acDigiOpen - can't send driver command");
    return 0;
}

Bool acDigiSetSampleRate(Uint32 port, Uint32 sampleRate)
{
    AC_COMMAND cmd;
    Sint32 octave = 0;
    Uint32 fnum = 0;

    if (port >= 64) {
        acErrorSet(102, "acDigiSetSampleRate - port is out of range");
        return 0;
    }
    if (sampleRate > 1128900) {
        acErrorSet(104, "acDigiSetSampleRate - sampleRate is out of range");
        return 0;
    }
    acCalcOctaveAndFnum(sampleRate, &octave, &fnum);
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xac;
    cmd.cmd.parameter[0] = port;
    AC_PUT32(&cmd.cmd.parameter[2], fnum);
    AC_PUT32(&cmd.cmd.parameter[6], octave);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiSetSampleRate - can't send driver command");
    return 0;
}

Bool acDspSetQSoundAngle(Uint32 port, Uint32 angle)
{
    AC_COMMAND cmd;

    if (port >= 64) {
        acErrorSet(102, "acDigiSetQSoundAngle - port is out of range");
        return 0;
    }
    if (angle > 127) {
        acErrorSet(0x191, "acDigiSetQSoundAngle - Warning: angle is out of range, has been set to 127");
        angle = 127;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x99;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = angle;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDspSetQSoundAngle - can't send driver command");
    return 0;
}

Bool acDspInstallProgram(Uint32 address, Uint32 sizeInBytes)
{
    AC_COMMAND cmd;

    if (address == 0) {
        acErrorSet(101, "acDspLoadPrograms - address is NULL");
        return 0;
    }
    if (sizeInBytes == 0) {
        acErrorSet(103, "acDspLoadPrograms - sizeInBytes is 0");
        return 0;
    }
    address &= 0x1fffff;
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x9a;
    AC_PUT32(&cmd.cmd.parameter[2], address);
    AC_PUT32(&cmd.cmd.parameter[6], sizeInBytes);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDspInstallProgram - can't send driver command");
    return 0;
}

Bool acDspInstallOutputMixer(Uint32 address, Uint32 sizeInBytes)
{
    AC_COMMAND cmd;

    if (address == 0) {
        acErrorSet(101, "acDspLoadOutputMixer - address is NULL");
        return 0;
    }
    if (sizeInBytes == 0) {
        acErrorSet(103, "acDspLoadOutputMixer - sizeInBytes is 0");
        return 0;
    }
    address &= 0x1fffff;
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x9b;
    AC_PUT32(&cmd.cmd.parameter[2], address);
    AC_PUT32(&cmd.cmd.parameter[6], sizeInBytes);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDspInstallOutputMixer - can't send driver command");
    return 0;
}

Bool acDspSetMixerChannel(Uint32 port, Uint32 a1, Uint32 a2, Uint32 a3)
{
    AC_COMMAND cmd;

    if (port >= 64) {
        acErrorSet(102, "acDspSetMixerChannel - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x95;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = a1;
    cmd.cmd.parameter[2] = a2;
    cmd.cmd.parameter[3] = a3;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDspSetMixerChannel - can't send driver command");
    return 0;
}

Bool acDigiClose(Uint32 port)
{
    AC_COMMAND cmd;

    if (port >= 64) {
        acErrorSet(102, "acDigiClose - port is out of range");
        return 0;
    }
    acMarkPortClosed(port);
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x91;
    cmd.cmd.parameter[0] = port;
    if (!gAcCmdQueueHandler(&cmd)) {
        acErrorSet(0x12d, "acDigiClose - can't send driver command");
        return 0;
    }
    return 1;
}

Bool acDigiSetCurrentPitch(Uint32 port, Sint32 cents)
{
    AC_COMMAND cmd;
    Sint32 octave;
    Uint32 fnum;
    float f;
    float fl;

    if (port >= 64) {
        acErrorSet(102, "acDigiSetPitch - port is out of range");
        return 0;
    }
    f = (float)cents / 1200.0f;
    fl = floorf(f);
    octave = (Sint32)fl;
    f -= fl;
    fnum = (Uint32)((powf(2.0f, f) - 1.0f) * 1024.0f + 0.5f);
    if (octave < -4) {
        acErrorSet(102, "acDigiSetCurrentPitch - Warning: can't play sample rates of < 2506");
        octave = -4;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x98;
    cmd.cmd.parameter[0] = port;
    AC_PUT32(&cmd.cmd.parameter[2], fnum);
    AC_PUT32(&cmd.cmd.parameter[6], octave);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiSetCurrentPitch - can't send driver command");
    return 0;
}

Bool acDigiSetVolume(Uint32 port, Uint32 channelVolume)
{
    AC_COMMAND cmd;
    Uint32 vol;
    Uint32 v;

    if (port >= 64) {
        acErrorSet(102, "acDigiSetVolume - port is out of range");
        return 0;
    }
    if (channelVolume > 255) {
        acErrorSet(0x191,
            "acDigiSetVolume - Warning: channelVolume is out of range, has been truncated to AC_MAX_VOLUME");
        channelVolume = 255;
    }
    vol = acTranslateVolume(channelVolume);
    v = vol;
    v ^= 255;
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x96;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = v;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiSetVolume - can't send driver command");
    return 0;
}

Bool acDigiSetPan(Uint32 port, Uint32 aicaPan)
{
    AC_COMMAND cmd;

    if (port >= 64) {
        acErrorSet(102, "acDigiSetPan - port is out of range");
        return 0;
    }
    if (aicaPan > 31) {
        acErrorSet(0x191, "acDigiSetPan - Warning: aicaPan is out of range, has been truncated to AC_MAX_PAN");
        aicaPan = 31;
    }
    aicaPan &= 31;
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x97;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = aicaPan;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiSetPan - can't send driver command");
    return 0;
}

Bool acDigiRequestEvent(Uint32 port, Uint32 value)
{
    AC_COMMAND cmd;

    if (port >= 64) {
        acErrorSet(102, "acDigiRequestEvent - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x92;
    cmd.cmd.parameter[0] = port;
    AC_PUT32(&cmd.cmd.parameter[2], value);
    if (gAcCmdQueueHandler(&cmd)) {
        gAcInterruptsRequested++;
        return 1;
    }
    acErrorSet(0x131, "acDigiRequestEvent - failed to set event request");
    return 0;
}

Bool acDigiStop(Uint32 port)
{
    AC_COMMAND cmd;

    if (port >= 64) {
        acErrorSet(102, "acDigiStop - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0x94;
    cmd.cmd.parameter[0] = port;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acDigiStop - can't send driver command");
    return 0;
}

Bool acMidiOpen(Uint32 port, Uint8 gmMode, Uint32 address, Uint32 sizeInBytes,
    Uint32 a4)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiOpen - port is out of range");
        return 0;
    }
    if (gmMode != 0xff && gmMode != 0) {
        gmMode = 0;
        acErrorSet(0x191, "acMidiOpen - Warning: gmMode is out of range, set to AC_GM_OFF");
    }
    if (address == 0) {
        acErrorSet(101, "acMidiOpen - address is NULL");
        return 0;
    }
    if (sizeInBytes == 0) {
        acErrorSet(103, "acMidiOpen - sizeInBytes is 0");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xa1;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = gmMode;
    AC_PUT32(&cmd.cmd.parameter[2], address);
    AC_PUT32(&cmd.cmd.parameter[6], sizeInBytes);
    AC_PUT32(&cmd.cmd.parameter[10], a4);
    if (gAcCmdQueueHandler(&cmd)) {
        acMarkPortOpen(port + 16);
        return 1;
    }
    acErrorSet(0x12d, "acMidiOpen - can't send driver command");
    return 0;
}

extern Uint32 acg_volumeTableEnabled;

Bool acMidiSetTonebank(Uint8 toneBank, Uint32 bankType, Uint32 address, Uint32 sizeInBytes,
    Uint32 a4)
{
    AC_COMMAND cmd;

    if (toneBank > 15) {
        acErrorSet(102, "acMidiSetTonebank - toneBank is out of range");
        return 0;
    }
    if (bankType != 2 && bankType != 1) {
        acErrorSet(102, "acMidiSetTonebank - bankType is out of range");
        return 0;
    }
    if (address == 0) {
        acErrorSet(101, "acMidiSetTonebank - address is NULL");
        return 0;
    }
    if (sizeInBytes == 0) {
        acErrorSet(103, "acMidiSetTonebank - sizeInBytes is 0");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xa0;
    cmd.cmd.parameter[0] = toneBank;
    cmd.cmd.parameter[1] = bankType;
    AC_PUT32(&cmd.cmd.parameter[2], address);
    AC_PUT32(&cmd.cmd.parameter[6], sizeInBytes);
    AC_PUT32(&cmd.cmd.parameter[10], a4);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acMidiSetTonebank - can't send driver command");
    return 0;
}

Bool acMidiClose(Uint32 port)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiClose - port is out of range");
        return 0;
    }
    acMarkPortClosed(port + 16);
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xa2;
    cmd.cmd.parameter[0] = port;
    if (!gAcCmdQueueHandler(&cmd)) {
        acErrorSet(0x12d, "acMidiClose - can't send driver command");
        return 0;
    }
    return 1;
}

Bool acMidiPlay(Uint32 port, Uint32 startOffset, Sint16 aicaLoopFlag)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiPlay - port is out of range");
        return 0;
    }
    if (aicaLoopFlag != 0xff && aicaLoopFlag != 0) {
        acErrorSet(0x191, "acMidiPlay - Warning: aicaLoopFlag is out of range, set to AC_LOOP_OFF");
        aicaLoopFlag = 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xa6;
    cmd.cmd.parameter[0] = port;
    AC_PUT32(&cmd.cmd.parameter[2], startOffset);
    AC_PUT32(&cmd.cmd.parameter[6], aicaLoopFlag);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acMidiPlay - can't send driver command");
    return 0;
}

Bool acMidiStop(Uint32 port)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiStop - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xa7;
    cmd.cmd.parameter[0] = port;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acMidiStop - can't send driver command");
    return 0;
}

Bool acMidiRequestEvent(Uint32 port, Uint32 value)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiRequestEvent - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xa5;
    cmd.cmd.parameter[0] = port;
    AC_PUT32(&cmd.cmd.parameter[2], value);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acMidiRequestEvent - can't send driver command");
    return 0;
}

Bool acMidiPause(Uint32 port)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiPause - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xa3;
    cmd.cmd.parameter[0] = port;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acMidiPause - can't send driver command");
    return 0;
}

Bool acMidiResume(Uint32 port)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiResume - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xa4;
    cmd.cmd.parameter[0] = port;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acMidiResume - can't send driver command");
    return 0;
}

Bool acMidiSetVolume(Uint32 port, Uint32 portMasterVolume)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiSetVolume - port is out of range");
        return 0;
    }
    if (portMasterVolume > 127) {
        acErrorSet(0x191, "acMidiSetVolume - Warning: portMasterVolume is out of range, set to AC_MAX_MIDI_VOLUME");
        portMasterVolume = 127;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xa8;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = portMasterVolume << 1;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acMidiSetVolume - can't send driver command");
    return 0;
}

Bool acMidiReset(Uint32 port)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiReset - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xa9;
    cmd.cmd.parameter[0] = port;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acMidiReset - can't send driver command");
    return 0;
}

Bool acMidiSetTempo(Uint32 port, Uint32 tempo)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiSetTempo - port is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xab;
    cmd.cmd.parameter[0] = port;
    AC_PUT32(&cmd.cmd.parameter[2], tempo);
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acMidiSetTempo - can't send driver command");
    return 0;
}

Bool acMidiSendMessage(Uint32 port, Uint32 channel, Uint32 message, Uint32 value1,
    Uint32 value2)
{
    AC_COMMAND cmd;

    if (port > 15) {
        acErrorSet(102, "acMidiSetTempo - port is out of range");
        return 0;
    }
    if (channel < 1 || channel > 16) {
        acErrorSet(102, "acMidiSendMessage - channel is out of range");
        return 0;
    }
    if (value1 > 127) {
        acErrorSet(102, "acMidiSendMessage - value1 is out of range");
        return 0;
    }
    if (value2 > 127) {
        acErrorSet(102, "acMidiSendMessage - value2 is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 0xaa;
    cmd.cmd.parameter[0] = port;
    cmd.cmd.parameter[1] = channel - 1;
    cmd.cmd.parameter[2] = message;
    cmd.cmd.parameter[3] = value1;
    cmd.cmd.parameter[4] = value2;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acMidiSendMessage - can't send driver command");
    return 0;
}

Bool acCdSetVolume(Uint32 left, Uint32 right)
{
    AC_COMMAND cmd;

    if (left > 127 || left < 0) {
        acErrorSet(102, "acCdSetVolume - volume is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 53;
    cmd.cmd.parameter[0] = left;
    cmd.cmd.parameter[1] = right;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acCdSetVolume - can't send driver command");
    return 0;
}

Bool acCdSetPan(Uint32 left, Uint32 right)
{
    AC_COMMAND cmd;

    if (left > 127 || right > 127) {
        acErrorSet(102, "acCdSetPan - pan is out of range");
        return 0;
    }
    AC_CLEAR(&cmd);
    cmd.cmd.number = 54;
    cmd.cmd.parameter[0] = left;
    cmd.cmd.parameter[1] = right;
    if (gAcCmdQueueHandler(&cmd)) {
        return 1;
    }
    acErrorSet(0x12d, "acCdSetPan - can't send driver command");
    return 0;
}

Bool acCdInit(void)
{
    AC_COMMAND cmd;

    AC_CLEAR(&cmd);
    cmd.cmd.number = 62;
    if (!gAcCmdQueueHandler(&cmd)) {
        acErrorSet(0x12d, "acCdInit - can't send driver command");
        return 0;
    }
    if (!acCdSetVolume(127, 127)) {
        acErrorSet(0x12d, "acCdInit - can't set volume");
        return 0;
    }
    if (!acCdSetPan(0, 127)) {
        acErrorSet(0x12d, "acCdInit - can't set pan");
        return 0;
    }
    return 1;
}

void acSetVolumeTableEnabled(Uint32 mode)
{
    acg_volumeTableEnabled = mode & 1;
}
