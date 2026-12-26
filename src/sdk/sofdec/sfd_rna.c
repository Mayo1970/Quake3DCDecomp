/* CRI SFD: play speed as a pitch change of the audio output. 1000 is normal speed. */
#define NULL 0
#define AUDIO_OUT 7

typedef long Sint32;

void SFSET_GetTrHn(void *sfd, Sint32 stage, void **handle);
void mwRnaSetPitch(void *rna, Sint32 semitones, Sint32 cents);
float logf(float x);

void SFRNA_SetSpeed(void *sfd, Sint32 speed)
{
    void *rna;
    float pitch;
    Sint32 semitones;
    Sint32 cents;

    SFSET_GetTrHn(sfd, AUDIO_OUT, &rna);
    if (rna == NULL) {
        return;
    }
    /* ln 1000, then 1200 / ln 2 cents for each unit of the natural logarithm. */
    pitch = (logf((float)speed) - 6.9077554f) * 1731.234f;
    semitones = (Sint32)(pitch * 0.01f);
    cents = (Sint32)pitch - semitones * 100;
    mwRnaSetPitch(rna, semitones, cents);
}
