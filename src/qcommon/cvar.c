/* cvar.c; the DC build keeps no hash table and has no cheat cvar. While the raster cvar is 0, it hides
   cvars without CVAR_PUBLIC. */
#define strcmp _builtin_strcmp
#define strcpy _builtin_strcpy
#define NULL 0
#define MAX_CVARS 400
#define MAX_STRING_TOKENS 256
#define MAX_INFO_STRING 1024
#define ERR_FATAL 0

#define CVAR_ARCHIVE 1
#define CVAR_USERINFO 2
#define CVAR_SERVERINFO 4
#define CVAR_INIT 16
#define CVAR_LATCH 32
#define CVAR_ROM 64
#define CVAR_USER_CREATED 128
#define CVAR_CHEAT 512
#define CVAR_PUBLIC 0x800

typedef enum {qfalse, qtrue} qboolean;
typedef void (*xcommand_t)(void);

typedef struct cvar_s {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    qboolean modified;
    int modificationCount;
    float value;
    int integer;
    struct cvar_s *next;
} cvar_t;

unsigned long strlen(const char *s);
char *strchr(const char *s, int c);
char *strcat(char *dest, const char *src);
int _builtin_strcmp(const char *s1, const char *s2);
char *_builtin_strcpy(char *dest, const char *src);
int sprintf(char *buf, const char *fmt, ...);
double atof(const char *s);
int atoi(const char *s);
void Com_Error(int level, const char *error, ...);
void Com_Printf(const char *msg, ...);
void Com_DPrintf(const char *msg, ...);
char *CopyString(const char *in);
void Z_Free(void *ptr);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Q_stricmp(const char *s1, const char *s2);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
int Com_Filter(char *filter, char *name, int casesensitive);
void Info_SetValueForKey(char *s, const char *key, const char *value);
int Cmd_Argc(void);
char *Cmd_Argv(int arg);
void Cmd_AddCommand(const char *cmd_name, xcommand_t function);
extern cvar_t *com_raster;

cvar_t *Cvar_Set2(const char *var_name, const char *value, qboolean force);

int cvar_modifiedFlags;
cvar_t *cvar_vars;
cvar_t cvar_indexes[MAX_CVARS];
int cvar_numIndexes;

qboolean Cvar_ValidateString(const char *s)
{
    if (!s) {
        return qfalse;
    }
    if (strchr(s, '\\')) {
        return qfalse;
    }
    if (strchr(s, '\"')) {
        return qfalse;
    }
    if (strchr(s, ';')) {
        return qfalse;
    }
    return qtrue;
}

cvar_t *Cvar_FindVar(const char *var_name)
{
    cvar_t *var;
    int check, hidden;

    check = 1;
    if (*var_name == '\\') {
        if (com_raster && !com_raster->integer) {
            check = 0;
        }
        var_name++;
    }
    hidden = !check;

    for (var = cvar_vars; var; var = var->next) {
        if (!Q_stricmp(var_name, var->name)) {
            if (hidden && !(var->flags & CVAR_PUBLIC)) {
                return NULL;
            }
            return var;
        }
    }

    return NULL;
}

float Cvar_VariableValue(const char *var_name)
{
    cvar_t *var;

    var = Cvar_FindVar(var_name);
    if (!var) {
        return 0;
    }
    return var->value;
}

int Cvar_VariableIntegerValue(const char *var_name)
{
    cvar_t *var;

    var = Cvar_FindVar(var_name);
    if (!var) {
        return 0;
    }
    return var->integer;
}

char *Cvar_VariableString(const char *var_name)
{
    cvar_t *var;

    var = Cvar_FindVar(var_name);
    if (!var) {
        return "";
    }
    return var->string;
}

void Cvar_VariableStringBuffer(const char *var_name, char *buffer, int bufsize)
{
    cvar_t *var;

    var = Cvar_FindVar(var_name);
    if (!var) {
        *buffer = 0;
    } else {
        Q_strncpyz(buffer, var->string, bufsize);
    }
}

void Cvar_CommandCompletion(void (*callback)(const char *s))
{
    cvar_t *var;
    int dev;

    dev = com_raster && com_raster->integer;
    for (var = cvar_vars; var; var = var->next) {
        if (!dev && !(var->flags & CVAR_PUBLIC)) {
            continue;
        }
        callback(var->name);
    }
}

