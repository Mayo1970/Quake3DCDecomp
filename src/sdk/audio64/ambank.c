/* Audio64 amBank: asset bank queries and loading; a bank starts with a count word, then 44-byte asset records. */
typedef long Sint32;
typedef unsigned long Uint32;
typedef unsigned char Uint8;
typedef Sint32 Bool;
#define NULL 0
#define TRUE 1
#define FALSE 0
typedef unsigned long size_t;
extern void *memset(void *d, int c, size_t n);

typedef struct {
    Uint32 type;
    Uint32 offset;
    Uint32 size;
    Uint32 parameters[8];
} AM_BANK_ASSET;

extern void amErrorSet(Sint32 code, const char *msg);
extern Bool acG2ReadLong(Uint32 *address, Uint32 *value);
extern Bool acG2Read(void *target, void *source, Uint32 sizeInBytes);
extern Bool acG2Write(void *target, void *source, Uint32 sizeInBytes);
extern Bool acSystemIsSoundMemory(void *address);
extern Bool a64FileGetSize(char *fileName, Uint32 *size);
extern Bool a64FileLoad(char *fileName, void *buffer, Uint32 size);

static Bool amBankAssetNumberIsValid(void *theBank, Uint32 assetNumber);

Bool amBankAssetTypeIs(void *theBank, Uint32 assetNumber, Uint32 assetType)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 type = 0;

    if (theBank == NULL) {
        amErrorSet(101, "amBankAssetTypeIs - theBank is NULL");
        return FALSE;
    }
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankAssetTypeIs - Bank does not contain this many assets");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].type, &type);
    if (type == assetType) {
        return TRUE;
    }
    return FALSE;
}

Bool amBankTransfer(void *target, void *source, Uint32 size)
{
    if (target == NULL || source == NULL) {
        amErrorSet(101, "amBankTransfer - target or source is NULL");
        return FALSE;
    }
    if ((Uint32)target & 31) {
        amErrorSet(501, "amBankTransfer - target is not a 32 byte aligned address");
        return FALSE;
    }
    if ((Uint32)source & 31) {
        amErrorSet(501, "amBankTransfer - source is not a 32 byte aligned address");
        return FALSE;
    }
    if (!acSystemIsSoundMemory(target)) {
        amErrorSet(516, "amBankTransfer - target buffer must be in sound memory");
        return FALSE;
    }
    acG2Write(target, source, size);
    return TRUE;
}

Bool amBankGetSize(char *fileName, Uint32 *bankSize)
{
    Uint32 size = 0;

    if (fileName == NULL || bankSize == NULL) {
        if (bankSize != NULL) {
            *bankSize = 0;
        }
        amErrorSet(101, "amBankGetSize - bankSize or filename is NULL");
        return FALSE;
    }
    *bankSize = 0;
    if (!a64FileGetSize(fileName, &size)) {
        return FALSE;
    }
    *bankSize = size;
    return TRUE;
}

Bool amBankLoad(char *fileName, void *sh4Buffer, Uint32 size)
{
    if (fileName == NULL || sh4Buffer == NULL) {
        amErrorSet(101, "amBankLoad - sh4buffer or filename is NULL");
        return FALSE;
    }
    if ((Uint32)sh4Buffer & 31) {
        amErrorSet(501, "amBankLoad - sh4buffer is not a 32 byte aligned address");
        return FALSE;
    }
    if (acSystemIsSoundMemory(sh4Buffer) == TRUE) {
        amErrorSet(517, "amBankLoad - can't read an asset into aica memory using gdfs");
        return FALSE;
    }
    if (!a64FileLoad(fileName, sh4Buffer, size)) {
        return FALSE;
    }
    return TRUE;
}


/* The next three functions share the strings of amBankFetchMidiPpqn. The bank header gives the field of each. */
Bool amBankFetchMidiUspqn(void *theBank, Uint32 assetNumber, Uint32 *uspqn)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || uspqn == NULL) {
        amErrorSet(101, "amBankFetchMidiPpqn - Null pointer passed as argument");
        return FALSE;
    }
    *uspqn = 0;
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchMidiPpqn - Bank does not contain this many assets");
        return FALSE;
    }
    if (!amBankAssetTypeIs(theBank, assetNumber, 2)) {
        amErrorSet(602, "amBankFetchMidiPpqn - not a midi type asset");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].parameters[5], &value);
    *uspqn = value;
    return TRUE;
}

Bool amBankFetchMidiLoop(void *theBank, Uint32 assetNumber, Uint32 *loop)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || loop == NULL) {
        amErrorSet(101, "amBankFetchMidiPpqn - Null pointer passed as argument");
        return FALSE;
    }
    *loop = 0;
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchMidiPpqn - Bank does not contain this many assets");
        return FALSE;
    }
    if (!amBankAssetTypeIs(theBank, assetNumber, 2)) {
        amErrorSet(602, "amBankFetchMidiPpqn - not a midi type asset");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].parameters[3], &value);
    *loop = value;
    return TRUE;
}

