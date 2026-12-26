/* ADX: the level meter. It writes the peak level of each short frame of samples to an output joint. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define METERS 8
#define CHANNELS 2
#define DEFAULT_RATE 44100
#define DEFAULT_SECONDS 0.1F

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float;
typedef Sint32 Bool;

enum { SJ_FREE, SJ_DATA };
enum { STOPPED, RUNNING = 2 };

typedef struct {
    char *data;
    Sint32 len;
} Chunk;

typedef struct Joint {
    struct JointFuncs *funcs;
} Joint;

typedef struct JointFuncs {
    void *base[3];
    void (*destroy)(Joint *sj);
    void *uuid;
    void (*reset)(Joint *sj);
    void (*get_chunk)(Joint *sj, Sint32 line, Sint32 bytes, Chunk *chunk);
    void (*unget_chunk)(Joint *sj, Sint32 line, Chunk *chunk);
    void (*put_chunk)(Joint *sj, Sint32 line, Chunk *chunk);
    Sint32 (*count)(Joint *sj, Sint32 line);
} JointFuncs;

typedef struct {
    Sint8 used;
    Sint8 status;
    Sint8 max_channels;
    Joint *inputs[CHANNELS];
    Joint *outputs[CHANNELS];
    Sint32 samples[CHANNELS];
    Sint32 channels;
    Sint32 rate;
    Float frame_time;
    Float frame_period;
    Sint32 frames;
} Meter;

typedef struct {
    Sint32 peak;
    Sint32 pos;
    Sint32 rate;
    Sint32 samples;
} Level;

void *memset(void *dst, int value, unsigned long size);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);

Sint32 adxsmp_init_cnt = 0;
Meter adxamp_obj[METERS];

void ADXAMP_Init(void)
{
    if (adxsmp_init_cnt == 0) {
        memset(adxamp_obj, 0, sizeof(adxamp_obj));
    }
    adxsmp_init_cnt++;
}

void ADXAMP_Finish(void)
{
    adxsmp_init_cnt--;
    if (adxsmp_init_cnt == 0) {
        memset(adxamp_obj, 0, sizeof(adxamp_obj));
    }
}

Meter *ADXAMP_Create(Sint32 max_channels, Joint **inputs, Joint **outputs)
{
    Meter *meter;
    Sint32 i;

    for (i = 0; i < METERS; i++) {
        if (adxamp_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == METERS) {
        return NULL;
    }
    ADXCRS_Lock();
    meter = &adxamp_obj[i];
    meter->max_channels = max_channels;
    for (i = 0; i < max_channels; i++) {
        meter->inputs[i] = inputs[i];
        meter->outputs[i] = outputs[i];
        meter->samples[i] = 0;
    }
    meter->status = STOPPED;
    meter->frames = 0;
    meter->channels = max_channels;
    meter->rate = DEFAULT_RATE;
    meter->frame_time = DEFAULT_SECONDS;
    meter->frame_period = DEFAULT_SECONDS;
    meter->used = TRUE;
    ADXCRS_Unlock();
    return meter;
}

void ADXAMP_Destroy(Meter *meter)
{
    if (meter != NULL) {
        ADXCRS_Lock();
        memset(meter, 0, sizeof(*meter));
        ADXCRS_Unlock();
    }
}

Sint32 ADXAMP_GetStat(Meter *meter)
{
    return meter->status;
}

void ADXAMP_Start(Meter *meter)
{
    Sint32 i;

    for (i = 0; i < meter->max_channels; i++) {
        meter->samples[i] = 0;
    }
    meter->frames = 0;
    meter->status = RUNNING;
}

void ADXAMP_Stop(Meter *meter)
{
    meter->status = STOPPED;
}

void adxamp_extract(Meter *meter)
{
    Sint32 frame_samples;
    Sint32 samples;
    Sint32 frames;
    Sint32 room;
    Sint32 bytes;
    Sint32 count;
    Sint32 peak;
    register Sint32 channel;
    register Sint32 frame;
    register Sint32 done;
    register Sint32 i;
    register Sint16 *p;
    register Sint32 value;
    Chunk in_chunk;
    Chunk out_chunk;
    Level *level;

    frame_samples = (Sint32)(meter->rate * meter->frame_time);
    for (channel = 0; channel < meter->channels; channel++) {
        samples = meter->inputs[channel]->funcs->count(meter->inputs[channel], SJ_DATA) / sizeof(Sint16);
        frames = samples / frame_samples;
        room = meter->outputs[channel]->funcs->count(meter->outputs[channel], SJ_FREE) / sizeof(Level);
        frames = (frames < room) ? frames : room;
        for (frame = 0; frame < frames; frame++) {
            peak = 0;
            for (done = 0; done < frame_samples; done += count) {
                bytes = (frame_samples - done) * sizeof(Sint16);
                meter->inputs[channel]->funcs->get_chunk(meter->inputs[channel], SJ_DATA, bytes, &in_chunk);
                count = in_chunk.len / sizeof(Sint16);
                p = (Sint16 *)in_chunk.data;
                for (i = 0; i < count; i++) {
                    value = *p;
                    if (value < 0) {
                        value = -value;
                    }
                    if (value > peak) {
                        peak = value;
                    }
                    p++;
                }
                meter->inputs[channel]->funcs->put_chunk(meter->inputs[channel], SJ_FREE, &in_chunk);
            }
            meter->outputs[channel]->funcs->get_chunk(meter->outputs[channel], SJ_FREE, sizeof(Level), &out_chunk);
            if (out_chunk.len == 0) {
                for (;;) {
                }
            }
            level = (Level *)out_chunk.data;
            level->peak = peak;
            level->pos = meter->samples[channel];
            level->rate = meter->rate;
            level->samples = frame_samples;
            meter->outputs[channel]->funcs->put_chunk(meter->outputs[channel], SJ_DATA, &out_chunk);
            meter->samples[channel] += frame_samples;
            meter->frames++;
        }
    }
}

void ADXAMP_ExecHndl(Meter *meter)
{
    if (meter->status == RUNNING) {
        adxamp_extract(meter);
    }
}

void ADXAMP_ExecServer(void)
{
    Meter *meter;
    Sint32 i;

    for (i = 0; i < METERS; i++) {
        meter = &adxamp_obj[i];
        if (meter->used == TRUE) {
            ADXAMP_ExecHndl(meter);
        }
    }
}

Sint32 ADXAMP_GetExtractNumSmpl(Meter *meter)
{
    return meter->samples[0];
}

void ADXAMP_SetSfreq(Meter *meter, Sint32 rate)
{
    meter->rate = rate;
}

Sint32 ADXAMP_GetSfreq(Meter *meter)
{
    return meter->rate;
}

void ADXAMP_SetFrmLen(Meter *meter, Float seconds)
{
    meter->frame_time = seconds;
}

Float ADXAMP_GetFrmLen(Meter *meter)
{
    return meter->frame_time;
}

void ADXAMP_SetFrmPrd(Meter *meter, Float seconds)
{
    meter->frame_period = seconds;
}

Float ADXAMP_GetFrmPrd(Meter *meter)
{
    return meter->frame_period;
}