cvar_t *Cvar_Get(const char *var_name, const char *var_value, int flags)
{
    cvar_t *var;

    if (!var_name || !var_value) {
        Com_Error(ERR_FATAL, "Cvar_Get: NULL parameter");
    }

    if (!Cvar_ValidateString(var_name)) {
        Com_DPrintf("invalid cvar name string: %s\n", var_name);
        var_name = "BADNAME";
    }

    var = Cvar_FindVar(var_name);
    if (var) {
        if ((var->flags & CVAR_USER_CREATED) && !(flags & CVAR_USER_CREATED) && var_value[0]) {
            var->flags &= ~CVAR_USER_CREATED;
            Z_Free(var->resetString);
            var->resetString = CopyString(var_value);
            cvar_modifiedFlags |= flags;
        }

        var->flags |= flags;

        if (!var->resetString[0]) {
            Z_Free(var->resetString);
            var->resetString = CopyString(var_value);
        } else if (var_value[0] && strcmp(var->resetString, var_value)) {
            Com_DPrintf("Warning: cvar \"%s\" given initial values: \"%s\" and \"%s\"\n", var_name, var->resetString, var_value);
        }

        if (var->latchedString) {
            char *s;

            s = var->latchedString;
            var->latchedString = NULL;
            Cvar_Set2(var_name, s, qtrue);
            Z_Free(s);
        }

        return var;
    }

    if (cvar_numIndexes == MAX_CVARS) {
        Com_Error(ERR_FATAL, "MAX_CVARS");
    }
    var = &cvar_indexes[cvar_numIndexes];
    cvar_numIndexes++;
    var->name = CopyString(var_name);
    var->string = CopyString(var_value);
    var->modified = qtrue;
    var->modificationCount = 1;
    var->value = atof(var->string);
    var->integer = atoi(var->string);
    var->resetString = CopyString(var_value);

    var->next = cvar_vars;
    cvar_vars = var;

    var->flags = flags;

    return var;
}

cvar_t *Cvar_Set2(const char *var_name, const char *value, qboolean force)
{
    cvar_t *var;

    if (!Cvar_ValidateString(var_name)) {
        Com_DPrintf("invalid cvar name string: %s\n", var_name);
        var_name = "BADNAME";
    }

    var = Cvar_FindVar(var_name);
    if (!var) {
        if (!value) {
            return NULL;
        }
        if (!force) {
            return Cvar_Get(var_name, value, CVAR_USER_CREATED);
        } else {
            return Cvar_Get(var_name, value, 0);
        }
    }

    if (!value) {
        value = var->resetString;
    }

    if (!force) {
        if (var->flags & CVAR_ROM) {
            Com_DPrintf("%s is read only.\n", var_name);
            return var;
        }

        if (var->flags & CVAR_INIT) {
            Com_DPrintf("%s is write protected.\n", var_name);
            return var;
        }

        if (var->flags & CVAR_LATCH) {
            if (var->latchedString) {
                if (strcmp(value, var->latchedString) == 0) {
                    return var;
                }
                Z_Free(var->latchedString);
            } else {
                if (strcmp(value, var->string) == 0) {
                    return var;
                }
            }

            cvar_modifiedFlags |= var->flags;
            var->latchedString = CopyString(value);
            var->modified = qtrue;
            var->modificationCount++;
            return var;
        }
    } else {
        if (var->latchedString) {
            Z_Free(var->latchedString);
            var->latchedString = NULL;
        }
    }

    if (!strcmp(value, var->string)) {
        return var;
    }

    cvar_modifiedFlags |= var->flags;

    var->modified = qtrue;
    var->modificationCount++;

    Z_Free(var->string);

    var->string = CopyString(value);
    var->value = atof(var->string);
    var->integer = atoi(var->string);

    return var;
}

void Cvar_Set(const char *var_name, const char *value)
{
    Cvar_Set2(var_name, value, qtrue);
}

void Cvar_SetValue(const char *var_name, float value)
{
    char val[32];

    if (value == (int)value) {
        Com_sprintf(val, sizeof(val), "%i", (int)value);
    } else {
        Com_sprintf(val, sizeof(val), "%f", value);
    }
    Cvar_Set(var_name, val);
}

void Cvar_Reset(const char *var_name)
{
    Cvar_Set2(var_name, NULL, qfalse);
}

void Cvar_SetCheatState(void)
{
    cvar_t *var;

    for (var = cvar_vars; var; var = var->next) {
        if (var->flags & CVAR_CHEAT) {
            Cvar_Set(var->name, var->resetString);
        }
    }
}

qboolean Cvar_Command(void)
{
    cvar_t *v;

    v = Cvar_FindVar(Cmd_Argv(0));
    if (!v) {
        return qfalse;
    }

    if (Cmd_Argc() == 1) {
        Com_Printf("^5\"%s\" is:\"%s^5\" default:\"%s^5\"\n", v->name, v->string, v->resetString);
        if (v->latchedString) {
            Com_Printf("^5latched: \"%s\"\n", v->latchedString);
        }
        return qtrue;
    }

    Cvar_Set2(v->name, Cmd_Argv(1), qfalse);
    return qtrue;
}

