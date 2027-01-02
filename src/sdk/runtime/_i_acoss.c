/* Hitachi SH C runtime (sh4nlfzn) arc cosine kernel. */

extern const float _HLFPAIS;
float _in_asins(float x);

float _in_acoss(float x)
{
    return _HLFPAIS - _in_asins(x);
}
