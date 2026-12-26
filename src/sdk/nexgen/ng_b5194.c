typedef struct NGdialcfg NGdialcfg;
typedef struct NGacct NGacct;

extern int g_8c10f8e8;
extern int g_8c10f8ec;
int fn_8c0d85d8(void);
void fn_8c0d85ec(void);
void fn_8c0d7414(void);
int fn_8c0d701c(NGdialcfg *cfg);
int fn_8c0d70a8(NGdialcfg *cfg);
int fn_8c0d7172(int idx, NGacct *acct);
int fn_8c0d72a6(int idx, NGacct *acct);
void fn_8c0d73e0(void);
int fn_8c0d73f6(void);

void fn_8c0c5194(void)
{
    if (g_8c10f8ec) {
        fn_8c0d85d8();
        g_8c10f8ec = 0;
    }
}

void fn_8c0c51b0(void)
{
    if (g_8c10f8e8) {
        fn_8c0d85ec();
        fn_8c0d7414();
        g_8c10f8ec = 0;
        g_8c10f8e8 = 0;
    }
}

int fn_8c0c51d6(NGdialcfg *cfg)
{
    return fn_8c0d701c(cfg);
}

int fn_8c0c51dc(NGdialcfg *cfg)
{
    return fn_8c0d70a8(cfg);
}

int fn_8c0c51e2(int idx, NGacct *acct)
{
    return fn_8c0d7172(idx, acct);
}

int fn_8c0c51e8(int idx, NGacct *acct)
{
    return fn_8c0d72a6(idx, acct);
}

void fn_8c0c51ee(void)
{
    fn_8c0d73e0();
}

int fn_8c0c51f4(void)
{
    return fn_8c0d73f6();
}
