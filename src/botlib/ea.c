/* be_ea.c; the DC action flags are renumbered and there is no EA_Tell or EA_Action. */
#define MAX_USERMOVE 400
#define ACTION_ATTACK 1
#define ACTION_USE 2
#define ACTION_RESPAWN 4
#define ACTION_JUMP 8
#define ACTION_MOVEUP 8
#define ACTION_CROUCH 16
#define ACTION_MOVEDOWN 16
#define ACTION_MOVEFORWARD 32
#define ACTION_MOVEBACK 64
#define ACTION_MOVELEFT 128
/* Original bug: this private flag shares its bit with ACTION_MOVELEFT, so a move left can cancel a jump. */
#define ACTION_JUMPEDLASTFRAME 128
#define ACTION_MOVERIGHT 256
#define ACTION_DELAYEDJUMP 512
#define ACTION_TALK 1024
#define ACTION_GESTURE 2048
#define ACTION_WALK 4096
#define BLERR_NOERROR 0
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
#define VectorClear(a) ((a)[0]=(a)[1]=(a)[2]=0)

typedef float vec3_t[3];

typedef struct bot_input_s {
    float thinktime;
    vec3_t dir;
    float speed;
    vec3_t viewangles;
    int actionflags;
    int weapon;
} bot_input_t;

typedef struct botlib_globals_s {
    int botlibsetup;
    int maxentities;
    int maxclients;
    float time;
} botlib_globals_t;

extern bot_input_t *botinputs;
extern botlib_globals_t botlibglobals;

char *va(char *format, ...);
void BotClientCommand(int client, char *command);
void *fn_8c055d78(void *d, const void *s, unsigned long n);
void *GetClearedHunkMemory(unsigned long size);
void FreeMemory(void *ptr);

void EA_Say(int client, char *str)
{
    BotClientCommand(client, va("say %s", str));
}

void EA_SayTeam(int client, char *str)
{
    BotClientCommand(client, va("say_team %s", str));
}

void EA_UseItem(int client, char *it)
{
    BotClientCommand(client, va("use %s", it));
}

void EA_DropItem(int client, char *it)
{
    BotClientCommand(client, va("drop %s", it));
}

void EA_UseInv(int client, char *inv)
{
    BotClientCommand(client, va("invuse %s", inv));
}

void EA_DropInv(int client, char *inv)
{
    BotClientCommand(client, va("invdrop %s", inv));
}

void EA_Gesture(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_GESTURE;
}

void EA_Command(int client, char *command)
{
    BotClientCommand(client, command);
}

void EA_SelectWeapon(int client, int weapon)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->weapon = weapon;
}

void EA_Attack(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_ATTACK;
}

void EA_Talk(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_TALK;
}

void EA_Use(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_USE;
}

void EA_Respawn(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_RESPAWN;
}

void EA_Jump(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    if (bi->actionflags & ACTION_JUMPEDLASTFRAME) {
        bi->actionflags &= ~ACTION_JUMP;
    } else {
        bi->actionflags |= ACTION_JUMP;
    }
}

void EA_DelayedJump(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    if (bi->actionflags & ACTION_JUMPEDLASTFRAME) {
        bi->actionflags &= ~ACTION_DELAYEDJUMP;
    } else {
        bi->actionflags |= ACTION_DELAYEDJUMP;
    }
}

void EA_Crouch(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_CROUCH;
}

void EA_Walk(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_WALK;
}

void EA_MoveUp(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_MOVEUP;
}

void EA_MoveDown(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_MOVEDOWN;
}

void EA_MoveForward(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_MOVEFORWARD;
}

void EA_MoveBack(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_MOVEBACK;
}

void EA_MoveLeft(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_MOVELEFT;
}

void EA_MoveRight(int client)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->actionflags |= ACTION_MOVERIGHT;
}

void EA_Move(int client, vec3_t dir, float speed)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    VectorCopy(dir, bi->dir);
    if (speed > MAX_USERMOVE) speed = MAX_USERMOVE;
    else if (speed < -MAX_USERMOVE) speed = -MAX_USERMOVE;
    bi->speed = speed;
}

void EA_View(int client, vec3_t viewangles)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    VectorCopy(viewangles, bi->viewangles);
}

void EA_EndRegular(int client, float thinktime)
{
    (void)client;
    (void)thinktime;
}

void EA_GetInput(int client, float thinktime, bot_input_t *input)
{
    bot_input_t *bi;

    bi = &botinputs[client];
    bi->thinktime = thinktime;
    fn_8c055d78(input, bi, sizeof(bot_input_t));
}

void EA_ResetInput(int client)
{
    bot_input_t *bi;
    int jumped = 0;

    bi = &botinputs[client];
    bi->actionflags &= ~ACTION_JUMPEDLASTFRAME;
    bi->thinktime = 0;
    VectorClear(bi->dir);
    bi->speed = 0;
    jumped = bi->actionflags & ACTION_JUMP;
    bi->actionflags = 0;
    if (jumped) bi->actionflags |= ACTION_JUMPEDLASTFRAME;
}

int EA_Setup(void)
{
    botinputs = (bot_input_t *)GetClearedHunkMemory(botlibglobals.maxclients * sizeof(bot_input_t));
    return BLERR_NOERROR;
}

void EA_Shutdown(void)
{
    FreeMemory(botinputs);
    botinputs = (void *)0;
}