void Cvar_Set_f(void)
{
    int i, c, l, len;
    char combined[MAX_STRING_TOKENS];

    c = Cmd_Argc();
    if (c < 3) {
        Com_Printf("usage: set <variable> <value>\n");
        return;
    }

    combined[0] = 0;
    l = 0;
    for (i = 2; i < c; i++) {
        len = strlen(Cmd_Argv(i) + 1);
        if (l + len >= MAX_STRING_TOKENS - 2) {
            break;
        }
        strcat(combined, Cmd_Argv(i));
        if (i != c - 1) {
            strcat(combined, " ");
        }
        l += len;
    }
    Cvar_Set2(Cmd_Argv(1), combined, qfalse);
}

void Cvar_Reset_f(void)
{
    if (Cmd_Argc() == 2) {
        Cvar_Reset(Cmd_Argv(1));
    }
}

void Cvar_List_f(void)
{
    cvar_t *var;
    int i;
    char *match;
    int dev;

    if (Cmd_Argc() > 1) {
        match = Cmd_Argv(1);
    } else {
        match = NULL;
    }

    dev = com_raster && com_raster->integer;
    i = 0;
    for (var = cvar_vars; var; var = var->next) {
        if (!dev && !(var->flags & CVAR_PUBLIC)) {
            continue;
        }
        if (match && !Com_Filter(match, var->name, qfalse)) {
            continue;
        }

        if (var->flags & CVAR_SERVERINFO) {
            Com_Printf("^5S");
        } else {
            Com_Printf(" ");
        }
        if (var->flags & CVAR_USERINFO) {
            Com_Printf("^5U");
        } else {
            Com_Printf(" ");
        }
        if (var->flags & CVAR_ROM) {
            Com_Printf("^5R");
        } else {
            Com_Printf(" ");
        }
        if (var->flags & CVAR_INIT) {
            Com_Printf("^5I");
        } else {
            Com_Printf(" ");
        }
        if (var->flags & CVAR_ARCHIVE) {
            Com_Printf("^5A");
        } else {
            Com_Printf(" ");
        }
        if (var->flags & CVAR_LATCH) {
            Com_Printf("^5L");
        } else {
            Com_Printf(" ");
        }
        if (var->flags & CVAR_CHEAT) {
            Com_Printf("^5C");
        } else {
            Com_Printf(" ");
        }

        Com_Printf("^5 %s \"%s\"\n", var->name, var->string);
        i++;
    }

    Com_Printf("^5\n%i total cvars\n", i);
}

char *Cvar_InfoString(int bit)
{
    static char info[MAX_INFO_STRING];
    cvar_t *var;

    info[0] = 0;

    for (var = cvar_vars; var; var = var->next) {
        if (var->flags & bit) {
            Info_SetValueForKey(info, var->name, var->string);
        }
    }
    return info;
}

/* Builds userinfo for one split-screen player, preferring the "<name><player>" cvar when it exists. */
void Cvar_UserinfoForPlayer(int player, char *info)
{
    cvar_t *var, *v;
    char key[32];
    char *s;

    info[0] = 0;

    for (var = cvar_vars; var; var = var->next) {
        if (var->flags & CVAR_USERINFO) {
            sprintf(key, "%s%d", var->name, player);
            v = Cvar_FindVar(key);
            if (!v) {
                s = var->string;
            } else {
                s = v->string;
            }
            Info_SetValueForKey(info, var->name, s);
        }
    }
}

/* Writes archived cvars as name/value strings, then 0xff 0xff 0 once. A name ending in 0-3 goes only to that
   player, with the digit set to 0; all other names go to every player. */
char *Cvar_PackPlayerVars(int player, char *out)
{
    cvar_t *var;
    char name[64];
    int len;
    char c;
    int suffix;

    var = cvar_vars;
    suffix = player + '0';
    for (; var; var = var->next) {
        if (!(var->flags & CVAR_ARCHIVE)) {
            continue;
        }
        strcpy(name, var->name);
        len = strlen(name);
        if (len > 0) {
            c = name[len - 1];
            if (c >= '0' && c <= '3') {
                if (c != suffix) {
                    continue;
                }
                name[len - 1] = '0';
            }
            out += sprintf(out, "%s", name) + 1;
            out += sprintf(out, "%s", var->string) + 1;
        }
    }
    *out++ = -1;
    *out++ = -1;
    *out++ = 0;
    return out;
}

void Cvar_Init(void)
{
    Cmd_AddCommand("set", Cvar_Set_f);
    Cmd_AddCommand("reset", Cvar_Reset_f);
    Cmd_AddCommand("cvarlist", Cvar_List_f);
}
