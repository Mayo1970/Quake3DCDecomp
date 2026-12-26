/* CRI ADXT: puts an ADX header for SFA data in front of the player's input stream. */
#define HEADER_ROOM 1024
#define FREE 0
#define DATA 1

typedef signed char Sint8;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    char *data;
    Sint32 len;
} SJCK;

typedef struct Stream *SJ;

typedef struct {
    void *base[3];
    void (*Destroy)(SJ sj);
    void *GetUuid;
    void (*Reset)(SJ sj);
    void (*GetChunk)(SJ sj, Sint32 id, Sint32 bytes, SJCK *ck);
    void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
    void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
} StreamVtbl;

struct Stream {
    StreamVtbl *vtbl;
};

typedef struct {
    Sint8 head[4];
    void *work[4];
    SJ input;
} Talk;

typedef struct Encoder *ADXSJE;

static char adxt_hdbuf[HEADER_ROOM];
static char adxt_dmybuf[2][32];

void *memcpy(void *dst, const void *src, Uint32 n);
SJ SJRBF_Create(char *buf, Sint32 size, Sint32 extra);
void ADXSJE_Init(void);
void ADXSJE_Finish(void);
ADXSJE ADXSJE_Create(Sint32 channels, SJ *pcm, SJ out);
void ADXSJE_Destroy(ADXSJE enc);
void ADXSJE_SetConfigSfa(ADXSJE enc, Sint32 channels, Sint32 rate, Sint32 samples);
void ADXSJE_Start(ADXSJE enc);
void ADXSJE_Stop(ADXSJE enc);
void ADXSJE_ExecServer(void);

void ADXT_InsertHdrSfa(Talk *talk, Sint32 channels, Sint32 rate, Sint32 samples)
{
    SJ header;
    SJ pcm[2];
    SJ input;
    ADXSJE enc;
    SJCK made;
    SJCK room;

    ADXSJE_Init();
    header = SJRBF_Create(adxt_hdbuf, HEADER_ROOM, 0);
    /* The encoder makes only the header here, so it never reads these two short PCM buffers. */
    pcm[0] = SJRBF_Create(adxt_dmybuf[0], HEADER_ROOM, 0);
    pcm[1] = SJRBF_Create(adxt_dmybuf[1], HEADER_ROOM, 0);
    input = talk->input;
    enc = ADXSJE_Create(2, pcm, header);
    ADXSJE_SetConfigSfa(enc, channels, rate, samples);
    ADXSJE_Start(enc);
    ADXSJE_ExecServer();

    header->vtbl->GetChunk(header, DATA, HEADER_ROOM, &made);
    if (made.len == 0) {
        for (;;) {
        }
    }
    input->vtbl->GetChunk(input, FREE, made.len, &room);
    if (room.len < made.len) {
        for (;;) {
        }
    }
    memcpy(room.data, made.data, made.len);
    header->vtbl->PutChunk(header, FREE, &made);
    input->vtbl->PutChunk(input, DATA, &room);

    ADXSJE_Stop(enc);
    ADXSJE_Destroy(enc);
    header->vtbl->Destroy(header);
    pcm[1]->vtbl->Destroy(pcm[1]);
    pcm[0]->vtbl->Destroy(pcm[0]);
    ADXSJE_Finish();
}
