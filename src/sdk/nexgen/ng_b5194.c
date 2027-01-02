typedef struct NGdialcfg NGdialcfg;
typedef struct NGacct NGacct;

extern int signupReady;
extern int signupRunning;
int Signup_Cancel(void);
void Signup_Shutdown(void);
void FlashCfg_Shutdown(void);
int FlashCfg_GetDial(NGdialcfg *cfg);
int FlashCfg_SetDial(NGdialcfg *cfg);
int FlashCfg_GetAccount(int idx, NGacct *acct);
int FlashCfg_SetAccount(int idx, NGacct *acct);
void FlashCfg_Reload(void);
int FlashCfg_Save(void);

void NG_SignupStop(void)
{
    if (signupRunning) {
        Signup_Cancel();
        signupRunning = 0;
    }
}

void NG_SignupShutdown(void)
{
    if (signupReady) {
        Signup_Shutdown();
        FlashCfg_Shutdown();
        signupRunning = 0;
        signupReady = 0;
    }
}

int NG_GetDialConfig(NGdialcfg *cfg)
{
    return FlashCfg_GetDial(cfg);
}

int NG_SetDialConfig(NGdialcfg *cfg)
{
    return FlashCfg_SetDial(cfg);
}

int NG_GetAccount(int idx, NGacct *acct)
{
    return FlashCfg_GetAccount(idx, acct);
}

int NG_SetAccount(int idx, NGacct *acct)
{
    return FlashCfg_SetAccount(idx, acct);
}

void NG_ReloadConfig(void)
{
    FlashCfg_Reload();
}

int NG_SaveConfig(void)
{
    return FlashCfg_Save();
}
