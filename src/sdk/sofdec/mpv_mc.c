/* CRI MPV: picks the block copy routine for each alignment of the source. */
typedef unsigned char Uint8;
typedef long Sint32;

typedef void (*CopyFunc)(Uint8 *block, const Uint8 *src, Sint32 pitch);

typedef struct {
    CopyFunc copy[4];
} MotionCopy;

void MPVAMC_OneRef1Byte(Uint8 *block, const Uint8 *src, Sint32 pitch);
void MPVAMC_OneRef1Word(Uint8 *block, const Uint8 *src, Sint32 pitch);
void MPVAMC_OneRef1Long(Uint8 *block, const Uint8 *src, Sint32 pitch);

static const CopyFunc by_alignment[4] = {
    MPVAMC_OneRef1Long, MPVAMC_OneRef1Byte, MPVAMC_OneRef1Word, MPVAMC_OneRef1Byte,
};

void MPVMC_Init(MotionCopy *mc)
{
    mc->copy[0] = by_alignment[0];
    mc->copy[1] = by_alignment[1];
    mc->copy[2] = by_alignment[2];
    mc->copy[3] = by_alignment[3];
}
