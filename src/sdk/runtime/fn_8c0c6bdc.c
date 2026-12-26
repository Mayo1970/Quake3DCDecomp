/* Hitachi SH C runtime (sh4nlfzn): two-argument arc tangent kernel; adds pi with y's sign when x's sign bit is
   set. The member name is unknown. */

extern const float _PAIS;
extern const float _NPAIS;
float _in_atans(float x);

float fn_8c0c6bdc(float y, float x)
{
    float r;

    r = _in_atans(y / x);
    if (*(unsigned long *)&x & 0x80000000) {
        if (*(unsigned long *)&y & 0x80000000)
            r = _NPAIS + r;
        else
            r = _PAIS + r;
    }
    return r;
}
