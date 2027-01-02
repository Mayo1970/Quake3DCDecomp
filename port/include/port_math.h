/* sh4zam for the units: port/tools/mathrules.py includes this in each unit that does float math. */
#ifndef PORT_MATH_H
#define PORT_MATH_H

/* The units declare size_t, bool and the memory functions themselves, so sh4zam gets them under other names. */
#define size_t port_size_t
#define memcpy __builtin_memcpy
#define memset __builtin_memset
#define memmove __builtin_memmove
#include <sh4zam/shz_scalar.h>
#include <sh4zam/shz_trig.h>
#include <sh4zam/shz_vector.h>
#include <sh4zam/shz_matrix.h>
#include <sh4zam/shz_xmtrx.h>
#undef size_t
#undef memcpy
#undef memset
#undef memmove
#undef bool
#undef true
#undef false
#undef NULL
#undef offsetof
#undef assert
#undef static_assert

#define PORT_VEC3(v) shz_vec3_init((v)[0], (v)[1], (v)[2])
/* The value is complete before the first store, so the target can also be an operand. */
#define PORT_STORE3(v, value) \
    ({ const shz_vec3_t port_v = (value); (v)[0] = port_v.x; (v)[1] = port_v.y; (v)[2] = port_v.z; })
/* v[0] * axis[0] + v[1] * axis[1] + v[2] * axis[2] */
#define PORT_AXES(v, axis) \
    shz_vec3_add(shz_vec3_add(shz_vec3_scale(PORT_VEC3((axis)[0]), (v)[0]), \
                              shz_vec3_scale(PORT_VEC3((axis)[1]), (v)[1])), \
                 shz_vec3_scale(PORT_VEC3((axis)[2]), (v)[2]))

/* 1 while XMTRX holds the product of the GL matrices. Code that changes XMTRX clears it. */
extern int dcgl_xmtrxValid;
#define PORT_XMTRX_CHANGED() (dcgl_xmtrxValid = 0)

/* sh4zam's apply, ortho and frustum routines leave FPSCR.FR inverted. longjmp and the fiber server need it clear,
   so use this after the last use of XMTRX, or prefer the apply_reverse routines, which restore it. */
#define PORT_SWAP_BANKS() \
    __asm__ __volatile__("frchg" : : : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", \
                         "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15")

/* SHC's float intrinsics. */
PORT_INLINE void _builtin_fsca(long angle, float *sinv, float *cosv)
{
    const shz_sincos_t sc = shz_sincosu16(angle);

    *sinv = sc.sin;
    *cosv = sc.cos;
}

PORT_INLINE float _builtin_fsrra(float x)
{
    return shz_inv_sqrtf_fsrra(x);
}

PORT_INLINE float _builtin_sqrtf(float x)
{
    return shz_sqrtf_fsrra_safe(x);
}

PORT_INLINE float _builtin_fabsf(float x)
{
    return shz_fabsf(x);
}

PORT_INLINE void _builtin_ftrv(float *from, float *to)
{
    const shz_vec4_t v = shz_xmtrx_transform_vec4(shz_vec4_init(from[0], from[1], from[2], from[3]));

    to[0] = v.x;
    to[1] = v.y;
    to[2] = v.z;
    to[3] = v.w;
}

#endif
