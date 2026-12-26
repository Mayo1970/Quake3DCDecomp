typedef struct NGmdmcfg {
    int (*getc)(void);
    int arg;
} NGmdmcfg;

typedef struct DialCfg DialCfg;

int g_8c10f8e8 = 0;
int g_8c10f8ec = 0;
int (*g_8c10f8f0)(void) = 0;
int g_8c10f8f4 = 0;
int fn_8c0d74c4(NGmdmcfg *);
int fn_8c0d6f9a(NGmdmcfg *);
int fn_8c0d7604(DialCfg *c);
int fn_8c0d83da(void);
int fn_8c0d864c(void);
int fn_8c0d8694(int);

int fn_8c0c506c(NGmdmcfg *cfg)
{
    int err;

    if (g_8c10f8e8) {
        return -10038;
    }
    g_8c10f8f0 = cfg->getc;
    g_8c10f8f4 = cfg->arg;
    err = fn_8c0d74c4(cfg);
    if (err == 0) {
        err = fn_8c0d6f9a(cfg);
        if (err == 0) {
            g_8c10f8e8 = 1;
        }
    }
    return err;
}

int fn_8c0c50b4(DialCfg *c)
{
    int err;

    if (!g_8c10f8e8) {
        return -10005;
    }
    if (g_8c10f8ec) {
        return -10004;
    }
    err = fn_8c0d7604(c);
    if (err >= 0) {
        g_8c10f8ec = 1;
    }
    return err;
}

int fn_8c0c50f0(int *out)
{
    int err;
    int r;

    if (!g_8c10f8ec) {
        *out = 0;
        return -10006;
    }
    switch (err = fn_8c0d83da()) {
    case 10004:
        *out = fn_8c0d864c();
        g_8c10f8ec = 0;
        return err;
        break;
    default:
        if (err < 0) {
            r = fn_8c0d8694(0);
            if (r) {
                *out = g_8c10f8f0();
                fn_8c0d8694(*out);
            } else {
                *out = 0;
            }
            g_8c10f8ec = 0;
        } else {
            *out = 0;
        }
        return err;
    }
}
