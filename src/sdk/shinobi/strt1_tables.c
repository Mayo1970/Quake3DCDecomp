/* Shinobi strt1: the section address tables that syStart reads; assembly in the SDK. The linker makes the bounds.
   Their names follow the CodeWarrior build of strt1, which has none for G0 and the INIT and END sections. */
extern char _START_D[], _START_D32[], _START_R[], _END_R[], _START_R32[], _END_R32[], _START_B[],
    _END_B[], _START_B32[], _END_B32[], _START_DSG_INIT_[], _END_DSG_INIT_[], _START_DSG_END_[],
    _END_DSG_END_[], _START_D_INIT_[], _END_D_INIT_[], _START_D_END_[], _END_D_END_[],
    _START_DSGLH[], _END_DSGLH[], _START_DSGLE[], _END_DSGLE[], _START_DSG[], _START_DSG32[],
    _START_RSG[], _END_RSG[], _START_RSG32[], _END_RSG32[], _START_BSG[], _END_BSG[],
    _START_BSG32[], _END_BSG32[], _START_G0[], _START_PSGSFD00_LCF[], _START_PSGSFD01_LCF[],
    _START_PSGSFD02_LCF[], _START_PSGSFD03_LCF[], _START_PSGSFD04_LCF[], _START_PSGSFD05_LCF[],
    _START_PSGSFD06_LCF[], _START_PSGSFD07_LCF[], _START_PSGSFD08_LCF[], _START_PSGSFD09_LCF[],
    _START_PSGSFD10_LCF[], _START_PSGSFD11_LCF[], _START_PSGSFD12_LCF[], _START_PSGSFD13_LCF[],
    _START_PSGSFD14_LCF[], _START_PSGSFD15_LCF[], _END_PSGSFD00_LCF[], _END_PSGSFD01_LCF[],
    _END_PSGSFD02_LCF[], _END_PSGSFD03_LCF[], _END_PSGSFD04_LCF[], _END_PSGSFD05_LCF[],
    _END_PSGSFD06_LCF[], _END_PSGSFD07_LCF[], _END_PSGSFD08_LCF[], _END_PSGSFD09_LCF[],
    _END_PSGSFD10_LCF[], _END_PSGSFD11_LCF[], _END_PSGSFD12_LCF[], _END_PSGSFD13_LCF[],
    _END_PSGSFD14_LCF[], _END_PSGSFD15_LCF[];

/* Initial values lie in D and DSG on the disc; R and RSG are their places in RAM. */
void *const _D_ROM = _START_D;
void *const _D32_ROM = _START_D32;
void *const _D_BGN = _START_R;
void *const _D4_END = _END_R;
void *const _D32_BGN = _START_R32;
void *const _D_END = _END_R32;
void *const _B_BGN = _START_B;
void *const _B4_END = _END_B;
void *const _B32_BGN = _START_B32;
void *const _B_END = _END_B32;
void *const _PRESG_BGN = _START_DSG_INIT_;
void *const _PRESG_END = _END_DSG_INIT_;
void *const _POSTSG_BGN = _START_DSG_END_;
void *const _POSTSG_END = _END_DSG_END_;
void *const _PRE_BGN = _START_D_INIT_;
void *const _PRE_END = _END_D_INIT_;
void *const _POST_BGN = _START_D_END_;
void *const _POST_END = _END_D_END_;

