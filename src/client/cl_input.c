/* cl_input.c; DC split-screen input: each local player's in_* fields hold analog key values, where
   255 on a movement key gives full speed. g_8c100cb0 maps binding numbers to key handlers. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define PITCH 0
#define YAW 1
#define CMD_BACKUP 64
#define CMD_MASK (CMD_BACKUP - 1)
#define PACKET_BACKUP 32
#define PACKET_MASK (PACKET_BACKUP - 1)
#define MAX_PACKET_USERCMDS 32
#define MAX_RELIABLE_COMMANDS 64
#define MAX_MSGLEN 16384
#define CA_LOADING 6
#define CA_PRIMED 8

#define BUTTON_ATTACK 1
#define BUTTON_TALK 2
#define BUTTON_USE_HOLDABLE 4
#define BUTTON_GESTURE 8
#define BUTTON_WALKING 16
#define BUTTON_ANY 128

#define clc_move 2
#define clc_moveNoDelta 3
#define clc_clientCommand 4

#define SHORT2ANGLE(x) ((x) * (360.0 / 65536))
#define ANGLE2SHORT(x) ((int)((x) * 65536 / 360) & 65535)

typedef int qboolean;
typedef unsigned char byte;

typedef struct {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct {
    int serverTime;
    byte buttons;
    byte weapon;
    int angles[3];
    signed char forwardmove, rightmove, upmove;
} usercmd_t;

typedef struct {
    qboolean allowoverflow;
    qboolean overflowed;
    byte *data;
    int maxsize;
    int cursize;
    int readcount;
    int bit;
} msg_t;

typedef struct {
    int commandTime;
    char pad4[52];
    int delta_angles[3];
    char pad68[376];
} playerState_t;

typedef struct {
    qboolean valid;
    int snapFlags;
    int serverTime;
    int messageNum;
    int deltaNum;
    int ping;
    unsigned char areamask[32];
    int cmdNum;
    playerState_t ps;
    int numEntities;
    int parseEntitiesNum;
    int serverCommandNum;
} clSnapshot_t;

typedef struct {
    int p_cmdNumber;
    int p_serverTime;
    int p_realtime;
} outPacket_t;

typedef struct {
    int serverId;
    int timeoutcount;
    clSnapshot_t snap;
    int serverTime;
    int oldServerTime;
    int oldFrameServerTime;
    int serverTimeDelta;
    qboolean extrapolatedSnapshot;
    qboolean newSnapshots;
    int cgameUserCmdValue;
    float cgameSensitivity;
    int clientNum;
    usercmd_t cmds[CMD_BACKUP];
    int cmdNumber;
    outPacket_t outPackets[PACKET_BACKUP];
    float viewangles[3];
    float centerSpeed;
    float centerTime;
    clSnapshot_t *snapshots;
} clientActive_t;

typedef struct {
    int lastPacketSentTime;
    char pad4[60];
    int reliableSequence;
    int reliableAcknowledge;
    char reliableCommands[MAX_RELIABLE_COMMANDS][1024];
    int serverMessageSequence;
    int serverCommandSequence;
    char serverCommands[MAX_RELIABLE_COMMANDS][1024];
    char netchan[28];
    int outgoingSequence;
} clientConnection_t;

typedef struct {
    int unknown0;
    int state;
    char pad8[3080];
    int anykeydown;
    int capslock;
    int numlock;
    int in_left;
    int in_right;
    int in_forward;
    int in_back;
    int in_lookup;
    int in_lookdown;
    int in_moveleft;
    int in_moveright;
    int in_strafe;
    int in_speed;
    int in_up;
    int in_down;
    int in_attack;
    int in_use;
    int in_gesture;
    int joyx;
    int joyy;
    int menux;
    int menuy;
    cvar_t *cl_run;
    cvar_t *cl_autocenter;
    char pad3184[16];
    cvar_t *joySensX;
    cvar_t *joySensY;
    cvar_t *invertPitch;
    char pad3212[20];
    int view[5];
    int unknown3252;
    clientActive_t *cl;
    clientConnection_t *clc;
} localClient_t;

typedef struct {
    int keyCatchers;
    char pad4[152];
    int frametime;
    int realtime;
    char pad164[2084];
    int unknown2248;
    int demoplaying;
    int demowaiting;
    char pad2260[0x9e790 - 2260];
    localClient_t locals[4];
} clientStatic_t;

typedef struct cg_s cg_t;

extern clientStatic_t g_8c232be0;
extern cg_t *g_8c180a54[];
extern cvar_t *g_8c2d467c;

void *memset(void *s, int c, unsigned long n);
int abs(int n);
void Com_DPrintf(const char *fmt, ...);
signed char ClampChar(int i);
void fn_8c07673c(msg_t *buf, byte *data, int length);
void MSG_WriteByte(msg_t *sb, int c);
void fn_8c0769e4(msg_t *sb, int c);
void MSG_WriteString(msg_t *sb, const char *s);
void MSG_WriteDeltaUsercmd(msg_t *msg, usercmd_t *from, usercmd_t *to);
void Netchan_Transmit(void *chan, int length, const byte *data);
void CG_NextWeapon_f(int clientNum);
void CG_PrevWeapon_f(int clientNum);
void CG_Weapon_f(int clientNum, int weapon);
void CG_ZoomDown_f(cg_t *cg);
void CG_ZoomUp_f(cg_t *cg);
void fn_8c0466a4(cg_t *cg);
void fn_8c0466e4(cg_t *cg);
void fn_8c0a9cd6(int localNum, int mode);

void IN_CenterView(int localNum, int down) {
    if (down) {
        g_8c232be0.locals[localNum].cl->viewangles[PITCH] =
            -SHORT2ANGLE(g_8c232be0.locals[localNum].cl->snap.ps.delta_angles[PITCH]);
    }
}

void IN_Up(int localNum, int down) { g_8c232be0.locals[localNum].in_up = down; }
void IN_Down(int localNum, int down) { g_8c232be0.locals[localNum].in_down = down; }
void IN_Left(int localNum, int down) { g_8c232be0.locals[localNum].in_left = down; }
void IN_Right(int localNum, int down) { g_8c232be0.locals[localNum].in_right = down; }
void IN_Forward(int localNum, int down) { g_8c232be0.locals[localNum].in_forward = down; }
void IN_Back(int localNum, int down) { g_8c232be0.locals[localNum].in_back = down; }
void IN_Lookup(int localNum, int down) { g_8c232be0.locals[localNum].in_lookup = down; }
void IN_Lookdown(int localNum, int down) { g_8c232be0.locals[localNum].in_lookdown = down; }
void IN_Moveleft(int localNum, int down) { g_8c232be0.locals[localNum].in_moveleft = down; }
void IN_Moveright(int localNum, int down) { g_8c232be0.locals[localNum].in_moveright = down; }
void IN_Speed(int localNum, int down) { g_8c232be0.locals[localNum].in_speed = down; }
void IN_Strafe(int localNum, int down) { g_8c232be0.locals[localNum].in_strafe = down; }
void IN_Button0(int localNum, int down) { g_8c232be0.locals[localNum].in_attack = down; }
void IN_Button2(int localNum, int down) { g_8c232be0.locals[localNum].in_use = down; }
void IN_Button3(int localNum, int down) { g_8c232be0.locals[localNum].in_gesture = down; }

void IN_WeapNext(int localNum, int down) {
    if (down) {
        CG_NextWeapon_f(g_8c232be0.locals[localNum].cl->clientNum);
    }
}

void IN_WeapPrev(int localNum, int down) {
    if (down) {
        CG_PrevWeapon_f(g_8c232be0.locals[localNum].cl->clientNum);
    }
}

void IN_Weapon1(int localNum, int down) {
    if (down) {
        CG_Weapon_f(g_8c232be0.locals[localNum].cl->clientNum, 1);
    }
}

void IN_Weapon2(int localNum, int down) {
    if (down) {
        CG_Weapon_f(g_8c232be0.locals[localNum].cl->clientNum, 2);
    }
}

void IN_Weapon3(int localNum, int down) {
    if (down) {
        CG_Weapon_f(g_8c232be0.locals[localNum].cl->clientNum, 3);
    }
}

void IN_Weapon4(int localNum, int down) {
    if (down) {
        CG_Weapon_f(g_8c232be0.locals[localNum].cl->clientNum, 4);
    }
}

void IN_Weapon5(int localNum, int down) {
    if (down) {
        CG_Weapon_f(g_8c232be0.locals[localNum].cl->clientNum, 5);
    }
}

void IN_Weapon6(int localNum, int down) {
    if (down) {
        CG_Weapon_f(g_8c232be0.locals[localNum].cl->clientNum, 6);
    }
}

void IN_Weapon7(int localNum, int down) {
    if (down) {
        CG_Weapon_f(g_8c232be0.locals[localNum].cl->clientNum, 7);
    }
}

void IN_Weapon8(int localNum, int down) {
    if (down) {
        CG_Weapon_f(g_8c232be0.locals[localNum].cl->clientNum, 8);
    }
}

void IN_Weapon9(int localNum, int down) {
    if (down) {
        CG_Weapon_f(g_8c232be0.locals[localNum].cl->clientNum, 9);
    }
}

void IN_Zoom(int localNum, int down) {
    cg_t *cg;

    cg = g_8c180a54[g_8c232be0.locals[localNum].cl->clientNum];
    if (down) {
        CG_ZoomDown_f(cg);
    } else {
        CG_ZoomUp_f(cg);
    }
}

void IN_Scores(int localNum, int down) {
    cg_t *cg;

    cg = g_8c180a54[g_8c232be0.locals[localNum].cl->clientNum];
    if (down) {
        fn_8c0466a4(cg);
    } else {
        fn_8c0466e4(cg);
    }
}

void IN_MessageMode(int localNum, int down) {
    if (down) {
        fn_8c0a9cd6(localNum, 0);
    }
}

void IN_MessageMode2(int localNum, int down) {
    if (down) {
        fn_8c0a9cd6(localNum, 1);
    }
}

void IN_MessageMode3(int localNum, int down) {
    if (down) {
        fn_8c0a9cd6(localNum, 2);
    }
}

void IN_MessageMode4(int localNum, int down) {
    if (down) {
        fn_8c0a9cd6(localNum, 3);
    }
}

void (*g_8c100cb0[])(int localNum, int down) = {
    NULL,
    IN_CenterView,
    IN_Up,
    IN_Down,
    IN_Left,
    IN_Right,
    IN_Forward,
    IN_Back,
    IN_Lookup,
    IN_Lookdown,
    IN_Strafe,
    IN_Moveleft,
    IN_Moveright,
    IN_Speed,
    IN_Button0,
    IN_Button2,
    IN_Button3,
    IN_WeapNext,
    IN_WeapPrev,
    IN_Zoom,
    IN_Weapon1,
    IN_Weapon2,
    IN_Weapon3,
    IN_Weapon4,
    IN_Weapon5,
    IN_Weapon6,
    IN_Weapon7,
    IN_Weapon8,
    IN_Weapon9,
    IN_Scores,
    IN_MessageMode,
    IN_MessageMode2,
    IN_MessageMode3,
    IN_MessageMode4
};

void CL_AdjustAngles(localClient_t *lc, usercmd_t *cmd) {
    clientActive_t *cl;
    float speed;
    float oldPitch, pitch, full, step;
    short s;
    int i;

    cl = lc->cl;

    if (lc->in_speed) {
        speed = g_8c232be0.frametime * (0.001 * 1.5 / 255);
    } else {
        speed = g_8c232be0.frametime * (0.001 / 255);
    }

    if (!lc->in_strafe) {
        cl->viewangles[YAW] += speed * (lc->in_left - lc->in_right) * 140;
    }

    oldPitch = cl->viewangles[PITCH];
    pitch = oldPitch + speed * (lc->in_lookdown - lc->in_lookup) * 140;

    if (!lc->cl_autocenter->integer || pitch != oldPitch) {
        cl->viewangles[PITCH] = pitch;
        cl->centerSpeed = 0;
        cl->centerTime = 0;
        goto clamp;
    } else {
        if (!cl->centerSpeed) {
            if (abs(cmd->forwardmove) < 64) {
                cl->centerTime = 0;
                goto clamp;
            }
            cl->centerTime += g_8c232be0.frametime;
            if (cl->centerTime < 100) {
                goto clamp;
            }
        }
        s = ANGLE2SHORT(pitch) + cl->snap.ps.delta_angles[PITCH];
        full = SHORT2ANGLE(s);
        if (full) {
            cl->centerSpeed += g_8c232be0.frametime * (0.001 * 250);
            step = g_8c232be0.frametime * cl->centerSpeed * 0.001;
            if (full > 0) {
                if (step > full) {
                    step = full;
                    cl->centerSpeed = 0;
                }
                cl->viewangles[PITCH] -= step;
            } else {
                if (step > -full) {
                    step = -full;
                    cl->centerSpeed = 0;
                }
                cl->viewangles[PITCH] += step;
            }
        }
    }

clamp:
    if (cl->viewangles[PITCH] - oldPitch > 90) {
        cl->viewangles[PITCH] = oldPitch + 90;
    } else if (oldPitch - cl->viewangles[PITCH] > 90) {
        cl->viewangles[PITCH] = oldPitch - 90;
    }

    for (i = 0; i < 3; i++) {
        cmd->angles[i] = ANGLE2SHORT(cl->viewangles[i]);
    }
}

void CL_KeyMove(localClient_t *lc, usercmd_t *cmd) {
    float movespeed;
    int forward, side, up;

    if ((lc->in_speed > 0) ^ lc->cl_run->integer) {
        cmd->buttons &= ~BUTTON_WALKING;
        movespeed = 127 / 255.0;
    } else {
        cmd->buttons |= BUTTON_WALKING;
        movespeed = 64 / 255.0;
    }

    side = movespeed * (lc->in_moveright - lc->in_moveleft);
    up = movespeed * (lc->in_up - lc->in_down);
    forward = movespeed * (lc->in_forward - lc->in_back);

    if (lc->in_strafe) {
        side += movespeed * (lc->in_right - lc->in_left);
    }

    cmd->forwardmove = ClampChar(forward);
    cmd->rightmove = ClampChar(side);
    cmd->upmove = ClampChar(up);
}

void CL_JoystickMove(localClient_t *lc, usercmd_t *cmd) {
    clientActive_t *cl;
    float mx, my;

    cl = lc->cl;
    mx = lc->joyx * lc->joySensX->value * cl->cgameSensitivity;
    my = lc->joyy * lc->joySensY->value * cl->cgameSensitivity;

    if (lc->in_strafe) {
        cmd->rightmove = ClampChar(cmd->rightmove + 0.25 * mx);
        cmd->forwardmove = ClampChar(cmd->forwardmove - 0.25 * my);
    } else {
        cl->viewangles[YAW] -= 0.022 * mx;
        if (lc->invertPitch->integer) {
            cl->viewangles[PITCH] -= 0.022 * my;
        } else {
            cl->viewangles[PITCH] += 0.022 * my;
        }
    }

    lc->joyx = 0;
    lc->joyy = 0;
}

void CL_CmdButtons(localClient_t *lc, usercmd_t *cmd) {
    if (lc->in_attack) {
        cmd->buttons |= BUTTON_ATTACK;
    }
    if (lc->in_use) {
        cmd->buttons |= BUTTON_USE_HOLDABLE;
    }
    if (lc->in_gesture) {
        cmd->buttons |= BUTTON_GESTURE;
    }
    if (g_8c232be0.keyCatchers) {
        cmd->buttons |= BUTTON_TALK;
    }
    if (lc->anykeydown && !g_8c232be0.keyCatchers) {
        cmd->buttons |= BUTTON_ANY;
    }
}

void CL_CreateCmd(localClient_t *lc, usercmd_t *cmd) {
    memset(cmd, 0, sizeof(*cmd));

    CL_CmdButtons(lc, cmd);
    CL_KeyMove(lc, cmd);
    CL_JoystickMove(lc, cmd);
    CL_AdjustAngles(lc, cmd);

    cmd->weapon = lc->cl->cgameUserCmdValue;
    cmd->serverTime = lc->cl->serverTime;
}

void CL_CreateNewCommands(localClient_t *lc) {
    usercmd_t *cmd;

    if (lc->state < CA_PRIMED) {
        return;
    }

    lc->cl->cmdNumber++;
    cmd = &lc->cl->cmds[lc->cl->cmdNumber & CMD_MASK];
    CL_CreateCmd(lc, cmd);
}

qboolean CL_ReadyToSendPacket(localClient_t *lc) {
    int delta;

    if (g_8c232be0.demoplaying) {
        return qfalse;
    }
    if (lc->state < CA_LOADING) {
        return qfalse;
    }
    if (g_8c232be0.unknown2248) {
        return qtrue;
    }
    if (lc->state < CA_PRIMED && g_8c232be0.realtime - lc->clc->lastPacketSentTime < 1000) {
        return qfalse;
    }

    delta = (g_8c232be0.realtime -
             lc->cl->outPackets[(lc->clc->outgoingSequence - 1) & PACKET_MASK].p_realtime) * 30;
    if (delta < 1000) {
        return qfalse;
    }
    return qtrue;
}

void CL_WritePacket(localClient_t *lc) {
    msg_t buf;
    byte data[MAX_MSGLEN];
    int i;
    usercmd_t *cmd, *oldcmd;
    usercmd_t nullcmd;
    int packetNum;
    int count;
    clientConnection_t *clc;
    clientActive_t *cl;

    clc = lc->clc;
    cl = lc->cl;

    memset(&nullcmd, 0, sizeof(nullcmd));
    oldcmd = &nullcmd;

    fn_8c07673c(&buf, data, sizeof(data));

    fn_8c0769e4(&buf, cl->serverId);
    fn_8c0769e4(&buf, clc->serverMessageSequence);
    fn_8c0769e4(&buf, clc->serverCommandSequence);

    for (i = clc->reliableAcknowledge + 1; i <= clc->reliableSequence; i++) {
        MSG_WriteByte(&buf, clc_clientCommand);
        fn_8c0769e4(&buf, i);
        MSG_WriteString(&buf, clc->reliableCommands[i & (MAX_RELIABLE_COMMANDS - 1)]);
    }

    count = cl->cmdNumber - cl->outPackets[(clc->outgoingSequence - 2) & PACKET_MASK].p_cmdNumber;
    if (count > MAX_PACKET_USERCMDS) {
        count = MAX_PACKET_USERCMDS;
        Com_DPrintf("MAX_PACKET_USERCMDS\n");
    }
    if (count >= 1) {
        if (!cl->snap.valid || clc->serverMessageSequence != cl->snap.messageNum ||
            g_8c232be0.demowaiting) {
            MSG_WriteByte(&buf, clc_moveNoDelta);
        } else {
            MSG_WriteByte(&buf, clc_move);
        }

        MSG_WriteByte(&buf, count);

        for (i = 0; i < count; i++) {
            cmd = &cl->cmds[(cl->cmdNumber - count + i + 1) & CMD_MASK];
            MSG_WriteDeltaUsercmd(&buf, oldcmd, cmd);
            oldcmd = cmd;
        }
    }

    packetNum = clc->outgoingSequence & PACKET_MASK;
    cl->outPackets[packetNum].p_realtime = g_8c232be0.realtime;
    cl->outPackets[packetNum].p_serverTime = oldcmd->serverTime;
    cl->outPackets[packetNum].p_cmdNumber = cl->cmdNumber;
    clc->lastPacketSentTime = g_8c232be0.realtime;

    if (g_8c2d467c->integer) {
        Com_DPrintf("(%i) %i\n", count, buf.cursize);
    }

    Netchan_Transmit(clc->netchan, buf.cursize, buf.data);
}

void CL_SendCmd(localClient_t *lc) {
    CL_CreateNewCommands(lc);

    if (!CL_ReadyToSendPacket(lc)) {
        return;
    }

    CL_WritePacket(lc);
}
