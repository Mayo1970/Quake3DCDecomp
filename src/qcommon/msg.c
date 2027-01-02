/* msg.c; the DC build packs bits without compression, byte-aligns strings and raw data, and uses fixed
   change vectors. */
#define NULL 0
#define ERR_FATAL 0
#define ERR_DROP 1
#define MAX_STRING_CHARS 1024
#define MAX_GENTITIES 1024
#define GENTITYNUM_BITS 10
#define CHANGE_VECTOR_BYTES 8
#define MAX_CHANGE_VECTORS 1024
#define FLOAT_INT_BITS 13
#define FLOAT_INT_BIAS (1 << (FLOAT_INT_BITS - 1))

typedef enum {qfalse, qtrue} qboolean;
typedef unsigned char byte;

typedef struct cvar_s {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    qboolean modified;
    int modificationCount;
    float value;
    int integer;
    struct cvar_s *next;
} cvar_t;

typedef struct {
    qboolean allowoverflow;
    qboolean overflowed;
    byte *data;
    int maxsize;
    int cursize;
    int readcount;
    int bit;
} msg_t;

typedef struct usercmd_s {
    int serverTime;
    byte buttons;
    byte weapon;
    int angles[3];
    signed char forwardmove, rightmove, upmove;
} usercmd_t;

typedef struct entityState_s {
    int number;
    int fields[50];
} entityState_t;

typedef struct playerState_s {
    int fields[46];
    int stats[16];
    int persistant[16];
    int powerups[16];
    int ammo[16];
    int pad[1];
} playerState_t;

typedef struct {
    char *name;
    int offset;
    int bits;
} netField_t;

typedef struct {
    int count;
    byte vector[CHANGE_VECTOR_BYTES];
} changeVector_t;

void *memset(void *s, int c, unsigned long n);
unsigned long strlen(const char *s);
void Com_Memcpy(void *dest, const void *src, int count);
void Q_strncpyz(char *dest, const char *src, int destsize);
void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
void DC_AssertFailed(const char *file, int line);

extern cvar_t *cl_shownet;

int overflows;

void MSG_Init(msg_t *buf, byte *data, int length)
{
    memset(buf, 0, sizeof(*buf));
    buf->data = data;
    buf->maxsize = length;
}

void MSG_InitFilled(msg_t *buf, byte *data, int length)
{
    memset(buf, 0, sizeof(*buf));
    buf->data = data;
    buf->maxsize = length;
    buf->cursize = length;
}

void MSG_Clear(msg_t *buf)
{
    buf->cursize = 0;
    buf->overflowed = qfalse;
    buf->bit = 0;
}

void MSG_BeginReading(msg_t *msg)
{
    msg->readcount = 0;
    msg->bit = 0;
}

void MSG_ReadAlign(msg_t *msg)
{
    if (msg->bit) {
        msg->bit = 0;
        msg->readcount++;
    }
}

void *MSG_GetSpace(msg_t *buf, int length)
{
    void *data;

    if (buf->bit) {
        buf->bit = 0;
        buf->cursize++;
    }
    if (buf->cursize + length > buf->maxsize) {
        if (!buf->allowoverflow) {
            Com_Error(ERR_FATAL, "MSG_GetSpace: overflow without allowoverflow set");
        }
        if (length > buf->maxsize) {
            Com_Error(ERR_FATAL, "MSG_GetSpace: %i is > full buffer size", length);
        }
        Com_DPrintf("MSG_GetSpace: overflow\n");
        MSG_Clear(buf);
        buf->overflowed = qtrue;
    }
    data = buf->data + buf->cursize;
    buf->cursize += length;
    return data;
}

void MSG_WriteData(msg_t *buf, const void *data, int length)
{
    Com_Memcpy(MSG_GetSpace(buf, length), data, length);
}

