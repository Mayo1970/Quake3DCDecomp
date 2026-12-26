/* The port has no C library. This is all that sh4zam's headers use of math.h. */
#ifndef PORT_SHIM_MATH_H
#define PORT_SHIM_MATH_H
#define FP_NAN 0
#define FP_INFINITE 1
#define FP_ZERO 2
#define FP_SUBNORMAL 3
#define FP_NORMAL 4
#define INFINITY __builtin_inff()
#define NAN __builtin_nanf("")
#endif
