/* Hitachi SH C runtime member consts: float constants. The code reads all of them as float; NaN and the
   infinities are bit patterns here because C89 has no constant for them. */
#ifdef INTRO
#define PAI 3.1415929f /* this older version is one bit above the nearest float */
#else
#define PAI 3.14159265f
#endif

const unsigned long _IFNANS = 0x7f800001;
const float _IFZEROS = 0.0f;
const unsigned long _IFINFS = 0x7f800000;
const float _IFONES = 1.0f;
const float _HALFS = 0.5f;
const float _QUOTS = 0.25f;
const float _TWOS = 2.0f;
const float _FOURS = 4.0f;
const float _PAIS = PAI;
const float _2PAIS = 6.28318531f;
const float _HLFPAIS = 1.57079633f;
const float _QUOPAIS = 0.785398163f;
const float _LOGE2S = 0.693147181f;
const float _NIFZEROS = -0.0f;
const unsigned long _NIFINFS = 0xff800000;
const float _NIFONES = -1.0f;
const float _NHALFS = -0.5f;
const float _NQUOTS = -0.25f;
const float _NTWOS = -2.0f;
const float _NFOURS = -4.0f;
const float _NPAIS = -PAI;
const float _N2PAIS = -6.28318531f;
const float _NHLFPAIS = -1.57079633f;
const float _NQUOPAIS = -0.785398163f;
const float _NLOGE2S = -0.693147181f;
