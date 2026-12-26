/* Hitachi SH C runtime (sh4nlfzn) arc cosine kernel. The member name is unknown. */

extern const float _HLFPAIS;
float _in_asins(float x);

float fn_8c0c6bc0(float x)
{
    return _HLFPAIS - _in_asins(x);
}
