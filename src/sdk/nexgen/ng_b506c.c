typedef struct NGmdmcfg {
    int (*getc)(void);
    int arg;
} NGmdmcfg;

typedef struct DialCfg DialCfg;

int signupReady = 0;
int signupRunning = 0;
int (*signupTextAlloc)(void) = 0;
int signupTextFree = 0;
int Signup_Init(NGmdmcfg *);
int FlashCfg_Init(NGmdmcfg *);
int Signup_Start(DialCfg *c);
int Signup_Run(void);
int Signup_GetResult(void);
int Signup_GetErrorText(int);

int NG_SignupInit(NGmdmcfg *cfg)
{
    int err;

    if (signupReady) {
        return -10038;
    }
    signupTextAlloc = cfg->getc;
    signupTextFree = cfg->arg;
    err = Signup_Init(cfg);
    if (err == 0) {
        err = FlashCfg_Init(cfg);
        if (err == 0) {
            signupReady = 1;
        }
    }
    return err;
}

int NG_SignupStart(DialCfg *c)
{
    int err;

    if (!signupReady) {
        return -10005;
    }
    if (signupRunning) {
        return -10004;
    }
    err = Signup_Start(c);
    if (err >= 0) {
        signupRunning = 1;
    }
    return err;
}

int NG_SignupPoll(int *out)
{
    int err;
    int r;

    if (!signupRunning) {
        *out = 0;
        return -10006;
    }
    switch (err = Signup_Run()) {
    case 10004:
        *out = Signup_GetResult();
        signupRunning = 0;
        return err;
        break;
    default:
        if (err < 0) {
            r = Signup_GetErrorText(0);
            if (r) {
                *out = signupTextAlloc();
                Signup_GetErrorText(*out);
            } else {
                *out = 0;
            }
            signupRunning = 0;
        } else {
            *out = 0;
        }
        return err;
    }
}
