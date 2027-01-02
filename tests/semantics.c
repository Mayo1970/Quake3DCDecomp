/* Host behavior checks for the recovered leaf routines. */
#include <assert.h>
#include <math.h>
#include <string.h>

int Q_isprint(int);
int Q_islower(int);
int Q_isupper(int);
int Q_isalpha(int);
int Q_stricmpn(const char *, const char *, int);
int Q_strncmp(const char *, const char *, int);
char *Q_strrchr(const char *, int);
char *COM_SkipPath(char *);
void COM_StripExtension(const char *, char *);
short ShortSwap(short);
void Info_NextPair(const char **, char *, char *);
void FS_ReplaceSeparators(char *);
int MField_Length(short *);
void AAS_DData(unsigned char *, int);
void AxisClear(float[3][3]);
void AxisCopy(float[3][3], float[3][3]);
void ProjectPointOnPlane(float[3], const float[3], const float[3]);
void AddPointToBounds(const float[3], float[3], float[3]);
void AAS_InitReachability(void);
int BotIntermission(void *);
int EntityIsInvisible(void *);
int EntityIsShooting(void *);
int EntityIsChatting(void *);
int EntityHasQuad(void *);
void BotFreeWaypoints(void *);
int BotCanAndWantsToRocketJump(void *);
int AAS_EntityType(int);
void AAS_EntitySize(int, float *, float *);
int AAS_UpdateEntity(int, void *);
int AAS_NextEntity(int);
int AAS_Loaded(void);
int AAS_Initialized(void);
void AAS_ContinueInit(float);
char *AAS_ModelFromIndex(int);
int AAS_StartFrame(float);
float AAS_Time(void);
int AAS_NearestEntity(float *, int);
void AAS_EntityInfo(int, int *);
int AAS_OriginOfMoverWithModelNum(int, float *);

/* Host stand-in for the SH4 fsca builtin: angle is a 16.16 fraction of a turn. */
void _builtin_fsca(long angle, float *sinv, float *cosv)
{
    double r = (angle & 0xffff) * (6.283185307179586 / 65536);

    *sinv = (float)sin(r);
    *cosv = (float)cos(r);
}

/* Host stand-ins for the other SH4 builtins; the checks do not reach the vector and cache ones. */
float _builtin_fsrra(float x) { return (float)(1 / sqrt(x)); }
void _builtin_ftrv(float *in, float *out) { (void)in; (void)out; }
void _builtin_prefetch(void *p) { (void)p; }
int _builtin_get_fpscr(void) { return 0; }
void _builtin_set_fpscr(int value) { (void)value; }

/* Host stand-in for the global that 0x1a540 binds to 0x8c156df8. */
int aasworld[4096];
/* level_locals_t from g_main.c; intermissiontime is word 933. */
extern int level[];
void *botai_freewaypoints;
/* Same layout as cvar_t in ai_dmq3.c. */
static struct {
    char *name, *string, *resetString, *latchedString;
    int flags, modified, modificationCount;
    float value;
    int integer;
} rocketjump;
void *bot_rocketjump = &rocketjump;

/* Host stand-in for the print routine at 0x8c0919d8. */
void fn_8c0919d8(int type, char *fmt, ...)
{
    (void)type;
    (void)fmt;
}

