/* net_chan.c; the DC build has no showpackets/showdrop output. It XORs a packet before it swaps the bytes;
   upstream swaps first. */
#ifdef __GNUC__
/* Host build only: Netchan_Process compares a signed length with sizeof. */
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#define NULL 0
#define ERR_FATAL 0
#define ERR_DROP 1
#define MAX_STRING_CHARS 1024
#define MAX_MSGLEN 16384
#define MAX_PACKETLEN 1400
#define FRAGMENT_SIZE (MAX_PACKETLEN - 100)
#define FRAGMENT_BIT (1 << 31)
#define SCRAMBLE_START 6
#define PORT_SERVER 27960
/* SHC's stdarg.h is unavailable; this reproduces its va_start for a 4-byte last named argument. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

typedef enum {qfalse, qtrue} qboolean;
typedef unsigned char byte;

typedef enum {
    NA_BOT,
    NA_BAD,
    NA_LOOPBACK,
    NA_IP
} netadrtype_t;

typedef enum {
    NS_CLIENT1,
    NS_CLIENT2,
    NS_CLIENT3,
    NS_CLIENT4,
    NS_SERVER
} netsrc_t;

typedef struct {
    netadrtype_t type;
    byte ip[4];
    unsigned short port;
} netadr_t;

typedef struct {
    qboolean allowoverflow;
    qboolean overflowed;
    byte *data;
    int maxsize;
    int cursize;
    int readcount;
    int bit;
} msg_t;

typedef struct {
    netsrc_t sock;
    int dropped;
    netadr_t remoteAddress;
    int qport;
    int incomingSequence;
    int outgoingSequence;
    int fragmentSequence;
    int fragmentLength;
    byte fragmentBuffer[MAX_MSGLEN];
} netchan_t;

char *netsrcString[] = {
    "client1",
    "client2",
    "client3",
    "client4",
    "server"
};

void *memset(void *s, int c, unsigned long n);
unsigned long strlen(const char *s);
char *strstr(const char *s1, const char *s2);
int atoi(const char *s);
void Com_Memcpy(void *dest, const void *src, int count);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Q_vsnprintf(char *dest, const char *fmt, char *argptr, int size);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
/* Upstream's BigShort, but with int in place of short: NET_AdrToString sign-extends neither the port it
   passes nor the result. */
int ShortSwap(int l);
int Sys_Milliseconds(void);
void Sys_SendPacket(int length, const void *data, netadr_t *to);
qboolean Sys_StringToAdr(const char *s, netadr_t *a);
void CL_LoopbackPacketEvent(int sequence, netadr_t *from, msg_t *msg);
void SV_PacketEvent(int sequence, netadr_t *from, msg_t *msg);
void MSG_Init(msg_t *buf, byte *data, int length);
void MSG_InitFilled(msg_t *buf, byte *data, int length);
void MSG_BeginReading(msg_t *msg);
void MSG_WriteData(msg_t *buf, const void *data, int length);
void MSG_WriteShort(msg_t *sb, int c);
void MSG_WriteLong(msg_t *sb, int c);
int MSG_ReadShort(msg_t *msg);
int MSG_ReadLong(msg_t *msg);

int netchanQport;
int g_8c3eefe8;
int g_8c3eefec;

void NET_SendPacket(netsrc_t sock, int length, const void *data, netadr_t *to)
{
    msg_t msg;

    if (to->type == NA_IP) {
        Sys_SendPacket(length, data, to);
    } else if (to->type == NA_LOOPBACK) {
        MSG_InitFilled(&msg, (byte *)data, length);
        if (sock == NS_SERVER) {
            CL_LoopbackPacketEvent(0, to, &msg);
        } else {
            SV_PacketEvent(0, to, &msg);
        }
    }
}

void NET_OutOfBandPrint(netsrc_t sock, netadr_t *adr, const char *format, ...)
{
    char *argptr;
    char string[MAX_MSGLEN];

    string[0] = -1;
    string[1] = -1;
    string[2] = -1;
    string[3] = -1;
    VA_START(argptr, format);
    Q_vsnprintf(string + 4, format, argptr, sizeof(string) - 4);
    NET_SendPacket(sock, strlen(string), string, adr);
}

qboolean NET_CompareBaseAdr(netadr_t *a, netadr_t *b)
{
    if (a->type != b->type) {
        return qfalse;
    }
    if (a->type == NA_LOOPBACK) {
        if (a->port == b->port) {
            return qtrue;
        }
        return qfalse;
    }
    if (a->type == NA_IP) {
        if (*(int *)a->ip == *(int *)b->ip) {
            return qtrue;
        }
        return qfalse;
    }
    Com_DPrintf("NET_CompareBaseAdr: bad address type\n");
    return qfalse;
}

