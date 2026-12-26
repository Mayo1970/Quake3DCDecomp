/* sh4zam asserts only in debug builds. */
#undef assert
#define assert(e) ((void)0)
#ifndef static_assert
#define static_assert _Static_assert
#endif
