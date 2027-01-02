/* cmd.c; the DC build has no exec, vstr or echo commands. While com_raster is 0, only names registered with a
   '!' prefix are listed, completed or accepted after a backslash. */
#define strcmp _builtin_strcmp
#ifdef __GNUC__
/* Host build only: Cmd_Argv compares an unsigned index with the signed count. */
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#define NULL 0
#define MAX_CMD_BUFFER 1024
#define MAX_CMD_LINE 1024
#define MAX_STRING_TOKENS 256
#define BIG_INFO_STRING 1024
#define MAX_STRING_CHARS 1024
#define ERR_FATAL 0

typedef enum {qfalse, qtrue} qboolean;
typedef unsigned char byte;
typedef void (*xcommand_t)(void);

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
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    qboolean modified;
    int modificationCount;
    float value;
    int integer;
} cvar_t;

typedef struct cmd_function_s {
    struct cmd_function_s *next;
    char *name;
    xcommand_t function;
} cmd_function_t;

typedef enum {
    EXEC_NOW,
    EXEC_INSERT,
    EXEC_APPEND
} cbufExec_t;

unsigned long strlen(const char *s);
char *strcat(char *dest, const char *src);
int _builtin_strcmp(const char *s1, const char *s2);
int atoi(const char *s);
void *memmove(void *dest, const void *src, unsigned long n);
void Com_Memcpy(void *dest, const void *src, int count);
void MSG_Init(msg_t *msg, byte *data, int length);
void MSG_WriteData(msg_t *msg, const void *data, int length);
void Com_Error(int level, const char *error, ...);
void Com_Printf(const char *msg, ...);
void Com_DPrintf(const char *msg, ...);
void *Z_Malloc(int size);
void Z_FreeBlock(void *ptr);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Q_stricmp(const char *s1, const char *s2);
int Com_Filter(char *filter, char *name, int casesensitive);
qboolean Cvar_Command(void);
qboolean SV_GameCommand(void);
qboolean UI_ConsoleCommand(void);
void CL_ForwardCommandToServer(void);
extern cvar_t *com_raster;

void Cmd_ExecuteString(const char *text);
char *Cmd_Argv(int arg);
int Cmd_Argc(void);

int cmd_wait;
msg_t cmd_text;
byte cmd_text_buf[MAX_CMD_BUFFER];
int g_8c3e8f8c;

static int cmd_argc;
static char *cmd_argv[MAX_STRING_TOKENS];
static char cmd_tokenized[BIG_INFO_STRING + MAX_STRING_TOKENS];
static cmd_function_t *cmd_functions;

void Cbuf_Init(void)
{
    MSG_Init(&cmd_text, cmd_text_buf, sizeof(cmd_text_buf));
}

qboolean Cbuf_IsEmpty(void)
{
    return !cmd_text.cursize;
}

void Cbuf_AddText(const char *text)
{
    int l;

    l = strlen(text);
    if (cmd_text.cursize + l >= cmd_text.maxsize) {
        Com_DPrintf("Cbuf_AddText: overflow\n");
        return;
    }
    MSG_WriteData(&cmd_text, text, strlen(text));
}

void Cbuf_InsertText(const char *text)
{
    int len;
    int i;

    len = strlen(text) + 1;
    if (len + cmd_text.cursize > cmd_text.maxsize) {
        Com_DPrintf("Cbuf_InsertText overflowed\n");
        return;
    }

    for (i = cmd_text.cursize - 1; i >= 0; i--) {
        cmd_text.data[i + len] = cmd_text.data[i];
    }

    Com_Memcpy(cmd_text.data, text, len - 1);
    cmd_text.data[len - 1] = '\n';
    cmd_text.cursize += len;
}

void Cbuf_ExecuteText(int exec_when, const char *text)
{
    switch (exec_when) {
    case EXEC_NOW:
        Cmd_ExecuteString(text);
        break;
    case EXEC_INSERT:
        Cbuf_InsertText(text);
        break;
    case EXEC_APPEND:
        Cbuf_AddText(text);
        break;
    default:
        Com_Error(ERR_FATAL, "Cbuf_ExecuteText: bad exec_when");
    }
}

void Cbuf_Execute(void)
{
    int i;
    char *text;
    char line[MAX_CMD_LINE];
    int quotes;

    while (cmd_text.cursize) {
        if (cmd_wait) {
            cmd_wait--;
            break;
        }

        text = (char *)cmd_text.data;

        quotes = 0;
        for (i = 0; i < cmd_text.cursize; i++) {
            if (text[i] == '"') {
                quotes++;
            }
            if (!(quotes & 1) && text[i] == ';') {
                break;
            }
            if (text[i] == '\n' || text[i] == '\r') {
                break;
            }
        }

        Com_Memcpy(line, text, i);
        line[i] = 0;

        if (i == cmd_text.cursize) {
            cmd_text.cursize = 0;
        } else {
            i++;
            cmd_text.cursize -= i;
            memmove(text, text + i, cmd_text.cursize);
        }

        Cmd_ExecuteString(line);
    }
}

void Cmd_Wait_f(void)
{
    if (Cmd_Argc() == 2) {
        cmd_wait = atoi(Cmd_Argv(1));
    } else {
        cmd_wait = 1;
    }
}

int Cmd_Argc(void)
{
    return cmd_argc;
}

char *Cmd_Argv(int arg)
{
    if ((unsigned)arg >= cmd_argc) {
        return "";
    }
    return cmd_argv[arg];
}