Bool amBankFetchMidiPpqn(void *theBank, Uint32 assetNumber, Uint32 *ppqn)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || ppqn == NULL) {
        amErrorSet(101, "amBankFetchMidiPpqn - Null pointer passed as argument");
        return FALSE;
    }
    *ppqn = 0;
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchMidiPpqn - Bank does not contain this many assets");
        return FALSE;
    }
    if (!amBankAssetTypeIs(theBank, assetNumber, 2)) {
        amErrorSet(602, "amBankFetchMidiPpqn - not a midi type asset");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].parameters[0], &value);
    *ppqn = value;
    return TRUE;
}

Bool amBankFetchMidiVolume(void *theBank, Uint32 assetNumber, Uint32 *masterVolume)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || masterVolume == NULL) {
        amErrorSet(101, "amBankFetchMidiVolume - theBank or masterVolume is NULL");
        return FALSE;
    }
    *masterVolume = 0;
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchMidiVolume - assetNumber out of range");
        return FALSE;
    }
    if (!amBankAssetTypeIs(theBank, assetNumber, 2)) {
        amErrorSet(602, "amBankFetchMidiVolume - not a midi type asset");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].parameters[1], &value);
    *masterVolume = value;
    return TRUE;
}

Bool amBankFetchMidiGmModeFlag(void *theBank, Uint32 assetNumber, Uint32 *gmModeFlag)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || gmModeFlag == NULL) {
        amErrorSet(101, "amBankFetchMidiGmModeFlag - theBank is NULL");
        return FALSE;
    }
    *gmModeFlag = 0;
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchMidiGmModeFlag - assetNumber out of range");
        return FALSE;
    }
    if (!amBankAssetTypeIs(theBank, assetNumber, 2)) {
        amErrorSet(602, "amBankFetchMidiGmModeFlag - not a MIDI type asset");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].parameters[2], &value);
    *gmModeFlag = value;
    return TRUE;
}

Bool amBankFetchAssetParameters(void *theBank, Uint32 assetNumber, AM_BANK_ASSET *parameters)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);

    if (theBank == NULL || parameters == NULL) {
        amErrorSet(101, "amBankFetchAssetParameters - theBank or parameters is NULL");
        return FALSE;
    }
    memset(parameters, 0, sizeof(AM_BANK_ASSET));
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchAssetParameters - assetNumber out of range");
        return FALSE;
    }
    acG2Read(parameters, &assets[assetNumber], sizeof(AM_BANK_ASSET));
    return TRUE;
}

Bool amBankFetchWaveLoopFlag(void *theBank, Uint32 assetNumber, Uint32 *loopFlag)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || loopFlag == NULL) {
        amErrorSet(101, "amBankFetchWaveLoopFlag - theBank or loopFlag is NULL");
        return FALSE;
    }
    *loopFlag = 0;
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchWaveLoopFlag - assetNumber out of range");
        return FALSE;
    }
    if (!amBankAssetTypeIs(theBank, assetNumber, 1)) {
        amErrorSet(603, "amBankFetchWaveLoopFlag - not a WAVE type asset");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].parameters[1], &value);
    *loopFlag = value;
    return TRUE;
}

Bool amBankFetchWaveRandomPitch(void *theBank, Uint32 assetNumber, Uint32 *randomPitchAmount)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || randomPitchAmount == NULL) {
        amErrorSet(101, "amBankFetchWaveRandomPitch - theBank or randomPitchAmount is NULL");
        return FALSE;
    }
    *randomPitchAmount = 0;
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchWaveRandomPitch - assetNumber out of range");
        return FALSE;
    }
    if (!amBankAssetTypeIs(theBank, assetNumber, 1)) {
        amErrorSet(603, "amBankFetchWaveRandomPitch - not a WAVE type asset");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].parameters[3], &value);
    *randomPitchAmount = value;
    return TRUE;
}

Bool amBankFetchWaveSampleRate(void *theBank, Uint32 assetNumber, Uint32 *sampleRate)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || sampleRate == NULL) {
        amErrorSet(101, "amBankFetchWaveSampleRate - theBank or sampleRate is NULL");
        return FALSE;
    }
    *sampleRate = 0;
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchWaveSampleRate - assetNumber out of range");
        return FALSE;
    }
    if (!amBankAssetTypeIs(theBank, assetNumber, 1)) {
        amErrorSet(603, "amBankFetchWaveSampleRate - not a WAVE type asset");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].parameters[0], &value);
    *sampleRate = value;
    return TRUE;
}