void MSG_WriteBits(msg_t *msg, int value, int bits)
{
    int put;
    int fraction;

    if (msg->maxsize - msg->cursize < 4) {
        msg->overflowed = qtrue;
        return;
    }
    if (bits == 0 || bits < -31 || bits > 32) {
        Com_Error(ERR_DROP, "MSG_WriteBits: bad bits %i", bits);
    }
    if (bits != 32) {
        if (bits > 0) {
            if (value > (1 << bits) - 1 || value < 0) {
                overflows++;
            }
        } else {
            int r;

            r = 1 << (bits - 1);
            if (value > r - 1 || value < -r) {
                overflows++;
            }
        }
    }
    if (bits < 0) {
        bits = -bits;
    }
    while (bits) {
        if (msg->bit == 0) {
            msg->data[msg->cursize] = 0;
            msg->cursize++;
        }
        put = 8 - msg->bit;
        if (put > bits) {
            put = bits;
        }
        fraction = value & ((1 << put) - 1);
        msg->data[msg->cursize - 1] |= fraction << msg->bit;
        bits -= put;
        value >>= put;
        msg->bit = (msg->bit + put) & 7;
    }
}

int MSG_ReadBits(msg_t *msg, int bits)
{
    int value;
    int get;
    qboolean sgn;
    int nbits;
    int fraction;

    value = 0;
    nbits = 0;
    if (bits < 0) {
        bits = -bits;
        sgn = qtrue;
    } else {
        sgn = qfalse;
    }
    while (nbits < bits) {
        if (msg->bit == 0) {
            msg->readcount++;
        }
        get = 8 - msg->bit;
        if (get > bits - nbits) {
            get = bits - nbits;
        }
        fraction = msg->data[msg->readcount - 1];
        fraction >>= msg->bit;
        fraction &= (1 << get) - 1;
        value |= fraction << nbits;
        nbits += get;
        msg->bit = (msg->bit + get) & 7;
    }
    if (sgn) {
        if (value & (1 << (bits - 1))) {
            value |= -1 ^ ((1 << bits) - 1);
        }
    }
    return value;
}

void MSG_WriteChar(msg_t *sb, int c)
{
    MSG_WriteBits(sb, c, 8);
}

void MSG_WriteByte(msg_t *sb, int c)
{
    MSG_WriteBits(sb, c, 8);
}

void MSG_WriteShort(msg_t *sb, int c)
{
    MSG_WriteBits(sb, c, 16);
}

void MSG_WriteLong(msg_t *sb, int c)
{
    MSG_WriteBits(sb, c, 32);
}

void MSG_WriteFloat(msg_t *sb, float f)
{
    union {
        float f;
        int l;
    } dat;

    dat.f = f;
    MSG_WriteBits(sb, dat.l, 32);
}

void MSG_WriteString(msg_t *sb, const char *s)
{
    if (!s) {
        MSG_WriteData(sb, "", 1);
    } else {
        int l, i;
        char string[MAX_STRING_CHARS];

        l = strlen(s);
        if (l >= MAX_STRING_CHARS) {
            Com_DPrintf("MSG_WriteString: MAX_STRING_CHARS");
            MSG_WriteData(sb, "", 1);
            return;
        }
        Q_strncpyz(string, s, sizeof(string));
        for (i = 0; i < l; i++) {
            if (((byte *)string)[i] > 127) {
                string[i] = '.';
            }
        }
        MSG_WriteData(sb, string, l + 1);
    }
}

void MSG_WriteAngle(msg_t *sb, float f)
{
    MSG_WriteByte(sb, (int)(f * 256 / 360) & 255);
}

void MSG_WriteAngle16(msg_t *sb, float f)
{
    MSG_WriteShort(sb, (int)(f * 65536 / 360) & 65535);
}

int MSG_ReadChar(msg_t *msg)
{
    int c;

    if (msg->readcount + 1 > msg->cursize) {
        c = -1;
    } else {
        c = (signed char)MSG_ReadBits(msg, 8);
    }
    return c;
}

int MSG_ReadByte(msg_t *msg)
{
    int c;

    if (msg->readcount + 1 > msg->cursize) {
        c = -1;
    } else {
        c = (unsigned char)MSG_ReadBits(msg, 8);
    }
    return c;
}

int MSG_ReadShort(msg_t *msg)
{
    int c;

    if (msg->readcount + 2 > msg->cursize) {
        c = -1;
    } else {
        c = (short)MSG_ReadBits(msg, 16);
    }
    return c;
}

int MSG_ReadLong(msg_t *msg)
{
    int c;

    if (msg->readcount + 4 > msg->cursize) {
        c = -1;
    } else {
        c = MSG_ReadBits(msg, 32);
    }
    return c;
}