int main(void)
{
    int i;
    for (i = -256; i <= 256; i++) {
        int lower = i >= 97 && i <= 122;
        int upper = i >= 65 && i <= 90;
        assert(Q_isprint(i) == (i >= 32 && i <= 126));
        assert(Q_islower(i) == lower);
        assert(Q_isupper(i) == upper);
        assert(Q_isalpha(i) == (lower || upper));
    }
    assert(Q_strncmp("a", "b", 0) == 0);
    assert(Q_strncmp("a", "b", 1) == -1);
    assert(Q_strncmp("b", "a", 1) == 1);
    assert(Q_strncmp("a", "A", 1) == 1);
    assert(Q_strncmp("a", "aa", 2) == -1);
    assert(Q_stricmpn("A", "b", 0) == 0);
    assert(Q_stricmpn("DC", "dc", 3) == 0);
    assert(Q_stricmpn("abcd", "aBCX", 3) == 0);
    assert(Q_stricmpn("abcd", "aBCX", 4) == -1);
    assert(Q_stricmpn("z", "A", 1) == 1);
    assert(Q_stricmpn("[", "z", 1) == 1);
    {
        static const char path[] = "a/bb/c";
        char buf[32], key[32], value[32];
        const char *head = "\\name\\dc\\rate\\25000";
        assert(Q_strrchr(path, '/') == path + 4);
        assert(Q_strrchr(path, 'x') == 0);
        assert(Q_strrchr(path, 0) == path + 6);
        assert(Q_strrchr("", '/') == 0);
        strcpy(buf, "maps/q3dm1.bsp");
        assert(COM_SkipPath(buf) == buf + 5);
        assert(COM_SkipPath(buf + 14) == buf + 14);
        COM_StripExtension("maps/q3dm1.bsp", buf);
        assert(strcmp(buf, "maps/q3dm1") == 0);
        COM_StripExtension("noext", buf);
        assert(strcmp(buf, "noext") == 0);
        assert(ShortSwap(0x1234) == 0x3412);
        assert(ShortSwap((short)0xff00) == 0x00ff);
        Info_NextPair(&head, key, value);
        assert(strcmp(key, "name") == 0 && strcmp(value, "dc") == 0);
        Info_NextPair(&head, key, value);
        assert(strcmp(key, "rate") == 0 && strcmp(value, "25000") == 0 && *head == 0);
        Info_NextPair(&head, key, value);
        assert(key[0] == 0 && value[0] == 0);
    }
    {
        char path[] = "maps/Q3dm1\\x.bsp";
        short marks[] = {0, 0x101, 0x0200, 7, 0x300};
        unsigned char data[3] = {1, 2, 3};
        FS_ReplaceSeparators(path);
        assert(strcmp(path, "MAPS\\Q3DM1\\X.BSP") == 0);
        assert(MField_Length(marks) == 0);
        assert(MField_Length(marks + 1) == 1);
        assert(MField_Length(marks + 3) == 1);
        AAS_DData(data, 3);
        assert(data[0] == 1 && data[1] == (2 ^ 119) && data[2] == (3 ^ 238));
        AAS_DData(data, 3);
        assert(data[0] == 1 && data[1] == 2 && data[2] == 3);
    }
    {
        float a[3][3], b[3][3], dst[3];
        float p[3] = {3, 4, 5}, n[3] = {0, 0, 1};
        float mins[3] = {0, 0, 0}, maxs[3] = {1, 1, 1}, v[3] = {-1, 0.5f, 2};
        int r, c;
        AxisClear(a);
        for (r = 0; r < 3; r++)
            for (c = 0; c < 3; c++)
                assert(a[r][c] == (r == c ? 1.0f : 0.0f));
        a[1][2] = 7;
        AxisCopy(a, b);
        assert(memcmp(a, b, sizeof(a)) == 0);
        ProjectPointOnPlane(dst, p, n);
        assert(dst[0] == 3 && dst[1] == 4 && dst[2] == 0);
        AddPointToBounds(v, mins, maxs);
        assert(mins[0] == -1 && mins[1] == 0 && mins[2] == 0);
        assert(maxs[0] == 1 && maxs[1] == 1 && maxs[2] == 2);
    }
    {
        /* Mirrors the aas_reach.c world layout, whose pointers move fields on 64-bit hosts. */
        struct { int loaded, initialized; char u0[0xa4 - 8]; int n0; void *pad0; int n1; void *pad1; int n2; void *pad2;
                 int n3; void *pad3; int n4; void *pad4; int n5; void *pad5; int numareas; void *areas; int n6; void *pad6;
                 int reachabilitysize; void *pad7; int n8; void *pad8; int n9; void *pad9; int n10; void *pad10;
                 int n11; void *pad11; int numreachabilityareas; } *w = (void *)aasworld;
        w->loaded = 1;
        w->reachabilitysize = 0;
        w->numareas = 40;
        AAS_InitReachability();
        assert(w->numreachabilityareas == 0);
        w->reachabilitysize = 1;
        AAS_InitReachability();
        assert(w->numreachabilityareas == 42);
        memset(aasworld, 0, sizeof(aasworld));
    }
    {
        static int bs[8];
        static int entinfo[32];
        bs[5] = 4;
        assert(BotIntermission(bs) == 1);
        bs[5] = 0;
        assert(BotIntermission(bs) == 0);
        level[933] = 1;
        assert(BotIntermission(bs) == 1);
        entinfo[31] = 16;
        entinfo[2] = 0x100;
        assert(EntityIsInvisible(entinfo) && EntityIsShooting(entinfo));
        assert(!EntityIsChatting(entinfo));
        entinfo[31] = 2;
        entinfo[2] = 0x1000;
        assert(!EntityIsInvisible(entinfo) && !EntityIsShooting(entinfo));
        assert(EntityIsChatting(entinfo));
        assert(EntityHasQuad(entinfo));
    }
    {
        /* Same layout as bot_waypoint_t in ai_dmq3.c. */
        static struct wp_s {
            int inuse;
            char name[32];
            float goal[14];
            struct wp_s *next, *prev;
        } wp[2];
        wp[0].next = &wp[1];
        BotFreeWaypoints(&wp[0]);
        assert(botai_freewaypoints == &wp[1]);
        assert(wp[1].next == &wp[0] && wp[0].next == 0);
    }
    {
        /* inventory starts at word 1232; index 8 is the rocket launcher. */
        static int bs[1232 + 256];
        bs[1232 + 8] = 1;
        assert(BotCanAndWantsToRocketJump(bs) == 0);
        rocketjump.integer = 1;
        bs[1232 + 21] = 2;
        assert(BotCanAndWantsToRocketJump(bs) == 0);
    }
    {
        float origin[3];
        aasworld[1] = 0;
        assert(AAS_EntityType(0) == 0);
        origin[0] = 5;
        AAS_EntitySize(0, origin, origin);
        assert(origin[0] == 5);
        aasworld[0] = 0;
        assert(AAS_UpdateEntity(0, 0) == 5);
        assert(AAS_NextEntity(3) == 0);
        aasworld[0] = 7;
        aasworld[1] = 9;
        assert(AAS_Loaded() == 7 && AAS_Initialized() == 9);
        aasworld[0] = 0;
        aasworld[1] = 0;
        AAS_ContinueInit(0);
        assert(AAS_Initialized() == 0);
        assert(*AAS_ModelFromIndex(1) == 0);
        aasworld[0x124 / 4] = 0;
        aasworld[5] = 3;
        assert(AAS_StartFrame(2.5f) == 0);
        assert(AAS_Time() == 2.5f && aasworld[5] == 4);
        assert(AAS_NearestEntity(origin, 1) == 0);
        {
            int info[35];
            info[34] = 7;
            AAS_EntityInfo(0, info);
            assert(info[34] == 0);
        }
        aasworld[0x124 / 4] = 0;
        assert(AAS_OriginOfMoverWithModelNum(1, origin) == 0);
    }
    return 0;
}