char *NET_AdrToString(netadr_t *a)
{
    static char s[64];

    if (a->type == NA_LOOPBACK) {
        Com_sprintf(s, sizeof(s), "loopback: client #%d", a->port + 1);
    } else if (a->type == NA_BOT) {
        Com_sprintf(s, sizeof(s), "bot");
    } else if (a->type == NA_IP) {
        Com_sprintf(s, sizeof(s), "%i.%i.%i.%i:%i",
            a->ip[0], a->ip[1], a->ip[2], a->ip[3], ShortSwap(a->port));
    } else {
        s[0] = 0;
        Com_DPrintf("NET_AdrToString: bad address type\n");
    }
    return s;
}

qboolean NET_CompareAdr(netadr_t *a, netadr_t *b)
{
    if (a->type != b->type) {
        return qfalse;
    }
    if (a->type == NA_LOOPBACK) {
        if (a->port == b->port) {
            return qtrue;
        }
        return qfalse;
    }
    if (a->type == NA_IP) {
        if (*(int *)a->ip == *(int *)b->ip && a->port == b->port) {
            return qtrue;
        }
        return qfalse;
    }
    Com_DPrintf("NET_CompareAdr: bad address type\n");
    return qfalse;
}

qboolean NET_IsLocalAddress(netadr_t *adr)
{
    return adr->type == NA_LOOPBACK;
}

qboolean NET_StringToAdr(const char *s, netadr_t *a)
{
    qboolean r;
    char base[MAX_STRING_CHARS];
    char *port;

    Q_strncpyz(base, s, sizeof(base));
    port = strstr(base, ":");
    if (port) {
        *port = 0;
        port++;
    }
    r = Sys_StringToAdr(base, a);
    if (!r) {
        Com_DPrintf("DNS: Could not resolve %s\n", s);
        a->type = NA_BAD;
        return qfalse;
    }
    if (port) {
        a->port = ShortSwap((short)atoi(port));
    } else {
        a->port = ShortSwap(PORT_SERVER);
    }
    return qtrue;
}

void Netchan_Init(void)
{
    netchanQport = Sys_Milliseconds();
}

void Netchan_Setup(netsrc_t sock, netchan_t *chan, netadr_t *adr, int qport)
{
    memset(chan, 0, sizeof(*chan));
    chan->sock = sock;
    chan->remoteAddress = *adr;
    chan->qport = qport;
    chan->incomingSequence = 0;
    chan->outgoingSequence = 1;
}

static void Netchan_ScramblePacket(msg_t *buf)
{
    unsigned seed;
    int i, j, c, mask, temp;
    int seq[MAX_PACKETLEN];

    c = buf->cursize;
    if (c <= SCRAMBLE_START) {
        return;
    }
    if (c > MAX_PACKETLEN) {
        Com_Error(ERR_DROP, "MAX_PACKETLEN");
    }
    seed = (*(unsigned *)buf->data * 3) ^ (buf->cursize * 123) ^ 0x87243987;
    for (i = 0; i < c; i++) {
        seed = 69069 * seed + 1;
        seq[i] = seed;
    }
    for (i = SCRAMBLE_START; i < c; i++) {
        buf->data[i] ^= seq[i];
    }
    for (mask = 1; mask < c - SCRAMBLE_START; mask = (mask << 1) + 1) {
    }
    mask >>= 1;
    for (i = SCRAMBLE_START; i < c; i++) {
        j = SCRAMBLE_START + (seq[i] & mask);
        temp = buf->data[j];
        buf->data[j] = buf->data[i];
        buf->data[i] = temp;
    }
}

static void Netchan_UnScramblePacket(msg_t *buf)
{
    unsigned seed;
    int i, j, c, mask, temp;
    int seq[MAX_PACKETLEN];

    c = buf->cursize;
    if (c <= SCRAMBLE_START) {
        return;
    }
    if (c > MAX_PACKETLEN) {
        Com_Error(ERR_DROP, "MAX_PACKETLEN");
    }
    seed = (*(unsigned *)buf->data * 3) ^ (buf->cursize * 123) ^ 0x87243987;
    for (i = 0; i < c; i++) {
        seed = 69069 * seed + 1;
        seq[i] = seed;
    }
    for (mask = 1; mask < c - SCRAMBLE_START; mask = (mask << 1) + 1) {
    }
    mask >>= 1;
    for (i = c - 1; i >= SCRAMBLE_START; i--) {
        j = SCRAMBLE_START + (seq[i] & mask);
        temp = buf->data[j];
        buf->data[j] = buf->data[i];
        buf->data[i] = temp;
    }
    for (i = SCRAMBLE_START; i < c; i++) {
        buf->data[i] ^= seq[i];
    }
}

