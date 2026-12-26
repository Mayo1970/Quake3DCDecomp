/* Checks of the calling convention and layout that the units expect. test_abi.py links them with the
   units' own printf code and runs them in the SH-4 interpreter. */
int sprintf(char *s, const char *fmt, ...);
int vsprintf(char *s, const char *fmt, char *ap);
int sscanf(const char *s, const char *fmt, ...);

volatile int errno;
int zero;
float third = 1.0f / 3;

struct vec { float x, y, z; };

int print_ints(char *out) { return sprintf(out, "%d %d %d %d %d %u %x", 1, -2, 3, 4, 5, 6u, 0xbeef); }
int print_mixed(char *out) { return sprintf(out, "%s %d %f %c %5.2f|%-4d|%04d", "abc", 7, 1.5f, 'z', -2.25f, 8, 9); }
int print_floats(char *out)
{
    return sprintf(out, "%f %g %e %.3f %.0f", 0.1f, 100000.0f, 12345.678f, third, 2.5f);
}

__attribute__((noinline)) static int pass_on(char *out, const char *fmt, ...)
{
    char *ap;

    PORT_VA_START(ap, fmt);
    return vsprintf(out, fmt, ap);
}
int print_passed_on(char *out) { return pass_on(out, "%s=%f,%i", "x", 0.5f, 42); }

int scan(int *v)
{
    float f = 0;
    int n = sscanf("12 -7 2.5 word", "%d %d %f %s", &v[0], &v[1], &f, (char *)&v[3]);
    v[2] = (int)(f * 1000);
    return n;
}

__attribute__((noinline)) static struct vec twice(int a, struct vec v, int b)
{
    v.x *= 2;
    v.y += a;
    v.z += b;
    return v;
}
int structs(int *out)
{
    struct vec v = {1, 2, 3};
    v = twice(10, v, 20);
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
    return out[0];
}

int divide_by_zero(void) { return 7 / zero; }
unsigned divide_unsigned_by_zero(void) { return 7u / (unsigned)zero; }

/* sine and cosine of 30 degrees, a square root and its reciprocal, each times 1000 */
int maths(int *out)
{
    float s, c;

    _builtin_fsca(65536 / 12, &s, &c);
    out[0] = s * 1000;
    out[1] = c * 1000;
    out[2] = _builtin_sqrtf(third * 27) * 1000;
    out[3] = _builtin_fsrra(third * 12) * 1000;
    out[4] = _builtin_fabsf(-third) * 1000;
    return 0;
}

int lock(char *byte) { return _builtin_tas(byte) * 10 + _builtin_tas(byte); }
int sizes(void) { return sizeof(double) * 100 + sizeof(long double) * 10 + sizeof(enum { ONE }); }