Bool amBankFetchWaveBitDepth(void *theBank, Uint32 assetNumber, Uint32 *bitDepth)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || bitDepth == NULL) {
        amErrorSet(101, "amBankFetchWaveBitDepth - theBank or bitDepth is NULL");
        return FALSE;
    }
    *bitDepth = 0;
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchWaveBitDepth - assetNumber out of range");
        return FALSE;
    }
    if (!amBankAssetTypeIs(theBank, assetNumber, 1)) {
        amErrorSet(603, "amBankFetchWaveBitDepth - not a WAVE type asset");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].parameters[2], &value);
    *bitDepth = value;
    return TRUE;
}

Bool amBankFetchUnknownParameters(void *theBank, Uint32 assetNumber, Uint32 parameterNumber, Uint32 *parameterValue)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || parameterValue == NULL) {
        amErrorSet(101, "amBankFetchUnknownParameters - theBank or parameterValue is NULL");
        return FALSE;
    }
    *parameterValue = 0;
    if (parameterNumber >= 8) {
        amErrorSet(102, "amBankFetchUnknownParameters - parameterNumber out of range");
        return FALSE;
    }
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchUnknownParameters - assetNumber out of range");
        return FALSE;
    }
    if (!amBankAssetTypeIs(theBank, assetNumber, 6)) {
        amErrorSet(604, "amBankFetchUnknownParameters - not a UNKNOWN type asset");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].parameters[parameterNumber], &value);
    *parameterValue = value;
    return TRUE;
}

Bool amBankFetchAsset(void *theBank, AM_BANK_ASSET *parameters, Uint32 assetNumber, Uint8 **theAsset, Uint32 *assetSize)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    AM_BANK_ASSET *asset;
    Uint32 size = 0;
    Uint32 offset = 0;

    if (theBank == NULL || parameters == NULL || assetSize == NULL || theAsset == NULL) {
        amErrorSet(101, "amBankFetchAsset - theBank, parameterValue, *theAsset or assetSize is NULL");
        return FALSE;
    }
    *assetSize = 0;
    *theAsset = NULL;
    memset(parameters, 0, sizeof(AM_BANK_ASSET));
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankFetchAsset - assetNumber out of range");
        return FALSE;
    }
    asset = &assets[assetNumber];
    acG2ReadLong(&asset->size, &size);
    *assetSize = size;
    acG2Read(parameters, asset, sizeof(AM_BANK_ASSET));
    acG2ReadLong(&asset->offset, &offset);
    *theAsset = (Uint8 *)theBank + offset;
    return TRUE;
}

Bool amBankGetAssetSize(void *theBank, Uint32 assetNumber, Uint32 *assetSize)
{
    AM_BANK_ASSET *assets = (AM_BANK_ASSET *)((Uint32)theBank + 4);
    Uint32 value = 0;

    if (theBank == NULL || assetSize == NULL) {
        amErrorSet(101, "amBankGetAssetSize - theBank or assetSize is NULL");
        return FALSE;
    }
    *assetSize = 0;
    if (!amBankAssetNumberIsValid(theBank, assetNumber)) {
        amErrorSet(601, "amBankGetAssetSize - assetNumber out of range");
        return FALSE;
    }
    acG2ReadLong(&assets[assetNumber].size, &value);
    *assetSize = value;
    return TRUE;
}

Bool amBankGetNumberOfAssets(void *theBank, Uint32 *numberOfAssets)
{
    Uint32 value = 0;

    if (numberOfAssets == NULL) {
        amErrorSet(101, "amBankGetNumberOfAssets - numberOfAssets is NULL");
        return FALSE;
    }
    *numberOfAssets = 0;
    if (theBank == NULL) {
        amErrorSet(101, "amBankGetNumberOfAssets - theBank is NULL");
        return FALSE;
    }
    acG2ReadLong((Uint32 *)theBank, &value);
    *numberOfAssets = value;
    return TRUE;
}

Bool amBankGetHeaderSize(void *theBank, Uint32 *headerSize)
{
    Uint32 numberOfAssets = 0;

    if (headerSize == NULL) {
        amErrorSet(101, "amBankGetHeaderSize - headerSize is NULL");
        return FALSE;
    }
    *headerSize = 0;
    if (theBank == NULL) {
        amErrorSet(101, "amBankGetHeaderSize - theBank is NULL");
        return FALSE;
    }
    if (!amBankGetNumberOfAssets(theBank, &numberOfAssets)) {
        return FALSE;
    }
    *headerSize = numberOfAssets * sizeof(AM_BANK_ASSET) + 4;
    return TRUE;
}

static Bool amBankAssetNumberIsValid(void *theBank, Uint32 assetNumber)
{
    Uint32 numberOfAssets = 0;

    acG2ReadLong((Uint32 *)theBank, &numberOfAssets);
    if (assetNumber < numberOfAssets) {
        return TRUE;
    }
    return FALSE;
}