void Netchan_Transmit(netchan_t *chan, int length, const byte *data)
{
    msg_t send;
    byte send_buf[MAX_PACKETLEN];
    int fragmentStart, fragmentLength;

    if (chan->remoteAddress.type == NA_BOT) {
        chan->outgoingSequence++;
        return;
    }
    if (chan->remoteAddress.type == NA_LOOPBACK) {
        MSG_InitFilled(&send, (byte *)data, length);
        if (chan->sock == NS_SERVER) {
            CL_LoopbackPacketEvent(chan->outgoingSequence, &chan->remoteAddress, &send);
        } else {
            SV_PacketEvent(chan->outgoingSequence, &chan->remoteAddress, &send);
        }
        chan->outgoingSequence++;
        return;
    }
    if (length >= FRAGMENT_SIZE) {
        fragmentStart = 0;
        do {
            MSG_Init(&send, send_buf, sizeof(send_buf));
            MSG_WriteLong(&send, chan->outgoingSequence | FRAGMENT_BIT);
            if (chan->sock != NS_SERVER) {
                MSG_WriteShort(&send, chan->qport);
            }
            fragmentLength = FRAGMENT_SIZE;
            if (fragmentStart + fragmentLength > length) {
                fragmentLength = length - fragmentStart;
            }
            MSG_WriteShort(&send, fragmentStart);
            MSG_WriteShort(&send, fragmentLength);
            MSG_WriteData(&send, data + fragmentStart, fragmentLength);
            Netchan_ScramblePacket(&send);
            NET_SendPacket(chan->sock, send.cursize, send.data, &chan->remoteAddress);
            fragmentStart += fragmentLength;
        } while (fragmentStart != length || fragmentLength == FRAGMENT_SIZE);
        chan->outgoingSequence++;
        return;
    }
    MSG_Init(&send, send_buf, sizeof(send_buf));
    MSG_WriteLong(&send, chan->outgoingSequence);
    chan->outgoingSequence++;
    if (chan->sock != NS_SERVER) {
        MSG_WriteShort(&send, chan->qport);
    }
    MSG_WriteData(&send, data, length);
    Netchan_ScramblePacket(&send);
    NET_SendPacket(chan->sock, send.cursize, send.data, &chan->remoteAddress);
}

qboolean Netchan_Process(netchan_t *chan, msg_t *msg)
{
    int sequence;
    int fragmentStart, fragmentLength;
    qboolean fragmented;

    Netchan_UnScramblePacket(msg);
    MSG_BeginReading(msg);
    sequence = MSG_ReadLong(msg);
    if (sequence & FRAGMENT_BIT) {
        sequence &= ~FRAGMENT_BIT;
        fragmented = qtrue;
    } else {
        fragmented = qfalse;
    }
    if (chan->sock == NS_SERVER) {
        MSG_ReadShort(msg);
    }
    if (fragmented) {
        fragmentStart = MSG_ReadShort(msg);
        fragmentLength = MSG_ReadShort(msg);
    } else {
        fragmentStart = 0;
        fragmentLength = 0;
    }
    if (sequence <= chan->incomingSequence) {
        return qfalse;
    }
    chan->dropped = sequence - (chan->incomingSequence + 1);
    if (fragmented) {
        if (sequence != chan->fragmentSequence) {
            chan->fragmentSequence = sequence;
            chan->fragmentLength = 0;
        }
        if (fragmentStart != chan->fragmentLength) {
            return qfalse;
        }
        if (fragmentLength < 0 || msg->readcount + fragmentLength > msg->cursize
            || chan->fragmentLength + fragmentLength > sizeof(chan->fragmentBuffer)) {
            return qfalse;
        }
        Com_Memcpy(chan->fragmentBuffer + chan->fragmentLength,
            msg->data + msg->readcount, fragmentLength);
        chan->fragmentLength += fragmentLength;
        if (fragmentLength == FRAGMENT_SIZE) {
            return qfalse;
        }
        if (chan->fragmentLength > msg->maxsize) {
            Com_DPrintf("%s:fragmentLength %i > msg->maxsize\n",
                NET_AdrToString(&chan->remoteAddress), chan->fragmentLength);
            return qfalse;
        }
        *(int *)msg->data = sequence;
        Com_Memcpy(msg->data + 4, chan->fragmentBuffer, chan->fragmentLength);
        msg->cursize = chan->fragmentLength + 4;
        chan->fragmentLength = 0;
        msg->readcount = 4;
        return qtrue;
    }
    chan->incomingSequence = sequence;
    return qtrue;
}