void Cmd_ArgvBuffer(int arg, char *buffer, int bufferLength)
{
    Q_strncpyz(buffer, Cmd_Argv(arg), bufferLength);
}

char *Cmd_Args(void)
{
    static char cmd_args[MAX_STRING_CHARS];
    int i;

    cmd_args[0] = 0;
    for (i = 1; i < cmd_argc; i++) {
        strcat(cmd_args, cmd_argv[i]);
        if (i != cmd_argc) {
            strcat(cmd_args, " ");
        }
    }
    return cmd_args;
}

void Cmd_ArgsBuffer(char *buffer, int bufferLength)
{
    Q_strncpyz(buffer, Cmd_Args(), bufferLength);
}

void Cmd_TokenizeString(const char *text_in)
{
    const char *text;
    char *textOut;

    cmd_argc = 0;
    if (!text_in) {
        return;
    }

    text = text_in;
    textOut = cmd_tokenized;

    while (1) {
        if (cmd_argc == MAX_STRING_TOKENS) {
            return;
        }

        while (1) {
            while (*text && *text <= ' ') {
                text++;
            }
            if (!*text) {
                return;
            }

            if (text[0] == '/' && text[1] == '/') {
                return;
            }

            if (text[0] == '/' && text[1] == '*') {
                while (*text && (text[0] != '*' || text[1] != '/')) {
                    text++;
                }
                if (!*text) {
                    return;
                }
                text += 2;
            } else {
                break;
            }
        }

        if (*text == '"') {
            cmd_argv[cmd_argc] = textOut;
            cmd_argc++;
            text++;
            while (*text && *text != '"') {
                *textOut++ = *text++;
            }
            *textOut++ = 0;
            if (!*text) {
                return;
            }
            text++;
            continue;
        }

        cmd_argv[cmd_argc] = textOut;
        cmd_argc++;

        while (*text > ' ') {
            if (text[0] == '"') {
                break;
            }
            if (text[0] == '/' && text[1] == '/') {
                break;
            }
            if (text[0] == '/' && text[1] == '*') {
                break;
            }
            *textOut++ = *text++;
        }

        *textOut++ = 0;

        if (!*text) {
            return;
        }
    }
}

void Cmd_AddCommand(const char *cmd_name, xcommand_t function)
{
    cmd_function_t *cmd;

    for (cmd = cmd_functions; cmd; cmd = cmd->next) {
        if (!strcmp(cmd_name, cmd->name)) {
            return;
        }
    }

    cmd = Z_Malloc(sizeof(cmd_function_t));
    cmd->name = (char *)cmd_name;
    cmd->function = function;
    cmd->next = cmd_functions;
    cmd_functions = cmd;
}

void Cmd_RemoveCommand(const char *cmd_name)
{
    cmd_function_t *cmd, **back;

    back = &cmd_functions;
    while (1) {
        cmd = *back;
        if (!cmd) {
            return;
        }
        if (!strcmp(cmd_name, cmd->name)) {
            *back = cmd->next;
            Z_FreeBlock(cmd);
            return;
        }
        back = &cmd->next;
    }
}

void Cmd_CommandCompletion(void (*callback)(const char *s))
{
    cmd_function_t *cmd;
    char *name;
    int dev;

    dev = com_raster && com_raster->integer;
    for (cmd = cmd_functions; cmd; cmd = cmd->next) {
        name = cmd->name;
        if (*name == '!') {
            name++;
        } else if (!dev) {
            continue;
        }
        callback(name);
    }
}

void Cmd_ExecuteString(const char *text)
{
    cmd_function_t *cmd, **prev;
    char *name, *cmdname;
    int check, hidden;

    Cmd_TokenizeString(text);
    if (!Cmd_Argc()) {
        return;
    }

    name = cmd_argv[0];
    check = 1;
    if (*name == '\\') {
        if (com_raster && !com_raster->integer) {
            check = 0;
        }
        name++;
    }
    hidden = !check;

    prev = &cmd_functions;
    while (*prev) {
        cmd = *prev;
        cmdname = cmd->name;
        if (*cmdname == '!') {
            cmdname++;
        }
        if (!Q_stricmp(name, cmdname)) {
            if (hidden && cmd->name[0] != '!') {
                Com_Printf("^5Unknown command \"%s\"\n", name);
                return;
            }

            *prev = cmd->next;
            cmd->next = cmd_functions;
            cmd_functions = cmd;

            if (cmd->function) {
                cmd->function();
                return;
            }
            break;
        }
        prev = &cmd->next;
    }

    if (Cvar_Command()) {
        return;
    }
    if (SV_GameCommand()) {
        return;
    }
    if (UI_ConsoleCommand()) {
        return;
    }
    CL_ForwardCommandToServer();
}

void Cmd_List_f(void)
{
    cmd_function_t *cmd;
    int i;
    char *match;
    char *name;
    int dev;

    if (Cmd_Argc() > 1) {
        match = Cmd_Argv(1);
    } else {
        match = NULL;
    }

    dev = com_raster && com_raster->integer;
    i = 0;
    for (cmd = cmd_functions; cmd; cmd = cmd->next) {
        name = cmd->name;
        if (!dev && *name != '!') {
            continue;
        }
        if (*name == '!') {
            name++;
        }
        if (match && !Com_Filter(match, name, qfalse)) {
            continue;
        }
        Com_Printf("^5%s\n", name);
        i++;
    }
    Com_Printf("^5%i commands\n", i);
}

void Cmd_Init(void)
{
    Cmd_AddCommand("!help", Cmd_List_f);
    Cmd_AddCommand("wait", Cmd_Wait_f);
}
