/* cl_main.c; DC split-screen client: each local player has its own cl and clc in
   cls.locals[]. A demo is read whole into memory, then played from there. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define ERR_DROP 1
#define MAX_RELIABLE_COMMANDS 64

typedef int qboolean;

#define strcmp _builtin_strcmp

typedef struct {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct {
    qboolean allowoverflow;
    qboolean overflowed;
    unsigned char *data;
    int maxsize;
    int cursize;
    int readcount;
    int bit;
} msg_t;

typedef struct {
    int type;
    unsigned char ip[4];
    unsigned short port;
} netadr_t;

typedef struct {
    char pad0[8];
    netadr_t remoteAddress;
} netchan_t;

typedef struct {
    netadr_t adr;
    int start;
    int time;
    char info[1024];
} ping_t;

typedef struct {
    char pad0[524];
    int serverTime;
    char pad528[28];
    int clientNum;
    char pad560[1944];
    void *snapshots;
} clientActive_t;

typedef struct {
    int lastPacketSentTime;
    int lastPacketTime;
    netadr_t serverAddress;
    int connectTime;
    int connectPacketCount;
    char serverMessage[32];
    int challenge;
    int reliableSequence;
    int reliableAcknowledge;
    char reliableCommands[MAX_RELIABLE_COMMANDS][1024];
    int serverMessageSequence;
    char pad1004c[0x20050 - 0x1004c];
    netchan_t netchan;
    char pad20064[0x24078 - 0x20064];
} clientConnection_t;

typedef struct {
    int localNum;
    int state;
    int viewport;
    int lastView;
    char pad16[3160];
    cvar_t *cl_run;
    cvar_t *cl_lookspring;
    cvar_t *cl_joystickx;
    cvar_t *cl_joysticky;
    cvar_t *cl_triggerr;
    cvar_t *cl_triggerl;
    cvar_t *cl_mousex;
    cvar_t *cl_mousey;
    cvar_t *cl_invertmouse;
    cvar_t *name;
    cvar_t *model;
    cvar_t *color;
    cvar_t *handicap;
    cvar_t *sex;
    cvar_t *cg_crosshair;
    cvar_t *cg_thirdperson;
    cvar_t *cg_statusbar;
    cvar_t *cg_messages;
    cvar_t *cg_autoswitch;
    cvar_t *cg_jumppack;
    clientActive_t *cl;
    clientConnection_t *clc;
} localClient_t;

typedef struct {
    int keyCatchers;
    int activeLocal;
    int pausetime;
    char servername[128];
    qboolean rendererStarted;
    qboolean uiStarted;
    qboolean cgameStarted;
    int framecount;
    int frametime;
    int realtime;
    int numglobalservers;
    int maxglobalservers;
    netadr_t *globalServers;
    netadr_t updateServer;
    netadr_t authorizeServer;
    char updateChallenge[1024];
    char updateInfoString[1024];
    int localServer;
    int demoplaying;
    int demoCompleted;
    int firstDemoFrameSkipped;
    void *demofile;
    unsigned char *demoPos;
    unsigned char *demoEnd;
    int timeDemoFrames;
    int timeDemoStart;
    char pad2284[4];
    int serverId;
    char pad2292[0x9e77c - 2292];
    int ports[4];
    int splitscreen;
    localClient_t locals[4];
} clientStatic_t;

extern clientStatic_t cls;
extern cvar_t *cl_timedemo;
extern cvar_t *com_cl_running;
extern char uiCommonShaders[];
extern cvar_t *cl_shownet;
extern cvar_t *cl_showSend;
extern cvar_t *cl_timeNudge;
extern cvar_t *cl_showTimeDelta;
extern cvar_t *cl_cheats;
extern ping_t cl_pinglist[10];
extern cvar_t *cl_paused;
extern int cvar_modifiedFlags;
extern int netchanQport;

void *memset(void *s, int c, unsigned long n);
unsigned long strlen(const char *s);
void *Com_Memcpy(void *dst, const void *src, int n);
void Com_Error(int code, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
void *Hunk_Alloc(int size, const char *name);
void Hunk_Clear(void);
void Hunk_ClearToMark(void);
void Hunk_SetMark(void);
int Cmd_Argc(void);
char *Cmd_Argv(int arg);
void Cvar_Set(const char *name, const char *value);
int FS_ReadFile(const char *qpath, void **buffer);
int FS_FreeFile(void *buffer);
int FS_LoadZipFile(const char *name);
void FS_UnloadZipFile(const char *name);
void CM_ClearMap(void);
void S_BeginRegistration(void);
void RE_Shutdown(void);
void RE_BeginRegistration(void);
void MSG_Init(msg_t *buf, unsigned char *data, int length);
int Sys_Milliseconds(void);
void CL_ParseServerMessage(localClient_t *lc, msg_t *msg);
void Con_SetEnabled(int a);
void UI_SetActiveMenu(int a, int b);
void UI2_RegisterShaders(char *a);
void DC_VmuShutdown(void);
void DC_ClearVmuImages(void);
void IMF_Shutdown(void);
void RE_SetLowCurveDetail(int a);
void DC_StopCDTrack(void);
void S_StopAllSounds(void);
void CL_WritePacket(localClient_t *lc);
void Key_SetLocalNum(int a, int b);
void CL_DisconnectAll(void);
void Com_Printf(const char *fmt, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(char *format, ...);
int atoi(const char *s);
int rand(void);
int Q_stricmp(const char *s1, const char *s2);
int Q_stricmpn(const char *s1, const char *s2, int n);
char *Cmd_Args(void);
void Cmd_TokenizeString(const char *text);
void Cmd_AddCommand(const char *cmd_name, void (*function)(void));
cvar_t *Cvar_Get(const char *name, const char *value, int flags);
int Cvar_VariableIntegerValue(const char *name);
char *Info_ValueForKey(const char *s, const char *key);
void Info_SetValueForKey(char *s, const char *key, const char *value);
short ShortSwap(int l);
int NET_StringToAdr(const char *s, netadr_t *a);
int NET_CompareAdr(netadr_t *a, netadr_t *b);
int NET_CompareBaseAdr(netadr_t *a, netadr_t *b);
char *NET_AdrToString(netadr_t *a);
void NET_OutOfBandPrint(int sock, netadr_t *adr, const char *format, ...);
void Netchan_Setup(int sock, netchan_t *chan, netadr_t *adr, int qport);
int Netchan_Process(netchan_t *chan, msg_t *msg);
void MSG_BeginReading(msg_t *sb);
int MSG_ReadLong(msg_t *sb);
char *MSG_ReadString(msg_t *sb);
char *MSG_ReadStringLine(msg_t *sb);
void Cvar_UserinfoForPlayer(int localNum, char *info);
void RE_BeginFrame(int viewport);
void RE_EndFrame(int a);
void CG_DrawActiveFrame(int a, int serverTime);
void UI_Refresh(void);
void Con_DrawSolidConsole(void);
void CG_DrawTourneyScoreboard(void);
void CL_SetCGameTime(localClient_t *lc);
void CL_SendCmd(localClient_t *lc);
void S_Update(void);
void S_Init(void);
void RegisterCvars(void);
void G_RegisterCvars(void);
void UI2_LoadPresets(void);
void RE_LoadShaderFiles(void);

void CL_FlushMemory(void) {
    int i;

    Con_SetEnabled(0);
    cls.cgameStarted = qfalse;
    if (cls.uiStarted) {
        UI_SetActiveMenu(0, 0);
        cls.uiStarted = qfalse;
    }
    if (cls.rendererStarted) {
        RE_Shutdown();
        cls.rendererStarted = qfalse;
    }
    CM_ClearMap();
    DC_VmuShutdown();
    DC_ClearVmuImages();
    IMF_Shutdown();
    S_BeginRegistration();
    FS_UnloadZipFile(NULL);
    for (i = 0; i < 4; i++) {
        if (cls.locals[i].state > 2) {
            break;
        }
    }
    if (i >= 4) {
        Hunk_Clear();
    } else {
        Hunk_ClearToMark();
    }
}

void CL_StartHunkUsers(void) {
    if (!cls.rendererStarted) {
        cls.rendererStarted = qtrue;
        FS_LoadZipFile("system/system.zip");
        RE_BeginRegistration();
        UI2_RegisterShaders(uiCommonShaders);
        FS_UnloadZipFile("system/system.zip");
    }
    if (!cls.uiStarted) {
        cls.uiStarted = qtrue;
    }
}

void CL_AllocLocalClient(localClient_t *lc) {
    lc->cl = Hunk_Alloc(2508, "cl");
    lc->clc = Hunk_Alloc(0x24078, "clc");
    if (!cls.localServer) {
        lc->cl->snapshots = Hunk_Alloc(16512, "clsnaps");
    }
}

void CL_AddReliableCommand(localClient_t *lc, const char *cmd) {
    clientConnection_t *clc;

    clc = lc->clc;
    if (clc->reliableSequence - clc->reliableAcknowledge > MAX_RELIABLE_COMMANDS) {
        Com_Error(ERR_DROP, "Client command overflow");
    }
    clc->reliableSequence++;
    Q_strncpyz(clc->reliableCommands[clc->reliableSequence & (MAX_RELIABLE_COMMANDS - 1)], cmd,
               sizeof(clc->reliableCommands[0]));
}

void CL_DemoCompleted(void) {
    int time;

    if (cls.demoCompleted) {
        return;
    }
    cls.demoCompleted = qtrue;
    if (cl_timedemo && cl_timedemo->integer) {
        time = Sys_Milliseconds() - cls.timeDemoStart;
        if (time > 0) {
            Com_DPrintf("%i frames, %3.1f seconds: %3.1f fps\n", cls.timeDemoFrames,
                        time / 1000.0f, cls.timeDemoFrames * 1000.0f / time);
        }
    }
    UI_SetActiveMenu(9, 0);
}

void CL_ReadDemoMessage(void) {
    int s;
    unsigned char bufData[16384];
    msg_t buf;

    MSG_Init(&buf, bufData, sizeof(bufData));

    if (cls.demoPos + 4 > cls.demoEnd) {
        CL_DemoCompleted();
        return;
    } else {
        Com_Memcpy(&s, cls.demoPos, 4);
        cls.demoPos += 4;
        cls.locals[0].clc->serverMessageSequence = s;

        if (cls.demoPos + 4 > cls.demoEnd) {
            CL_DemoCompleted();
            return;
        }
        Com_Memcpy(&s, cls.demoPos, 4);
        cls.demoPos += 4;
        buf.cursize = s;
        if (buf.cursize == -1 || buf.cursize > buf.maxsize) {
            CL_DemoCompleted();
            return;
        }
        if (cls.demoPos + buf.cursize > cls.demoEnd) {
            CL_DemoCompleted();
            return;
        }
        Com_Memcpy(buf.data, cls.demoPos, buf.cursize);
        cls.demoPos += buf.cursize;
        cls.locals[0].clc->lastPacketTime = cls.realtime;
        buf.readcount = 0;
        CL_ParseServerMessage(&cls.locals[0], &buf);
    }
}

void CL_PlayDemo_f(void) {
    char *arg;
    int len;
    localClient_t *lc;

    if (Cmd_Argc() != 2) {
        return;
    }
    CL_DisconnectAll();
    CL_FlushMemory();
    CL_StartHunkUsers();
    RE_SetLowCurveDetail(0);
    lc = &cls.locals[0];
    cls.splitscreen = 1;
    cls.localServer = 0;
    CL_AllocLocalClient(lc);
    Hunk_SetMark();

    arg = Cmd_Argv(1);
    len = FS_ReadFile(arg, &cls.demofile);
    if (!cls.demofile) {
        Com_Error(ERR_DROP, "couldn't open %s", arg);
    }
    cls.demoplaying = qtrue;
    cls.demoPos = cls.demofile;
    cls.demoEnd = cls.demoPos + len;
    cls.demoCompleted = qfalse;
    cls.firstDemoFrameSkipped = 0;
    lc->state = 6;
    lc->viewport = 0;
    lc->lastView = 1;
    lc->clc->lastPacketTime = 0x7fffffff;
}

void CL_ClearState(localClient_t *lc) {
    void *snapshots;

    DC_StopCDTrack();
    S_StopAllSounds();
    snapshots = lc->cl->snapshots;
    memset(lc->cl, 0, sizeof(*lc->cl));
    lc->cl->snapshots = snapshots;
}

void CL_Disconnect(localClient_t *lc) {
    if (!com_cl_running || !com_cl_running->integer) {
        return;
    }
    if (lc->state >= 6 && !cls.demoplaying) {
        CL_AddReliableCommand(lc, "disconnect");
        CL_WritePacket(lc);
        if (!cls.localServer) {
            CL_WritePacket(lc);
            CL_WritePacket(lc);
            CL_WritePacket(lc);
        }
    }
    if (lc->state > 2) {
        CL_ClearState(lc);
        memset(lc->clc, 0, sizeof(*lc->clc));
    }
    lc->state = 2;
}

void CL_DisconnectAll(void) {
    int i;
    localClient_t *lc;

    lc = cls.locals;
    for (i = 0; i < 4; i++, lc++) {
        CL_Disconnect(lc);
    }
    for (i = 0; i < 4; i++) {
        Key_SetLocalNum(i, 0);
    }
    cls.activeLocal = 0;
    cls.splitscreen = 0;
    cls.localServer = 0;
    cls.serverId = -1;
    if (cls.demofile) {
        FS_FreeFile(cls.demofile);
        cls.demofile = NULL;
        cls.demoplaying = qfalse;
    }
    Cvar_Set("cl_paused", "0");
}

void CL_ForwardCommandToServer(void) {
    char *cmd;
    char string[1024];
    int i;
    int n;

    cmd = Cmd_Argv(0);
    if (cmd[0] == '\\') {
        cmd++;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (cls.locals[i].state == 9) {
            n = i;
            break;
        }
    }
    if (cls.demoplaying || cls.locals[n].state != 9 || *cmd == '+' || *cmd == '-') {
        Com_Printf("Unknown command \"%s\"\n", cmd);
        return;
    }
    if (Cmd_Argc() > 1) {
        Com_sprintf(string, sizeof(string), "%s %s", cmd, Cmd_Args());
    } else {
        Q_strncpyz(string, cmd, sizeof(string));
    }
    CL_AddReliableCommand(&cls.locals[n], string);
}

void CL_RequestMotd(void) {
    char info[1024];

    if (!cls.updateServer.port) {
        if (cls.updateServer.type == 1) {
            return;
        }
        if (!NET_StringToAdr("motd.id-q3a.games.sega.net", &cls.updateServer)) {
            return;
        }
        cls.updateServer.port = ShortSwap(27951);
    }
    Com_sprintf(cls.updateChallenge, sizeof(cls.updateChallenge), "%i", rand());
    info[0] = 0;
    Info_SetValueForKey(info, "challenge", cls.updateChallenge);
    Info_SetValueForKey(info, "renderer", "Dreamcast");
    Info_SetValueForKey(info, "version", "Dreamcast Dreamcast Dreamcast");
    NET_OutOfBandPrint(0, &cls.updateServer, "getmotd \"%s\"\n", info);
}

void CL_RequestAuthorization(void) {
    if (!cls.authorizeServer.port) {
        if (cls.authorizeServer.type == 1) {
            return;
        }
        if (!NET_StringToAdr("authorize.quake3arena.com", &cls.authorizeServer)) {
            return;
        }
        cls.authorizeServer.port = ShortSwap(27952);
    }
    NET_OutOfBandPrint(0, &cls.authorizeServer, "getKeyAuthorize 999 graemedevine0123");
}

void CL_ForwardToServer_f(void) {
    char *args;
    int n;

    if (cls.demoplaying) {
        return;
    }
    if (Cmd_Argc() <= 1) {
        return;
    }
    args = Cmd_Args();
    n = *args - '0';
    if (n >= 0 && n <= 3 && args[1] == ' ') {
        args += 2;
    } else {
        n = 0;
    }
    if (cls.locals[n].state == 9) {
        CL_AddReliableCommand(&cls.locals[n], args);
    }
}

void CL_CheckForResend(localClient_t *lc) {
    char info[1024];

    if (cls.demoplaying) {
        return;
    }
    if (lc->state < 4 || lc->state > 5) {
        return;
    }
    if (cls.realtime - lc->clc->connectTime < 3000) {
        return;
    }
    lc->clc->connectTime = cls.realtime;
    lc->clc->connectPacketCount++;

    switch (lc->state) {
    case 4:
        CL_RequestAuthorization();
        NET_OutOfBandPrint(0, &lc->clc->serverAddress, "getchallenge");
        break;
    case 5:
        Cvar_UserinfoForPlayer(lc->localNum, info);
        Info_SetValueForKey(info, "protocol", va("%i", 43));
        Info_SetValueForKey(info, "qport", va("%i", netchanQport));
        Info_SetValueForKey(info, "challenge", va("%i", lc->clc->challenge));
        NET_OutOfBandPrint(lc->localNum, &lc->clc->serverAddress, "connect \"%s\"", info);
        cvar_modifiedFlags &= ~(4096 << lc->localNum);
        break;
    }
}

void CL_DisconnectPacket(localClient_t *lc, netadr_t *from) {
    if (lc->state != 9) {
        return;
    }
    if (!NET_CompareAdr(from, &lc->clc->netchan.remoteAddress)) {
        return;
    }
    if (cls.realtime - lc->clc->lastPacketTime < 3000) {
        return;
    }
    Com_Error(2, "");
}

void CL_MotdPacket(netadr_t *from) {
    char *challenge;
    char *info;

    if (!NET_CompareAdr(from, &cls.updateServer)) {
        return;
    }
    info = Cmd_Argv(1);
    challenge = Info_ValueForKey(info, "challenge");
    if (strcmp(challenge, cls.updateChallenge)) {
        return;
    }
    Q_strncpyz(cls.updateInfoString, info, sizeof(cls.updateInfoString));
}

void CL_ServersResponsePacket(netadr_t *from, msg_t *msg) {
    int i;
    int numservers;
    unsigned char *buffptr;
    unsigned char *buffend;
    unsigned char ip0[256];
    unsigned char ip1[256];
    unsigned char ip2[256];
    unsigned char ip3[256];
    unsigned short port[256];

    (void)from;
    if (cls.numglobalservers == -1) {
        cls.numglobalservers = 0;
    }

    numservers = 0;
    buffptr = msg->data;
    buffend = buffptr + msg->cursize;
    while (buffptr + 1 < buffend) {
        do {
            if (*buffptr++ == '\\') {
                break;
            }
        } while (buffptr < buffend);

        if (buffptr[1] == 'E' && buffptr[2] == 'O' && buffptr[3] == 'T') {
            break;
        }

        ip0[numservers] = *buffptr++;
        ip1[numservers] = *buffptr++;
        ip2[numservers] = *buffptr++;
        ip3[numservers] = *buffptr++;
        port[numservers] = (*buffptr++) << 8;
        port[numservers] += *buffptr++;

        if (*buffptr != '\\') {
            break;
        }
        numservers++;
        if (numservers >= 256) {
            break;
        }
    }

    Com_DPrintf("%d servers parsed\n", numservers);

    for (i = 0; i < numservers && cls.numglobalservers < cls.maxglobalservers; i++) {
        cls.globalServers[cls.numglobalservers].type = 3;
        cls.globalServers[cls.numglobalservers].ip[0] = ip0[i];
        cls.globalServers[cls.numglobalservers].ip[1] = ip1[i];
        cls.globalServers[cls.numglobalservers].ip[2] = ip2[i];
        cls.globalServers[cls.numglobalservers].ip[3] = ip3[i];
        cls.globalServers[cls.numglobalservers].port = ShortSwap(port[i]);
        cls.numglobalservers++;
    }
}

void CL_ServerInfoPacket(netadr_t *from, msg_t *msg) {
    int i;
    char *infoString;
    int prot;
    char info[1024];

    (void)info;
    infoString = MSG_ReadString(msg);
    prot = atoi(Info_ValueForKey(infoString, "protocol"));
    if (prot != 43) {
        return;
    }
    for (i = 0; i < 10; i++) {
        if (cl_pinglist[i].adr.port && !cl_pinglist[i].time && NET_CompareAdr(from, &cl_pinglist[i].adr)) {
            cl_pinglist[i].time = cls.realtime - cl_pinglist[i].start + 1;
            Q_strncpyz(cl_pinglist[i].info, infoString, sizeof(cl_pinglist[i].info));
            break;
        }
    }
}

void CL_ConnectionlessPacket(register localClient_t *lc, register netadr_t *from, register msg_t *msg) {
    register clientConnection_t *clc;
    register char *s;
    register char *c;

    MSG_BeginReading(msg);
    MSG_ReadLong(msg);
    s = MSG_ReadStringLine(msg);
    Cmd_TokenizeString(s);
    c = Cmd_Argv(0);
    Com_DPrintf("CL_ConnectionlessPacket %s: %s\n", NET_AdrToString(from), c);

    if (!Q_stricmp(c, "infoResponse") || !Q_stricmp(c, "statusResponse")) {
        CL_ServerInfoPacket(from, msg);
        return;
    } else if (!Q_stricmpn(c, "getserversResponse\\", 19)) {
        CL_ServersResponsePacket(from, msg);
        return;
    }
    if (lc->state < 4) {
        return;
    } else if (!Q_stricmp(c, "disconnect")) {
        CL_DisconnectPacket(lc, from);
        return;
    }
    clc = lc->clc;
    clc->lastPacketTime = cls.realtime;

    if (!Q_stricmp(c, "challengeResponse")) {
        if (lc->state != 4) {
            return;
        } else {
            lc->state = 5;
            clc->challenge = atoi(Cmd_Argv(1));
            clc->connectPacketCount = 0;
            clc->connectTime = -99999;
            clc->serverAddress = *from;
            return;
        }
    }
    if (!Q_stricmp(c, "connectResponse")) {
        if (lc->state >= 6) {
            return;
        }
        if (lc->state != 5) {
            return;
        }
        if (!NET_CompareBaseAdr(from, &clc->serverAddress)) {
            return;
        }
        Netchan_Setup(lc->localNum, &clc->netchan, from, netchanQport);
        lc->state = 6;
        clc->lastPacketSentTime = -9999;
        return;
    }
    if (!Q_stricmp(c, "echo")) {
        NET_OutOfBandPrint(lc->localNum, from, "%s", Cmd_Argv(1));
        return;
    }
    if (!Q_stricmp(c, "motd")) {
        CL_MotdPacket(from);
        return;
    }
    if (!Q_stricmp(c, "print")) {
        s = MSG_ReadString(msg);
        Q_strncpyz(clc->serverMessage, s, sizeof(clc->serverMessage));
        Com_Printf("%s\n", s);
    }
}

void CL_CheckTimeout(localClient_t *lc) {
    if (lc->state >= 6 && !cl_paused->integer) {
        if (cls.realtime - lc->clc->lastPacketTime > 120000) {
            Com_Error(5, "");
        }
    }
}

void CL_CheckUserinfo(localClient_t *lc) {
    char buf[1024];
    int flag;

    if (lc->state <= 5) {
        return;
    }
    flag = 4096 << lc->localNum;
    if (cvar_modifiedFlags & flag) {
        cvar_modifiedFlags &= ~flag;
        Cvar_UserinfoForPlayer(lc->localNum, buf);
        CL_AddReliableCommand(lc, va("userinfo \"%s\"", buf));
    }
}

void CL_GlobalServers(char *keywords, int max, netadr_t *servers) {
    netadr_t to;
    char command[256];

    Com_sprintf(command, sizeof(command), "getservers %d %s", 43, keywords);
    cls.numglobalservers = -1;
    cls.maxglobalservers = max;
    cls.globalServers = servers;

    if (NET_StringToAdr("master.id-q3a.games.sega.net", &to)) {
        to.type = 3;
        to.port = ShortSwap(27950);
        NET_OutOfBandPrint(4, &to, command);
    }
    if (NET_StringToAdr("master.quake3arena.com", &to)) {
        to.type = 3;
        to.port = ShortSwap(27950);
        NET_OutOfBandPrint(4, &to, command);
    }
}

void CL_GetPing(int n, char *buf, int buflen, int *pingtime) {
    char *str;
    int time;

    if (!cl_pinglist[n].adr.port) {
        buf[0] = '\0';
        *pingtime = 0;
        return;
    }
    str = NET_AdrToString(&cl_pinglist[n].adr);
    Q_strncpyz(buf, str, buflen);

    time = cl_pinglist[n].time;
    if (!time) {
        time = cls.realtime - cl_pinglist[n].start;
        if (time < 800) {
            time = 0;
        }
    }
    *pingtime = time;
}

void CL_GetPingInfo(int n, char *buf, int buflen) {
    if (!cl_pinglist[n].adr.port) {
        if (buflen) {
            buf[0] = '\0';
        }
        return;
    }
    Q_strncpyz(buf, cl_pinglist[n].info, buflen);
}

void CL_ClearPing(int n) {
    if (n < 0 || n >= 10) {
        return;
    }
    cl_pinglist[n].adr.port = 0;
    cl_pinglist[n].info[0] = '\0';
}

int CL_GetPingQueueCount(void) {
    int i;
    int count;
    ping_t *pingptr;

    count = 0;
    pingptr = cl_pinglist;
    for (i = 0; i < 10; i++, pingptr++) {
        if (pingptr->adr.port) {
            count++;
        }
    }
    return count;
}

ping_t *CL_GetFreePing(void) {
    ping_t *pingptr;
    ping_t *best;
    int oldest;
    int i;
    int time;

    pingptr = cl_pinglist;
    for (i = 0; i < 10; i++, pingptr++) {
        if (pingptr->adr.port) {
            if (!pingptr->time) {
                if (cls.realtime - pingptr->start < 800) {
                    continue;
                }
            } else if (pingptr->time < 800) {
                continue;
            }
        }
        pingptr->adr.port = 0;
        return pingptr;
    }

    pingptr = cl_pinglist;
    best = cl_pinglist;
    oldest = 0x80000000;
    for (i = 0; i < 10; i++, pingptr++) {
        time = cls.realtime - pingptr->start;
        if (time > oldest) {
            oldest = time;
            best = pingptr;
        }
    }
    return best;
}

void CL_Ping(char *server) {
    netadr_t to;
    ping_t *pingptr;

    memset(&to, 0, sizeof(netadr_t));
    if (!NET_StringToAdr(server, &to)) {
        return;
    }
    pingptr = CL_GetFreePing();
    Com_Memcpy(&pingptr->adr, &to, sizeof(netadr_t));
    pingptr->start = cls.realtime;
    pingptr->time = 0;
    NET_OutOfBandPrint(0, &to, "getinfo xxx");
}

void CL_ServerStatus(char *server) {
    netadr_t to;
    ping_t *pingptr;

    memset(&to, 0, sizeof(netadr_t));
    if (!NET_StringToAdr(server, &to)) {
        return;
    }
    pingptr = CL_GetFreePing();
    Com_Memcpy(&pingptr->adr, &to, sizeof(netadr_t));
    pingptr->start = cls.realtime;
    pingptr->time = 0;
    NET_OutOfBandPrint(0, &to, "getstatus xxx");
}

void CL_PacketEvent(netadr_t *from, msg_t *msg) {
    localClient_t *lc;
    clientConnection_t *clc;

    lc = &cls.locals[0];
    if (msg->cursize >= 4 && *(int *)msg->data == -1) {
        CL_ConnectionlessPacket(lc, from, msg);
        return;
    }
    if (lc->state < 6 || msg->cursize < 4) {
        return;
    }
    clc = lc->clc;
    clc->lastPacketTime = cls.realtime;
    if (!NET_CompareAdr(from, &clc->netchan.remoteAddress)) {
        return;
    }
    if (!Netchan_Process(&clc->netchan, msg)) {
        return;
    }
    clc->serverMessageSequence = *(int *)msg->data;
    CL_ParseServerMessage(lc, msg);
}

void CL_LoopbackPacketEvent(int sequence, netadr_t *from, msg_t *msg) {
    localClient_t *lc;
    clientConnection_t *clc;

    lc = &cls.locals[from->port];
    clc = lc->clc;
    if (msg->cursize >= 4 && *(int *)msg->data == -1) {
        CL_ConnectionlessPacket(lc, from, msg);
        return;
    }
    clc->lastPacketTime = cls.realtime;
    if (lc->state < 6) {
        return;
    }
    clc->serverMessageSequence = sequence;
    CL_ParseServerMessage(lc, msg);
}

void CL_Connect_f(void) {
    char *server;
    netadr_t addr;
    localClient_t *lc;

    if (Cmd_Argc() != 2) {
        return;
    }
    server = Cmd_Argv(1);
    if (!NET_StringToAdr(server, &addr)) {
        return;
    }
    lc = &cls.locals[0];
    CL_DisconnectAll();
    CL_FlushMemory();
    CL_StartHunkUsers();
    RE_SetLowCurveDetail(0);
    cls.localServer = 0;
    cls.splitscreen = 1;
    cls.keyCatchers = 0;
    CL_AllocLocalClient(lc);
    Hunk_SetMark();
    Q_strncpyz(cls.servername, server, sizeof(cls.servername));
    lc->state = 4;
    lc->viewport = 0;
    lc->lastView = 1;
    lc->clc->connectTime = -3000;
    lc->clc->serverAddress = addr;
    CL_RequestMotd();
    UI_SetActiveMenu(5, -1);
}

int CL_MapLoading(void) {
    int i;
    int j;
    localClient_t *last;
    localClient_t *lc;
    long n;

    CL_DisconnectAll();
    CL_FlushMemory();
    CL_StartHunkUsers();
    for (i = 0; i < 4; i++) {
        cls.ports[i] = Cvar_VariableIntegerValue(va("port%d", i));
    }
    Q_strncpyz(cls.servername, "localhost", sizeof(cls.servername));
    cls.localServer = 1;
    cls.splitscreen = 0;
    lc = cls.locals;
    for (i = 0; i < 4; i++, lc++) {
        for (j = 0; j < 4; j++) {
            if (cls.ports[j] == i) {
                break;
            }
        }
        if (j >= 4) {
            continue;
        }
        CL_AllocLocalClient(lc);
        lc->state = 5;
        lc->clc->connectTime = -3000;
        lc->clc->serverAddress.type = 2;
        lc->clc->serverAddress.port = lc->localNum;
        cls.splitscreen++;
        if (cls.splitscreen == 1) {
            cls.activeLocal = i;
        }
    }

    n = 1;
    lc = cls.locals;
    i = 0;
    n = 1;
    for (; i < 4; i++, lc++) {
        lc->lastView = 0;
        if (cls.splitscreen == 3 && lc->state != 5) {
            lc->state = 1;
            lc->viewport = i + 3;
        } else if (lc->state != 5) {
            continue;
        }
        if (cls.splitscreen >= 3) {
            lc->viewport = i + 3;
        } else if (cls.splitscreen == 2) {
            lc->viewport = n;
            n = n + 1;
        } else {
            lc->viewport = 0;
        }
        last = lc;
    }
    last->lastView = 1;
    Hunk_SetMark();
    RE_SetLowCurveDetail(cls.splitscreen > 1);
    UI_SetActiveMenu(5, -1);
    return cls.splitscreen;
}

void SCR_UpdateScreen(void) {
    int i;
    localClient_t *lc;

    if (cls.keyCatchers & 3) {
        lc = &cls.locals[cls.activeLocal];
        RE_BeginFrame(0);
        if (lc->state == 9) {
            CG_DrawActiveFrame(lc->cl->clientNum, lc->cl->serverTime);
        }
        if (cls.keyCatchers & 2) {
            UI_Refresh();
        }
        if (cls.keyCatchers & 1) {
            Con_DrawSolidConsole();
        }
        RE_EndFrame(1);
    } else {
        lc = cls.locals;
        for (i = 0; i < 4; i++, lc++) {
            if (lc->state == 9) {
                RE_BeginFrame(lc->viewport);
                CG_DrawActiveFrame(lc->cl->clientNum, lc->cl->serverTime);
                RE_EndFrame(lc->lastView);
            } else if (lc->state == 1) {
                RE_BeginFrame(lc->viewport);
                CG_DrawTourneyScoreboard();
                RE_EndFrame(lc->lastView);
            }
        }
    }
}

void CL_Frame(int msec) {
    int i;
    localClient_t *lc;

    cls.frametime = msec;
    cls.realtime += msec;
    lc = cls.locals;
    for (i = 0; i < 4; i++, lc++) {
        if (lc->state <= 2) {
            continue;
        }
        CL_CheckTimeout(lc);
        CL_CheckUserinfo(lc);
        CL_SendCmd(lc);
        CL_CheckForResend(lc);
        CL_SetCGameTime(lc);
    }
    SCR_UpdateScreen();
    S_Update();
    cls.framecount++;
}

void CL_Init(void) {
    int i;
    int flags;
    localClient_t *lc;

    cl_timeNudge = Cvar_Get("cl_timeNudge", "0", 0);
    cl_shownet = Cvar_Get("cl_shownet", "0", 0);
    cl_showSend = Cvar_Get("cl_showSend", "0", 0);
    cl_showTimeDelta = Cvar_Get("cl_showTimeDelta", "0", 0);
    cl_timedemo = Cvar_Get("timedemo", "0", 0);
    cl_cheats = Cvar_Get("cl_cheats", "0", 1);

    Cvar_Get("name", "^7NONAME", 2);
    Cvar_Get("model", "sarge", 2);
    Cvar_Get("color", "4", 2);
    Cvar_Get("handicap", "100", 2);
    Cvar_Get("sex", "male", 2);
    Cvar_Get("rate", "4000", 2);
    Cvar_Get("snaps", "20", 2);
    Cvar_Get("password", "", 2);
    Cvar_Get("cg_predictItems", "1", 2);

    lc = cls.locals;
    for (i = 0; i < 4; i++, lc++) {
        lc->state = 2;
        lc->localNum = i;
        flags = (4096 << i) | 1;
        lc->name = Cvar_Get(va("name%d", i), "^7NONAME", flags);
        lc->model = Cvar_Get(va("model%d", i), "sarge", flags);
        lc->color = Cvar_Get(va("color%d", i), "4", flags);
        lc->handicap = Cvar_Get(va("handicap%d", i), "100", flags);
        lc->sex = Cvar_Get(va("sex%d", i + 1), "male", flags);
        lc->cg_crosshair = Cvar_Get(va("crosshair%d", i), "4", 1);
        lc->cg_thirdperson = Cvar_Get(va("thirdperson%d", i), "0", 1);
        lc->cg_statusbar = Cvar_Get(va("statusbar%d", i), "1", 1);
        lc->cg_messages = Cvar_Get(va("messages%d", i), "1", 1);
        lc->cg_jumppack = Cvar_Get(va("jumppack%d", i), "1", 1);
        lc->cl_lookspring = Cvar_Get(va("lookspring%d", i), "1", 1);
        lc->cl_run = Cvar_Get(va("run%d", i), "1", 1);
        lc->cl_joystickx = Cvar_Get(va("joystickx%d", i), "3", 1);
        lc->cl_joysticky = Cvar_Get(va("joysticky%d", i), "3", 1);
        lc->cl_triggerl = Cvar_Get(va("triggerl%d", i), "3", 1);
        lc->cl_triggerr = Cvar_Get(va("triggerr%d", i), "3", 1);
        lc->cl_mousex = Cvar_Get(va("mousex%d", i), "20", 1);
        lc->cl_mousey = Cvar_Get(va("mousey%d", i), "20", 1);
        lc->cl_invertmouse = Cvar_Get(va("invertmouse%d", i), "0", 1);
        lc->cg_autoswitch = Cvar_Get(va("autoswitch%d", i), "1", 1);
    }
    for (i = 0; i < 4; i++) {
        Cvar_Get(va("port%d", i), "0", 0);
    }
    RegisterCvars();
    G_RegisterCvars();
    Cmd_AddCommand("connect", CL_Connect_f);
    Cmd_AddCommand("cmd", CL_ForwardToServer_f);
    Cmd_AddCommand("demo", CL_PlayDemo_f);
    UI2_LoadPresets();
    RE_LoadShaderFiles();
    S_Init();
    Cvar_Set("cl_running", "1");
}