float MSG_ReadFloat(msg_t *msg)
{
    union {
        float f;
        int l;
    } dat;

    if (msg->readcount + 4 > msg->cursize) {
        dat.f = -1;
    } else {
        dat.l = MSG_ReadBits(msg, 32);
    }
    return dat.f;
}

char *MSG_ReadString(msg_t *msg)
{
    static char string[MAX_STRING_CHARS];
    int l;
    int c;

    MSG_ReadAlign(msg);
    l = 0;
    do {
        c = MSG_ReadByte(msg);
        if (c == -1 || c == 0) {
            break;
        }
        if (c == '%') {
            c = '.';
        }
        string[l] = c;
        l++;
    } while ((unsigned)l < sizeof(string) - 1);
    string[l] = 0;
    return string;
}

char *MSG_ReadStringLine(msg_t *msg)
{
    static char string[MAX_STRING_CHARS];
    int l;
    int c;

    MSG_ReadAlign(msg);
    l = 0;
    do {
        c = MSG_ReadByte(msg);
        if (c == -1 || c == 0 || c == '\n') {
            break;
        }
        if (c == '%') {
            c = '.';
        }
        string[l] = c;
        l++;
    } while ((unsigned)l < sizeof(string) - 1);
    string[l] = 0;
    return string;
}

float MSG_ReadAngle16(msg_t *msg)
{
    return MSG_ReadShort(msg) * (360.0f / 65536);
}

void MSG_ReadData(msg_t *msg, void *data, int len)
{
    int i;

    MSG_ReadAlign(msg);
    for (i = 0; i < len; i++) {
        ((byte *)data)[i] = MSG_ReadByte(msg);
    }
}

void MSG_WriteDelta(msg_t *msg, int oldV, int newV, int bits)
{
    if (oldV == newV) {
        MSG_WriteBits(msg, 0, 1);
        return;
    }
    MSG_WriteBits(msg, 1, 1);
    MSG_WriteBits(msg, newV, bits);
}

int MSG_ReadDelta(msg_t *msg, int oldV, int bits)
{
    if (MSG_ReadBits(msg, 1)) {
        return MSG_ReadBits(msg, bits);
    }
    return oldV;
}

void MSG_WriteDeltaFloat(msg_t *msg, float oldV, float newV)
{
    if (oldV == newV) {
        MSG_WriteBits(msg, 0, 1);
        return;
    }
    MSG_WriteBits(msg, 1, 1);
    MSG_WriteBits(msg, *(int *)&newV, 32);
}

float MSG_ReadDeltaFloat(msg_t *msg, float oldV)
{
    if (MSG_ReadBits(msg, 1)) {
        float newV;

        *(int *)&newV = MSG_ReadBits(msg, 32);
        return newV;
    }
    return oldV;
}

void MSG_WriteDeltaUsercmd(msg_t *msg, usercmd_t *from, usercmd_t *to)
{
    if (to->serverTime - from->serverTime < 256) {
        MSG_WriteBits(msg, 1, 1);
        MSG_WriteBits(msg, to->serverTime - from->serverTime, 8);
    } else {
        MSG_WriteBits(msg, 0, 1);
        MSG_WriteBits(msg, to->serverTime, 32);
    }
    MSG_WriteDelta(msg, from->angles[0], to->angles[0], 16);
    MSG_WriteDelta(msg, from->angles[1], to->angles[1], 16);
    MSG_WriteDelta(msg, from->angles[2], to->angles[2], 16);
    MSG_WriteDelta(msg, from->forwardmove, to->forwardmove, 8);
    MSG_WriteDelta(msg, from->rightmove, to->rightmove, 8);
    MSG_WriteDelta(msg, from->upmove, to->upmove, 8);
    MSG_WriteDelta(msg, from->buttons, to->buttons, 8);
    MSG_WriteDelta(msg, from->weapon, to->weapon, 8);
}

void MSG_ReadDeltaUsercmd(msg_t *msg, usercmd_t *from, usercmd_t *to)
{
    if (MSG_ReadBits(msg, 1)) {
        to->serverTime = from->serverTime + MSG_ReadBits(msg, 8);
    } else {
        to->serverTime = MSG_ReadBits(msg, 32);
    }
    to->angles[0] = MSG_ReadDelta(msg, from->angles[0], 16);
    to->angles[1] = MSG_ReadDelta(msg, from->angles[1], 16);
    to->angles[2] = MSG_ReadDelta(msg, from->angles[2], 16);
    to->forwardmove = MSG_ReadDelta(msg, from->forwardmove, 8);
    to->rightmove = MSG_ReadDelta(msg, from->rightmove, 8);
    to->upmove = MSG_ReadDelta(msg, from->upmove, 8);
    to->buttons = MSG_ReadDelta(msg, from->buttons, 8);
    to->weapon = MSG_ReadDelta(msg, from->weapon, 8);
}