#pragma section SG
void *const _DSGLH_BGN = _START_DSGLH;
void *const _DSGLH_END = _END_DSGLH;
void *const _DSGLE_BGN = _START_DSGLE;
void *const _DSGLE_END = _END_DSGLE;
void *const _DSG_ROM = _START_DSG;
void *const _DSG32_ROM = _START_DSG32;
void *const _DSG_BGN = _START_RSG;
void *const _DSG4_END = _END_RSG;
void *const _DSG32_BGN = _START_RSG32;
void *const _DSG_END = _END_RSG32;
void *const _BSG_BGN = _START_BSG;
void *const _BSG4_END = _END_BSG;
void *const _BSG32_BGN = _START_BSG32;
void *const _BSG_END = _END_BSG32;
void *const _G0_BGN = _START_G0;
void *const _START_PSGSFD00 = _START_PSGSFD00_LCF;
void *const _START_PSGSFD01 = _START_PSGSFD01_LCF;
void *const _START_PSGSFD02 = _START_PSGSFD02_LCF;
void *const _START_PSGSFD03 = _START_PSGSFD03_LCF;
void *const _START_PSGSFD04 = _START_PSGSFD04_LCF;
void *const _START_PSGSFD05 = _START_PSGSFD05_LCF;
void *const _START_PSGSFD06 = _START_PSGSFD06_LCF;
void *const _START_PSGSFD07 = _START_PSGSFD07_LCF;
void *const _START_PSGSFD08 = _START_PSGSFD08_LCF;
void *const _START_PSGSFD09 = _START_PSGSFD09_LCF;
void *const _START_PSGSFD10 = _START_PSGSFD10_LCF;
void *const _START_PSGSFD11 = _START_PSGSFD11_LCF;
void *const _START_PSGSFD12 = _START_PSGSFD12_LCF;
void *const _START_PSGSFD13 = _START_PSGSFD13_LCF;
void *const _START_PSGSFD14 = _START_PSGSFD14_LCF;
void *const _START_PSGSFD15 = _START_PSGSFD15_LCF;
void *const _END_PSGSFD00 = _END_PSGSFD00_LCF;
void *const _END_PSGSFD01 = _END_PSGSFD01_LCF;
void *const _END_PSGSFD02 = _END_PSGSFD02_LCF;
void *const _END_PSGSFD03 = _END_PSGSFD03_LCF;
void *const _END_PSGSFD04 = _END_PSGSFD04_LCF;
void *const _END_PSGSFD05 = _END_PSGSFD05_LCF;
void *const _END_PSGSFD06 = _END_PSGSFD06_LCF;
void *const _END_PSGSFD07 = _END_PSGSFD07_LCF;
void *const _END_PSGSFD08 = _END_PSGSFD08_LCF;
void *const _END_PSGSFD09 = _END_PSGSFD09_LCF;
void *const _END_PSGSFD10 = _END_PSGSFD10_LCF;
void *const _END_PSGSFD11 = _END_PSGSFD11_LCF;
void *const _END_PSGSFD12 = _END_PSGSFD12_LCF;
void *const _END_PSGSFD13 = _END_PSGSFD13_LCF;
void *const _END_PSGSFD14 = _END_PSGSFD14_LCF;
void *const _END_PSGSFD15 = _END_PSGSFD15_LCF;
/* The sizes of the PSGSFD sections. Only the intro has the video decoder, so the game leaves them empty. */
#ifdef INTRO
const unsigned long _SIZE_PSGSFD00 = 6610;
const unsigned long _SIZE_PSGSFD01 = 1582;
const unsigned long _SIZE_PSGSFD02 = 24576;
#else
const unsigned long _SIZE_PSGSFD00 = 0;
const unsigned long _SIZE_PSGSFD01 = 0;
const unsigned long _SIZE_PSGSFD02 = 0;
#endif
const unsigned long _SIZE_PSGSFD03 = 0;
const unsigned long _SIZE_PSGSFD04 = 0;
const unsigned long _SIZE_PSGSFD05 = 0;
const unsigned long _SIZE_PSGSFD06 = 0;
const unsigned long _SIZE_PSGSFD07 = 0;
const unsigned long _SIZE_PSGSFD08 = 0;
const unsigned long _SIZE_PSGSFD09 = 0;
const unsigned long _SIZE_PSGSFD10 = 0;
const unsigned long _SIZE_PSGSFD11 = 0;
const unsigned long _SIZE_PSGSFD12 = 0;
const unsigned long _SIZE_PSGSFD13 = 0;
const unsigned long _SIZE_PSGSFD14 = 0;
const unsigned long _SIZE_PSGSFD15 = 0;
