/* cg_consolecmds.c; the DC build has four local players and adds every command with Cmd_AddCommand. */
#define NULL ((void *)0)
#define MAX_SPLIT 4
#define CA_ACTIVE 9

typedef struct {
    int infoValid;
    char name[0x364 - 4];
} clientInfo_t;

typedef struct {
    char pad[0x1984];
    clientInfo_t clientinfo[MAX_SPLIT];
} cgs_t;

typedef struct {
    int pad0;
    int state;
    char pad1[0xcc0 - 8];
} localClient_t;

typedef struct {
    char pad[0x9e790];
    localClient_t local[MAX_SPLIT];
} clientStatic_t;

typedef struct {
    char *cmd;
    void (*function)(void);
} consoleCommand_t;

extern cgs_t g_8c17d7a0;
extern clientStatic_t g_8c232be0;

int fn_8c03fb5a(void);
int fn_8c03fb72(void);
void Cmd_ArgvBuffer(int arg, char *buffer, int bufferLength);
void Cmd_ArgsBuffer(char *buffer, int bufferLength);
char *Cmd_Argv(int arg);
int atoi(const char *s);
char *va(char *format, ...);
void Cbuf_AddText(const char *text);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void fn_8c04d614(localClient_t *client, const char *cmd);
void Com_Printf(const char *fmt, ...);
void Cmd_AddCommand(const char *cmd, void (*function)(void));

void CG_TargetCommand_f(void)
{
    int targetNum;
    char test[4];

    targetNum = fn_8c03fb5a();
    if (!targetNum) {
        return;
    }

    Cmd_ArgvBuffer(1, test, 4);
    Cbuf_AddText(va("gc %i %i", targetNum, atoi(test)));
}

void CG_TellTarget_f(void)
{
    int clientNum;
    char command[128];
    char message[128];
    int i, local;

    clientNum = fn_8c03fb5a();
    if (clientNum == -1) {
        return;
    }

    Cmd_ArgsBuffer(message, 128);
    Com_sprintf(command, 128, "tell %i %s", clientNum, message);
    local = 0;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (g_8c232be0.local[i].state == CA_ACTIVE) {
            local = i;
            break;
        }
    }
    fn_8c04d614(&g_8c232be0.local[local], command);
}

void CG_TellAttacker_f(void)
{
    int clientNum;
    char command[128];
    char message[128];
    int i, local;

    clientNum = fn_8c03fb72();
    if (clientNum == -1) {
        return;
    }

    Cmd_ArgsBuffer(message, 128);
    Com_sprintf(command, 128, "tell %i %s", clientNum, message);
    local = 0;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (g_8c232be0.local[i].state == CA_ACTIVE) {
            local = i;
            break;
        }
    }
    fn_8c04d614(&g_8c232be0.local[local], command);
}

void CG_Who_f(void)
{
    int i;
    char *name;

    for (i = 0; i < MAX_SPLIT; i++) {
        if (g_8c17d7a0.clientinfo[i].infoValid) {
            name = g_8c17d7a0.clientinfo[i].name;
        } else {
            name = "";
        }
        Com_Printf("^5Player %d: ^7%s\n", i + 1, name);
    }
}

void CG_SayTo_f(void)
{
    char *cmd;
    int clientNum;
    char command[128];
    char message[128];
    int i, local;

    cmd = Cmd_Argv(0);
    if (*cmd == '\\') {
        cmd++;
    }
    clientNum = cmd[3] - '1';
    if (clientNum < 0 || clientNum > 3 || cmd[4] != '\0') {
        return;
    }

    Cmd_ArgsBuffer(message, 128);
    Com_sprintf(command, 128, "tell %i %s", clientNum, message);
    local = 0;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (g_8c232be0.local[i].state == CA_ACTIVE) {
            local = i;
            break;
        }
    }
    fn_8c04d614(&g_8c232be0.local[local], command);
}

consoleCommand_t commands[] = {
    { "!tell_target", CG_TellTarget_f },
    { "!tell_attacker", CG_TellAttacker_f },
    { "!say", NULL },
    { "!say_team", NULL },
    { "!who", CG_Who_f },
    { "!say1", CG_SayTo_f },
    { "!say2", CG_SayTo_f },
    { "!say3", CG_SayTo_f },
    { "!say4", CG_SayTo_f },
    { "tcmd", CG_TargetCommand_f },
    { "kill", NULL },
    { "give", NULL },
    { "god", NULL },
    { "notarget", NULL },
    { "noclip", NULL },
    { "team", NULL },
    { "follow", NULL },
    { "vote", NULL },
    { "callvote", NULL }
};

void CG_InitConsoleCommands(void)
{
    int i;

    for (i = 0; (unsigned int)i < sizeof(commands) / sizeof(commands[0]); i++) {
        Cmd_AddCommand(commands[i].cmd, commands[i].function);
    }
}