int numChangeVectors = 31;
changeVector_t changeVectors[MAX_CHANGE_VECTORS] = {
    { 0, { 0x60, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0x60, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0xe1, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00 } },
    { 0, { 0x60, 0x80, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00 } },
    { 0, { 0xe0, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0xe0, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00 } },
    { 0, { 0x40, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0x20, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0x60, 0x80, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00 } },
    { 0, { 0xed, 0x07, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00 } },
    { 0, { 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0xed, 0x07, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00 } },
    { 0, { 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0xe0, 0xc0, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00 } },
    { 0, { 0x60, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00 } },
    { 0, { 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0xe1, 0x00, 0x00, 0x00, 0x04, 0x20, 0x00, 0x00 } },
    { 0, { 0xe1, 0x00, 0xc0, 0x01, 0x20, 0x20, 0x00, 0x00 } },
    { 0, { 0xe0, 0xc0, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00 } },
    { 0, { 0x60, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0x40, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0x60, 0xc0, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00 } },
    { 0, { 0x60, 0xc0, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00 } },
    { 0, { 0x60, 0x80, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00 } },
    { 0, { 0x60, 0x80, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00 } },
    { 0, { 0xe0, 0x80, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00 } },
    { 0, { 0x20, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { 0, { 0x60, 0x80, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00 } },
    { 0, { 0xe0, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
};

int c_compressed;
int c_uncompressed;

int MSG_FindChangeVector(byte *vector)
{
    int i;

    for (i = 0; i < numChangeVectors; i++) {
        int *cv = (int *)changeVectors[i].vector;

        if (((int *)vector)[0] == cv[0] && ((int *)vector)[1] == cv[1]) {
            changeVectors[i].count++;
            return i;
        }
    }
    return -1;
}

void MSG_ReportChangeVectors_f(void)
{
    Com_DPrintf("FIND_NEW_CHANGE_VECTORS not defined.\n");
    Com_DPrintf("%i%% of vectors compressed\n", c_compressed * 100 / (c_compressed + c_uncompressed));
}

netField_t entityStateFields[] = {
    { "eType", 4, 8 },
    { "eFlags", 8, 16 },
    { "pos.trType", 12, 8 },
    { "pos.trTime", 16, 32 },
    { "pos.trDuration", 20, 32 },
    { "pos.trBase[0]", 24, 0 },
    { "pos.trBase[1]", 28, 0 },
    { "pos.trBase[2]", 32, 0 },
    { "pos.trDelta[0]", 36, 0 },
    { "pos.trDelta[1]", 40, 0 },
    { "pos.trDelta[2]", 44, 0 },
    { "apos.trType", 48, 8 },
    { "apos.trTime", 52, 32 },
    { "apos.trDuration", 56, 32 },
    { "apos.trBase[0]", 60, 0 },
    { "apos.trBase[1]", 64, 0 },
    { "apos.trBase[2]", 68, 0 },
    { "apos.trDelta[0]", 72, 0 },
    { "apos.trDelta[1]", 76, 0 },
    { "apos.trDelta[2]", 80, 0 },
    { "time", 84, 32 },
    { "time2", 88, 32 },
    { "origin[0]", 92, 0 },
    { "origin[1]", 96, 0 },
    { "origin[2]", 100, 0 },
    { "origin2[0]", 104, 0 },
    { "origin2[1]", 108, 0 },
    { "origin2[2]", 112, 0 },
    { "angles[0]", 116, 0 },
    { "angles[1]", 120, 0 },
    { "angles[2]", 124, 0 },
    { "angles2[0]", 128, 0 },
    { "angles2[1]", 132, 0 },
    { "angles2[2]", 136, 0 },
    { "otherEntityNum", 140, 10 },
    { "otherEntityNum2", 144, 10 },
    { "groundEntityNum", 148, 10 },
    { "loopSound", 156, 8 },
    { "constantLight", 152, 32 },
    { "modelindex", 160, 8 },
    { "modelindex2", 164, 8 },
    { "frame", 172, 16 },
    { "clientNum", 168, 8 },
    { "solid", 176, 24 },
    { "event", 180, 10 },
    { "eventParm", 184, 8 },
    { "powerups", 188, 16 },
    { "weapon", 192, 8 },
    { "legsAnim", 196, 8 },
    { "torsoAnim", 200, 8 },
};

void MSG_WriteDeltaEntity(msg_t *msg, entityState_t *from, entityState_t *to, qboolean force)
{
    int i;
    int numFields;
    netField_t *field;
    int trunc;
    float fullFloat;
    int *fromF, *toF;
    byte changeVector[CHANGE_VECTOR_BYTES];
    int vec;
    int c;

    numFields = sizeof(entityStateFields) / sizeof(entityStateFields[0]);
    if (!(numFields + 1 == sizeof(*from) / 4)) {
        DC_AssertFailed("qcommon/msg.c", 700);
    }
    /* c is never read, as in upstream. SHC drops the assignment, but removing it changes SHC's register choice. */
    c = msg->cursize;
    if (to == NULL) {
        if (from == NULL) {
            return;
        }
        MSG_WriteBits(msg, from->number, GENTITYNUM_BITS);
        MSG_WriteBits(msg, 1, 1);
        return;
    }
    if (to->number < 0 || to->number >= MAX_GENTITIES) {
        Com_Error(ERR_FATAL, "MSG_WriteDeltaEntity: Bad entity number: %i", to->number);
    }
    for (i = 0; i < CHANGE_VECTOR_BYTES; i++) {
        changeVector[i] = 0;
    }
    if (numFields > 8 * CHANGE_VECTOR_BYTES) {
        Com_Error(ERR_FATAL, "numFields > 8 * CHANGE_VECTOR_BYTES");
    }
    for (i = 0, field = entityStateFields; i < numFields; i++, field++) {
        fromF = (int *)((byte *)from + field->offset);
        toF = (int *)((byte *)to + field->offset);
        if (*fromF != *toF) {
            changeVector[i >> 3] |= 1 << (i & 7);
        }
    }
    if (((int *)changeVector)[0] == 0 && ((int *)changeVector)[1] == 0) {
        if (!force) {
            return;
        }
        MSG_WriteBits(msg, to->number, GENTITYNUM_BITS);
        MSG_WriteBits(msg, 0, 1);
        MSG_WriteBits(msg, 0, 1);
        return;
    }
    vec = MSG_FindChangeVector(changeVector);
    MSG_WriteBits(msg, to->number, GENTITYNUM_BITS);
    MSG_WriteBits(msg, 0, 1);
    MSG_WriteBits(msg, 1, 1);
    MSG_WriteBits(msg, vec, 5);
    if (vec == -1) {
        for (i = 0; i + 8 <= numFields; i += 8) {
            MSG_WriteByte(msg, changeVector[i >> 3]);
        }
        MSG_WriteBits(msg, changeVector[i >> 3], numFields & 7);
    }
    for (i = 0, field = entityStateFields; i < numFields; i++, field++) {
        fromF = (int *)((byte *)from + field->offset);
        toF = (int *)((byte *)to + field->offset);
        if (*fromF == *toF) {
            continue;
        }
        if (field->bits == 0) {
            fullFloat = *(float *)toF;
            trunc = (int)fullFloat;
            if (trunc == fullFloat && trunc + FLOAT_INT_BIAS >= 0
                && trunc + FLOAT_INT_BIAS < (1 << FLOAT_INT_BITS)) {
                MSG_WriteBits(msg, 0, 1);
                MSG_WriteBits(msg, trunc + FLOAT_INT_BIAS, FLOAT_INT_BITS);
            } else {
                MSG_WriteBits(msg, 1, 1);
                MSG_WriteBits(msg, *toF, 32);
            }
        } else {
            MSG_WriteBits(msg, *toF, field->bits);
        }
    }
}

void MSG_ReadDeltaEntity(msg_t *msg, entityState_t *from, entityState_t *to, int number)
{
    int i;
    int numFields;
    netField_t *field;
    int *fromF, *toF;
    int print;
    int trunc;
    int startBit, endBit;
    int vec;
    byte *changeVector;
    byte expandedVector[CHANGE_VECTOR_BYTES];

    if (number < 0 || number >= MAX_GENTITIES) {
        Com_Error(ERR_DROP, "Bad delta entity number: %i", number);
    }
    if (msg->bit == 0) {
        startBit = msg->readcount * 8 - GENTITYNUM_BITS;
    } else {
        startBit = (msg->readcount - 1) * 8 + msg->bit - GENTITYNUM_BITS;
    }
    if (MSG_ReadBits(msg, 1) == 1) {
        memset(to, 0, sizeof(*to));
        to->number = MAX_GENTITIES - 1;
        if (cl_shownet->integer >= 2 || cl_shownet->integer == -1) {
            Com_DPrintf("%3i: #%-3i remove\n", msg->readcount, number);
        }
        return;
    }
    if (MSG_ReadBits(msg, 1) == 0) {
        *to = *from;
        to->number = number;
        return;
    }
    numFields = sizeof(entityStateFields) / sizeof(entityStateFields[0]);
    if (cl_shownet->integer >= 2 || cl_shownet->integer == -1) {
        print = 1;
        Com_DPrintf("%3i: #%-3i ", msg->readcount, to->number);
    } else {
        print = 0;
    }
    vec = MSG_ReadBits(msg, 5);
    if (vec == 31) {
        c_uncompressed++;
        for (i = 0; i + 8 < numFields; i += 8) {
            expandedVector[i >> 3] = MSG_ReadByte(msg);
        }
        expandedVector[i >> 3] = MSG_ReadBits(msg, numFields & 7);
        changeVector = expandedVector;
        if (print) {
            Com_DPrintf("<uc> ");
        }
    } else {
        c_compressed++;
        changeVector = changeVectors[vec].vector;
        if (print) {
            Com_DPrintf("<%2i> ", vec);
        }
    }
    to->number = number;
    for (i = 0, field = entityStateFields; i < numFields; i++, field++) {
        fromF = (int *)((byte *)from + field->offset);
        toF = (int *)((byte *)to + field->offset);
        if (!(changeVector[i >> 3] & (1 << (i & 7)))) {
            *toF = *fromF;
        } else if (field->bits == 0) {
            if (MSG_ReadBits(msg, 1) == 0) {
                trunc = MSG_ReadBits(msg, FLOAT_INT_BITS);
                trunc -= FLOAT_INT_BIAS;
                *(float *)toF = trunc;
                if (print) {
                    Com_DPrintf("%s:%i ", field->name, trunc);
                }
            } else {
                *toF = MSG_ReadBits(msg, 32);
                if (print) {
                    Com_DPrintf("%s:%f ", field->name, *(float *)toF);
                }
            }
        } else {
            *toF = MSG_ReadBits(msg, field->bits);
            if (print) {
                Com_DPrintf("%s:%i ", field->name, *toF);
            }
        }
    }
    if (print) {
        if (msg->bit == 0) {
            endBit = msg->readcount * 8 - GENTITYNUM_BITS;
        } else {
            endBit = (msg->readcount - 1) * 8 + msg->bit - GENTITYNUM_BITS;
        }
        Com_DPrintf(" (%i bits)\n", endBit - startBit);
    }
}

netField_t playerStateFields[] = {
    { "commandTime", 0, 32 },
    { "pm_type", 4, 8 },
    { "bobCycle", 8, 8 },
    { "pm_flags", 12, 16 },
    { "pm_time", 16, -16 },
    { "origin[0]", 20, 0 },
    { "origin[1]", 24, 0 },
    { "origin[2]", 28, 0 },
    { "velocity[0]", 32, 0 },
    { "velocity[1]", 36, 0 },
    { "velocity[2]", 40, 0 },
    { "weaponTime", 44, -16 },
    { "gravity", 48, 16 },
    { "speed", 52, 16 },
    { "delta_angles[0]", 56, 16 },
    { "delta_angles[1]", 60, 16 },
    { "delta_angles[2]", 64, 16 },
    { "groundEntityNum", 68, 10 },
    { "legsTimer", 72, 8 },
    { "torsoTimer", 80, 12 },
    { "legsAnim", 76, 8 },
    { "torsoAnim", 84, 8 },
    { "movementDir", 88, 4 },
    { "eFlags", 104, 16 },
    { "eventSequence", 108, 16 },
    { "events[0]", 112, 8 },
    { "events[1]", 116, 8 },
    { "eventParms[0]", 120, 8 },
    { "eventParms[1]", 124, 8 },
    { "externalEvent", 128, 8 },
    { "externalEventParm", 132, 8 },
    { "clientNum", 140, 8 },
    { "weapon", 144, 5 },
    { "weaponstate", 148, 4 },
    { "viewangles[0]", 152, 0 },
    { "viewangles[1]", 156, 0 },
    { "viewangles[2]", 160, 0 },
    { "viewheight", 164, -8 },
    { "damageEvent", 168, 8 },
    { "damageYaw", 172, 8 },
    { "damagePitch", 176, 8 },
    { "damageCount", 180, 8 },
    { "grapplePoint[0]", 92, 0 },
    { "grapplePoint[1]", 96, 0 },
    { "grapplePoint[2]", 100, 0 },
};

void MSG_ReadDeltaPlayerstate(msg_t *msg, playerState_t *from, playerState_t *to)
{
    int i;
    playerState_t dummy;
    int statsbits;
    int persistantbits;
    int ammobits;
    int powerupbits;
    int numFields;
    netField_t *field;
    int *fromF, *toF;
    float fullFloat;
    int trunc;

    if (!from) {
        from = &dummy;
        memset(&dummy, 0, sizeof(dummy));
    }
    numFields = sizeof(playerStateFields) / sizeof(playerStateFields[0]);
    for (i = 0, field = playerStateFields; i < numFields; i++, field++) {
        fromF = (int *)((byte *)from + field->offset);
        toF = (int *)((byte *)to + field->offset);
        if (*fromF == *toF) {
            MSG_WriteBits(msg, 0, 1);
            continue;
        }
        MSG_WriteBits(msg, 1, 1);
        if (field->bits == 0) {
            fullFloat = *(float *)toF;
            trunc = (int)fullFloat;
            if (trunc == fullFloat && trunc + FLOAT_INT_BIAS >= 0
                && trunc + FLOAT_INT_BIAS < (1 << FLOAT_INT_BITS)) {
                MSG_WriteBits(msg, 0, 1);
                MSG_WriteBits(msg, trunc + FLOAT_INT_BIAS, FLOAT_INT_BITS);
            } else {
                MSG_WriteBits(msg, 1, 1);
                MSG_WriteBits(msg, *toF, 32);
            }
        } else {
            MSG_WriteBits(msg, *toF, field->bits);
        }
    }

    statsbits = 0;
    for (i = 0; i < 16; i++) {
        if (to->stats[i] != from->stats[i]) {
            statsbits |= 1 << i;
        }
    }
    if (statsbits) {
        MSG_WriteBits(msg, 1, 1);
        MSG_WriteShort(msg, statsbits);
        for (i = 0; i < 16; i++) {
            if (statsbits & (1 << i)) {
                MSG_WriteShort(msg, to->stats[i]);
            }
        }
    } else {
        MSG_WriteBits(msg, 0, 1);
    }

    persistantbits = 0;
    for (i = 0; i < 16; i++) {
        if (to->persistant[i] != from->persistant[i]) {
            persistantbits |= 1 << i;
        }
    }
    if (persistantbits) {
        MSG_WriteBits(msg, 1, 1);
        MSG_WriteShort(msg, persistantbits);
        for (i = 0; i < 16; i++) {
            if (persistantbits & (1 << i)) {
                MSG_WriteShort(msg, to->persistant[i]);
            }
        }
    } else {
        MSG_WriteBits(msg, 0, 1);
    }

    ammobits = 0;
    for (i = 0; i < 16; i++) {
        if (to->ammo[i] != from->ammo[i]) {
            ammobits |= 1 << i;
        }
    }
    if (ammobits) {
        MSG_WriteBits(msg, 1, 1);
        MSG_WriteShort(msg, ammobits);
        for (i = 0; i < 16; i++) {
            if (ammobits & (1 << i)) {
                MSG_WriteShort(msg, to->ammo[i]);
            }
        }
    } else {
        MSG_WriteBits(msg, 0, 1);
    }

    powerupbits = 0;
    for (i = 0; i < 16; i++) {
        if (to->powerups[i] != from->powerups[i]) {
            powerupbits |= 1 << i;
        }
    }
    if (powerupbits) {
        MSG_WriteBits(msg, 1, 1);
        MSG_WriteShort(msg, powerupbits);
        for (i = 0; i < 16; i++) {
            if (powerupbits & (1 << i)) {
                MSG_WriteLong(msg, to->powerups[i]);
            }
        }
    } else {
        MSG_WriteBits(msg, 0, 1);
    }
}

void MSG_WriteDeltaPlayerstate(msg_t *msg, playerState_t *from, playerState_t *to)
{
    int i;
    int bits;
    netField_t *field;
    int numFields;
    int startBit, endBit;
    int print;
    int *fromF, *toF;
    int trunc;
    playerState_t dummy;

    if (!from) {
        from = &dummy;
        memset(&dummy, 0, sizeof(dummy));
    }
    *to = *from;
    if (msg->bit == 0) {
        startBit = msg->readcount * 8 - GENTITYNUM_BITS;
    } else {
        startBit = (msg->readcount - 1) * 8 + msg->bit - GENTITYNUM_BITS;
    }
    if (cl_shownet->integer >= 2 || cl_shownet->integer == -2) {
        print = 1;
        Com_DPrintf("%3i: playerstate ", msg->readcount);
    } else {
        print = 0;
    }
    numFields = sizeof(playerStateFields) / sizeof(playerStateFields[0]);
    for (i = 0, field = playerStateFields; i < numFields; i++, field++) {
        fromF = (int *)((byte *)from + field->offset);
        toF = (int *)((byte *)to + field->offset);
        if (!MSG_ReadBits(msg, 1)) {
            *toF = *fromF;
        } else if (field->bits == 0) {
            if (MSG_ReadBits(msg, 1) == 0) {
                trunc = MSG_ReadBits(msg, FLOAT_INT_BITS);
                trunc -= FLOAT_INT_BIAS;
                *(float *)toF = trunc;
                if (print) {
                    Com_DPrintf("%s:%i ", field->name, trunc);
                }
            } else {
                *toF = MSG_ReadBits(msg, 32);
                if (print) {
                    Com_DPrintf("%s:%f ", field->name, *(float *)toF);
                }
            }
        } else {
            *toF = MSG_ReadBits(msg, field->bits);
            if (print) {
                Com_DPrintf("%s:%i ", field->name, *toF);
            }
        }
    }

    if (MSG_ReadBits(msg, 1)) {
        if (cl_shownet->integer == 4) {
            Com_DPrintf("%s ", "PS_STATS");
        }
        bits = MSG_ReadShort(msg);
        for (i = 0; i < 16; i++) {
            if (bits & (1 << i)) {
                to->stats[i] = MSG_ReadShort(msg);
            }
        }
    }
    if (MSG_ReadBits(msg, 1)) {
        if (cl_shownet->integer == 4) {
            Com_DPrintf("%s ", "PS_PERSISTANT");
        }
        bits = MSG_ReadShort(msg);
        for (i = 0; i < 16; i++) {
            if (bits & (1 << i)) {
                to->persistant[i] = MSG_ReadShort(msg);
            }
        }
    }
    if (MSG_ReadBits(msg, 1)) {
        if (cl_shownet->integer == 4) {
            Com_DPrintf("%s ", "PS_AMMO");
        }
        bits = MSG_ReadShort(msg);
        for (i = 0; i < 16; i++) {
            if (bits & (1 << i)) {
                to->ammo[i] = MSG_ReadShort(msg);
            }
        }
    }
    if (MSG_ReadBits(msg, 1)) {
        if (cl_shownet->integer == 4) {
            Com_DPrintf("%s ", "PS_POWERUPS");
        }
        bits = MSG_ReadShort(msg);
        for (i = 0; i < 16; i++) {
            if (bits & (1 << i)) {
                to->powerups[i] = MSG_ReadLong(msg);
            }
        }
    }

    if (print) {
        if (msg->bit == 0) {
            endBit = msg->readcount * 8 - GENTITYNUM_BITS;
        } else {
            endBit = (msg->readcount - 1) * 8 + msg->bit - GENTITYNUM_BITS;
        }
        Com_DPrintf(" (%i bits)\n", endBit - startBit);
    }
}
