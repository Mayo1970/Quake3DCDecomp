/* l_precomp.c; the DC build uses 64-byte tokens and paths and has no __STDC__ builtin. */
#define strcmp _builtin_strcmp
#ifdef __GNUC__
/* Host build only: PC_ExpandBuiltinDefine returns pointers to its local token, and the strncat
   bounds in PC_StringizeTokens and PC_Directive_include can overrun their buffers. */
#pragma GCC diagnostic ignored "-Wdangling-pointer"
#pragma GCC diagnostic ignored "-Wstringop-overflow"
#endif
#define strcpy _builtin_strcpy
#define MAX_TOKEN 64
#define MAX_PATH 64
#define PRT_MESSAGE 1
#define PRT_WARNING 2
#define PRT_ERROR 3
#define ERR_FATAL 0
#define PATHSEPERATOR_CHAR '/'
#define PATHSEPERATOR_STR "/"
#define DEFINE_FIXED 0x0001
#define BUILTIN_LINE 1
#define BUILTIN_FILE 2
#define BUILTIN_DATE 3
#define BUILTIN_TIME 4
#define BUILTIN_STDC 5
#define INDENT_IF 0x0001
#define INDENT_ELSE 0x0002
#define INDENT_ELIF 0x0004
#define INDENT_IFDEF 0x0008
#define INDENT_IFNDEF 0x0010
#define SCFL_NOERRORS 0x0001
#define SCFL_NOWARNINGS 0x0002
#define TT_STRING 1
#define TT_LITERAL 2
#define TT_NUMBER 3
#define TT_NAME 4
#define TT_PUNCTUATION 5
#define TT_DECIMAL 0x0008
#define TT_HEX 0x0100
#define TT_OCTAL 0x0200
#define TT_BINARY 0x0400
#define TT_FLOAT 0x0800
#define TT_INTEGER 0x1000
#define TT_LONG 0x2000
#define TT_UNSIGNED 0x4000
#define P_RSHIFT_ASSIGN 1
#define P_LSHIFT_ASSIGN 2
#define P_PARMS 3
#define P_PRECOMPMERGE 4
#define P_LOGIC_AND 5
#define P_LOGIC_OR 6
#define P_LOGIC_GEQ 7
#define P_LOGIC_LEQ 8
#define P_LOGIC_EQ 9
#define P_LOGIC_UNEQ 10
#define P_MUL_ASSIGN 11
#define P_DIV_ASSIGN 12
#define P_MOD_ASSIGN 13
#define P_ADD_ASSIGN 14
#define P_SUB_ASSIGN 15
#define P_INC 16
#define P_DEC 17
#define P_BIN_AND_ASSIGN 18
#define P_BIN_OR_ASSIGN 19
#define P_BIN_XOR_ASSIGN 20
#define P_RSHIFT 21
#define P_LSHIFT 22
#define P_POINTERREF 23
#define P_CPP1 24
#define P_CPP2 25
#define P_MUL 26
#define P_DIV 27
#define P_MOD 28
#define P_ADD 29
#define P_SUB 30
#define P_ASSIGN 31
#define P_BIN_AND 32
#define P_BIN_OR 33
#define P_BIN_XOR 34
#define P_BIN_NOT 35
#define P_LOGIC_NOT 36
#define P_LOGIC_GREATER 37
#define P_LOGIC_LESS 38
#define P_REF 39
#define P_COMMA 40
#define P_SEMICOLON 41
#define P_COLON 42
#define P_QUESTIONMARK 43
#define P_PARENTHESESOPEN 44
#define P_PARENTHESESCLOSE 45
#define P_BRACEOPEN 46
#define P_BRACECLOSE 47
#define P_SQBRACKETOPEN 48
#define P_SQBRACKETCLOSE 49
#define P_BACKSLASH 50
#define P_PRECOMP 51
#define P_DOLLAR 52
#define MAX_DEFINEPARMS 128
#define DEFINEHASHSIZE 1024
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

typedef struct punctuation_s {
    char *p;
    int n;
    struct punctuation_s *next;
} punctuation_t;

typedef struct token_s {
    char string[MAX_TOKEN];
    int type;
    int subtype;
    unsigned long intvalue;
    float floatvalue;
    char *whitespace_p;
    char *endwhitespace_p;
    int line;
    int linescrossed;
    struct token_s *next;
} token_t;

typedef struct script_s {
    char filename[MAX_PATH];
    char *buffer;
    char *script_p;
    char *end_p;
    char *lastscript_p;
    char *whitespace_p;
    char *endwhitespace_p;
    int length;
    int line;
    int lastline;
    int tokenavailable;
    int flags;
    punctuation_t *punctuations;
    punctuation_t **punctuationtable;
    token_t token;
    struct script_s *next;
} script_t;

typedef struct define_s {
    char *name;
    int flags;
    int builtin;
    int numparms;
    token_t *parms;
    token_t *tokens;
    struct define_s *next;
    struct define_s *hashnext;
} define_t;

typedef struct indent_s {
    int type;
    int skip;
    script_t *script;
    struct indent_s *next;
} indent_t;

typedef struct source_s {
    char filename[MAX_PATH];
    char includepath[MAX_PATH];
    punctuation_t *punctuations;
    script_t *scriptstack;
    token_t *tokens;
    define_t *defines;
    define_t **definehash;
    indent_t *indentstack;
    int skip;
    token_t token;
} source_t;

typedef struct directive_s {
    char *name;
    int (*func)(source_t *source);
} directive_t;

void BotImport_Print(int type, char *fmt, ...);
int Q_vsnprintf(char *dest, const char *fmt, char *args, int size);
void Com_Error(int level, const char *fmt, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
int sprintf(char *s, const char *fmt, ...);
int Q_stricmp(const char *s1, const char *s2);
unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, unsigned long n);
char *strcat(char *d, const char *s);
char *strncat(char *d, const char *s, unsigned long n);
int strcmp(const char *a, const char *b);
void *memset(void *d, int c, unsigned long n);
void *fn_8c055d78(void *d, const void *s, unsigned long n);
int abs(int n);
typedef long time_t;
time_t time(time_t *t);
char *ctime(const time_t *t);
void free(void *p);
#define fabs _builtin_fabsf
float _builtin_fabsf(float);
void *GetMemory(unsigned long size);
void *GetClearedMemory(unsigned long size);
void FreeMemory(void *ptr);
int PS_ReadToken(script_t *script, token_t *token);
int EndOfScript(script_t *script);
int PS_ExpectTokenString(script_t *script, char *string);
script_t *LoadScriptFile(const char *filename);
script_t *LoadScriptMemory(char *ptr, int length, char *name);
void FreeScript(script_t *script);
void SetScriptPunctuations(script_t *script, punctuation_t *p);
void StripDoubleQuotes(char *string);
char *PunctuationFromNum(script_t *script, int num);

void SourceError(source_t *source, char *str, ...);
void SourceWarning(source_t *source, char *str, ...);
void PC_PushIndent(source_t *source, int type, int skip);
void PC_PopIndent(source_t *source, int *type, int *skip);
void PC_PushScript(source_t *source, script_t *script);
void PC_InitTokenHeap(void);
token_t *PC_CopyToken(token_t *token);
void PC_FreeToken(token_t *token);
int PC_ReadSourceToken(source_t *source, token_t *token);
int PC_UnreadSourceToken(source_t *source, token_t *token);
int PC_ReadDefineParms(source_t *source, define_t *define, token_t **parms, int maxparms);
int PC_StringizeTokens(token_t *tokens, token_t *token);
int PC_MergeTokens(token_t *t1, token_t *t2);
void PC_PrintDefineHashTable(define_t **definehash);
int PC_NameHash(char *name);
void PC_AddDefineToHash(define_t *define, define_t **definehash);
define_t *PC_FindHashedDefine(define_t **definehash, char *name);
define_t *PC_FindDefine(define_t *defines, char *name);
int PC_FindDefineParm(define_t *define, char *name);
void PC_FreeDefine(define_t *define);
void PC_AddBuiltinDefines(source_t *source);
int PC_ExpandBuiltinDefine(source_t *source, define_t *define, token_t **firsttoken, token_t **lasttoken);
int PC_ExpandDefine(source_t *source, define_t *define, token_t **firsttoken, token_t **lasttoken);
int PC_ExpandDefineIntoSource(source_t *source, define_t *define);
void PC_ConvertPath(char *path);
int PC_Directive_include(source_t *source);
int PC_ReadLine(source_t *source, token_t *token);
int PC_WhiteSpaceBeforeToken(token_t *token);
void PC_ClearTokenWhiteSpace(token_t *token);
int PC_Directive_undef(source_t *source);
int PC_Directive_define(source_t *source);
define_t *PC_DefineFromString(char *string);
int PC_AddDefine(source_t *source, char *string);
int PC_AddGlobalDefine(char *string);
int PC_RemoveGlobalDefine(char *name);
void PC_RemoveAllGlobalDefines(void);
define_t *PC_CopyDefine(source_t *source, define_t *define);
void PC_AddGlobalDefinesToSource(source_t *source);
int PC_Directive_if_def(source_t *source, int type);
int PC_Directive_ifdef(source_t *source);
int PC_Directive_ifndef(source_t *source);
int PC_Directive_else(source_t *source);
int PC_Directive_endif(source_t *source);
int PC_OperatorPriority(int op);
int PC_EvaluateTokens(source_t *source, token_t *tokens, signed long int *intvalue,
                                                                    double *floatvalue, int integer);
int PC_Evaluate(source_t *source, signed long int *intvalue,
                                                double *floatvalue, int integer);
int PC_DollarEvaluate(source_t *source, signed long int *intvalue,
                                                double *floatvalue, int integer);
int PC_Directive_elif(source_t *source);
int PC_Directive_if(source_t *source);
int PC_Directive_line(source_t *source);
int PC_Directive_error(source_t *source);
int PC_Directive_pragma(source_t *source);
void UnreadSignToken(source_t *source);
int PC_Directive_eval(source_t *source);
int PC_Directive_evalfloat(source_t *source);
int PC_ReadDirective(source_t *source);
int PC_DollarDirective_evalint(source_t *source);
int PC_DollarDirective_evalfloat(source_t *source);
int PC_ReadDollarDirective(source_t *source);
int PC_ReadToken(source_t *source, token_t *token);
int PC_ExpectTokenString(source_t *source, char *string);
int PC_ExpectTokenType(source_t *source, int type, int subtype, token_t *token);
int PC_ExpectAnyToken(source_t *source, token_t *token);
int PC_CheckTokenString(source_t *source, char *string);
int PC_CheckTokenType(source_t *source, int type, int subtype, token_t *token);
int PC_SkipUntilString(source_t *source, char *string);
void PC_UnreadLastToken(source_t *source);
void PC_UnreadToken(source_t *source, token_t *token);
void PC_SetIncludePath(source_t *source, char *path);
void PC_SetPunctuations(source_t *source, punctuation_t *p);
source_t *LoadSourceFile(const char *filename);
source_t *LoadSourceMemory(char *ptr, int length, char *name);
void FreeSource(source_t *source);

extern int numtokens;

extern define_t *globaldefines;

void SourceError(source_t *source, char *str, ...)
{
    char text[128];
    char *ap;

    VA_START(ap, str);
    Q_vsnprintf(text, str, ap, sizeof(text));
    BotImport_Print(PRT_ERROR, "file %s, line %d: %s\n", source->scriptstack->filename, source->scriptstack->line, text);
}

void SourceWarning(source_t *source, char *str, ...)
{
    char text[128];
    char *ap;

    VA_START(ap, str);
    Q_vsnprintf(text, str, ap, sizeof(text));
    BotImport_Print(PRT_WARNING, "file %s, line %d: %s\n", source->scriptstack->filename, source->scriptstack->line, text);
}

void PC_PushIndent(source_t *source, int type, int skip)
{
    indent_t *indent;

    indent = (indent_t *) GetMemory(sizeof(indent_t));
    indent->type = type;
    indent->script = source->scriptstack;
    indent->skip = (skip != 0);
    source->skip += indent->skip;
    indent->next = source->indentstack;
    source->indentstack = indent;
}

void PC_PopIndent(source_t *source, int *type, int *skip)
{
    indent_t *indent;

    *type = 0;
    *skip = 0;

    indent = source->indentstack;
    if (!indent) return;

    if (source->indentstack->script != source->scriptstack) return;

    *type = indent->type;
    *skip = indent->skip;
    source->indentstack = source->indentstack->next;
    source->skip -= indent->skip;
    FreeMemory(indent);
}

void PC_PushScript(source_t *source, script_t *script)
{
    script_t *s;

    for (s = source->scriptstack; s; s = s->next) {
        if (!Q_stricmp(s->filename, script->filename)) {
            SourceError(source, "%s recursively included", script->filename);
            return;
        }
    }

    script->next = source->scriptstack;
    source->scriptstack = script;
}

void PC_InitTokenHeap(void)
{
    
}

token_t *PC_CopyToken(token_t *token)
{
    token_t *t;

    t = (token_t *) GetMemory(sizeof(token_t));

    if (!t) {
        Com_Error(ERR_FATAL, "out of token space\n");
        return (void *)0;
    }

    fn_8c055d78(t, token, sizeof(token_t));
    t->next = (void *)0;
    numtokens++;
    return t;
}

void PC_FreeToken(token_t *token)
{

    FreeMemory(token);

    numtokens--;
}

int PC_ReadSourceToken(source_t *source, token_t *token)
{
    token_t *t;
    script_t *script;
    int type, skip;

    while (!source->tokens) {

        if (PS_ReadToken(source->scriptstack, token)) return 1;

        if (EndOfScript(source->scriptstack)) {

            while (source->indentstack &&
                    source->indentstack->script == source->scriptstack) {
                SourceWarning(source, "missing #endif");
                PC_PopIndent(source, &type, &skip);
            }
        }

        if (!source->scriptstack->next) return 0;

        script = source->scriptstack;
        source->scriptstack = source->scriptstack->next;
        FreeScript(script);
    }

    fn_8c055d78(token, source->tokens, sizeof(token_t));

    t = source->tokens;
    source->tokens = source->tokens->next;
    PC_FreeToken(t);
    return 1;
}

int PC_UnreadSourceToken(source_t *source, token_t *token)
{
    token_t *t;

    t = PC_CopyToken(token);
    t->next = source->tokens;
    source->tokens = t;
    return 1;
}

int PC_ReadDefineParms(source_t *source, define_t *define, token_t **parms, int maxparms)
{
    token_t token, *t, *last;
    int i, done, lastcomma, numparms, indent;

    if (!PC_ReadSourceToken(source, &token)) {
        SourceError(source, "define %s missing parms", define->name);
        return 0;
    }

    if (define->numparms > maxparms) {
        SourceError(source, "define with more than %d parameters", maxparms);
        return 0;
    }

    for (i = 0; i < define->numparms; i++) parms[i] = (void *)0;

    if (strcmp(token.string, "(")) {
        PC_UnreadSourceToken(source, &token);
        SourceError(source, "define %s missing parms", define->name);
        return 0;
    }

    for (done = 0, numparms = 0, indent = 0; !done;) {
        if (numparms >= maxparms) {
            SourceError(source, "define %s with too many parms", define->name);
            return 0;
        }
        if (numparms >= define->numparms) {
            SourceWarning(source, "define %s has too many parms", define->name);
            return 0;
        }
        parms[numparms] = (void *)0;
        lastcomma = 1;
        last = (void *)0;
        while (!done) {

            if (!PC_ReadSourceToken(source, &token)) {
                SourceError(source, "define %s incomplete", define->name);
                return 0;
            }

            if (!strcmp(token.string, ",")) {
                if (indent <= 0) {
                    if (lastcomma) SourceWarning(source, "too many comma's");
                    lastcomma = 1;
                    break;
                }
            }
            lastcomma = 0;

            if (!strcmp(token.string, "(")) {
                indent++;
                continue;
            } else if (!strcmp(token.string, ")")) {
                if (--indent <= 0) {
                    if (!parms[define->numparms-1]) {
                        SourceWarning(source, "too few define parms");
                    }
                    done = 1;
                    break;
                }
            }

            if (numparms < define->numparms) {

                t = PC_CopyToken(&token);
                t->next = (void *)0;
                if (last) last->next = t;
                else parms[numparms] = t;
                last = t;
            }
        }
        numparms++;
    }
    return 1;
}

int PC_StringizeTokens(token_t *tokens, token_t *token)
{
    token_t *t;

    token->type = TT_STRING;
    token->whitespace_p = (void *)0;
    token->endwhitespace_p = (void *)0;
    token->string[0] = '\0';
    strcat(token->string, "\"");
    for (t = tokens; t; t = t->next) {
        strncat(token->string, t->string, MAX_TOKEN - strlen(token->string));
    }
    strncat(token->string, "\"", MAX_TOKEN - strlen(token->string));
    return 1;
}

int PC_MergeTokens(token_t *t1, token_t *t2)
{

    if (t1->type == TT_NAME && (t2->type == TT_NAME || t2->type == TT_NUMBER)) {
        strcat(t1->string, t2->string);
        return 1;
    }

    if (t1->type == TT_STRING && t2->type == TT_STRING) {

        t1->string[strlen(t1->string)-1] = '\0';

        strcat(t1->string, &t2->string[1]);
        return 1;
    }

    return 0;
}

void PC_PrintDefineHashTable(define_t **definehash)
{
    (void)definehash;
}

int PC_NameHash(char *name)
{
    int hash, i;

    hash = 0;
    for (i = 0; name[i] != '\0'; i++) {
        hash += name[i] * (119 + i);

    }
    hash = (hash ^ (hash >> 10) ^ (hash >> 20)) & (DEFINEHASHSIZE-1);
    return hash;
}

void PC_AddDefineToHash(define_t *define, define_t **definehash)
{
    int hash;

    hash = PC_NameHash(define->name);
    define->hashnext = definehash[hash];
    definehash[hash] = define;
}

define_t *PC_FindHashedDefine(define_t **definehash, char *name)
{
    define_t *d;
    int hash;

    hash = PC_NameHash(name);
    for (d = definehash[hash]; d; d = d->hashnext) {
        if (!strcmp(d->name, name)) return d;
    }
    return (void *)0;
}

define_t *PC_FindDefine(define_t *defines, char *name)
{
    define_t *d;

    for (d = defines; d; d = d->next) {
        if (!strcmp(d->name, name)) return d;
    }
    return (void *)0;
}

int PC_FindDefineParm(define_t *define, char *name)
{
    token_t *p;
    int i;

    i = 0;
    for (p = define->parms; p; p = p->next) {
        if (!strcmp(p->string, name)) return i;
        i++;
    }
    return -1;
}

void PC_FreeDefine(define_t *define)
{
    token_t *t, *next;

    for (t = define->parms; t; t = next) {
        next = t->next;
        PC_FreeToken(t);
    }

    for (t = define->tokens; t; t = next) {
        next = t->next;
        PC_FreeToken(t);
    }

    FreeMemory(define);
}
void PC_AddBuiltinDefines(source_t *source)
{
    int i;
    define_t *define;
    struct builtin
    {
        char *string;
        int builtin;
    } builtin[] = {
        { "__LINE__", BUILTIN_LINE },
        { "__FILE__", BUILTIN_FILE },
        { "__DATE__", BUILTIN_DATE },
        { "__TIME__", BUILTIN_TIME },
        { (void *)0, 0 }
    };

    for (i = 0; builtin[i].string; i++) {
        define = (define_t *) GetMemory(sizeof(define_t) + strlen(builtin[i].string) + 1);
        memset(define, 0, sizeof(define_t));
        define->name = (char *) define + sizeof(define_t);
        strcpy(define->name, builtin[i].string);
        define->flags |= DEFINE_FIXED;
        define->builtin = builtin[i].builtin;

        PC_AddDefineToHash(define, source->definehash);
    }
}

int PC_ExpandBuiltinDefine(source_t *source, define_t *define, token_t **firsttoken, token_t **lasttoken)
{
    token_t token;

    fn_8c055d78(&token, &source->token, sizeof(token_t));
    switch (define->builtin) {
        case BUILTIN_LINE: {
            sprintf(token.string, "%d", source->token.line);
            token.intvalue = source->token.line;
            token.floatvalue = source->token.line;
            token.type = TT_NUMBER;
            token.subtype = TT_DECIMAL | TT_INTEGER;
            *firsttoken = &token;
            *lasttoken = &token;
            break;
        }
        case BUILTIN_FILE: {
            strcpy(token.string, source->scriptstack->filename);
            token.type = TT_NAME;
            token.subtype = strlen(token.string);
            *firsttoken = &token;
            *lasttoken = &token;
            break;
        }
        case BUILTIN_STDC:
        default: {
            *firsttoken = (void *)0;
            *lasttoken = (void *)0;
            break;
        }
    }
    return 1;
}

int PC_ExpandDefine(source_t *source, define_t *define, token_t **firsttoken, token_t **lasttoken)
{
    token_t *parms[MAX_DEFINEPARMS], *dt, *pt, *t;
    token_t *t1, *t2, *first, *last, *nextpt, token;
    int parmnum, i;

    if (define->builtin) {
        return PC_ExpandBuiltinDefine(source, define, firsttoken, lasttoken);
    }

    if (define->numparms) {
        if (!PC_ReadDefineParms(source, define, parms, MAX_DEFINEPARMS)) return 0;
    }

    first = (void *)0;
    last = (void *)0;

    for (dt = define->tokens; dt; dt = dt->next) {
        parmnum = -1;

        if (dt->type == TT_NAME) {
            parmnum = PC_FindDefineParm(define, dt->string);
        }

        if (parmnum >= 0) {
            for (pt = parms[parmnum]; pt; pt = pt->next) {
                t = PC_CopyToken(pt);

                t->next = (void *)0;
                if (last) last->next = t;
                else first = t;
                last = t;
            }
        } else {

            if (dt->string[0] == '#' && dt->string[1] == '\0') {

                if (dt->next) parmnum = PC_FindDefineParm(define, dt->next->string);
                else parmnum = -1;

                if (parmnum >= 0) {

                    dt = dt->next;

                    if (!PC_StringizeTokens(parms[parmnum], &token)) {
                        SourceError(source, "can't stringize tokens");
                        return 0;
                    }
                    t = PC_CopyToken(&token);
                } else {
                    SourceWarning(source, "stringizing operator without define parameter");
                    continue;
                }
            } else {
                t = PC_CopyToken(dt);
            }

            t->next = (void *)0;
            if (last) last->next = t;
            else first = t;
            last = t;
        }
    }

    for (t = first; t; ) {
        if (t->next) {

            if (t->next->string[0] == '#' && t->next->string[1] == '#') {
                t1 = t;
                t2 = t->next->next;
                if (t2) {
                    if (!PC_MergeTokens(t1, t2)) {
                        SourceError(source, "can't merge %s with %s", t1->string, t2->string);
                        return 0;
                    }
                    PC_FreeToken(t1->next);
                    t1->next = t2->next;
                    if (t2 == last) last = t1;
                    PC_FreeToken(t2);
                    continue;
                }
            }
        }
        t = t->next;
    }

    *firsttoken = first;
    *lasttoken = last;

    for (i = 0; i < define->numparms; i++) {
        for (pt = parms[i]; pt; pt = nextpt) {
            nextpt = pt->next;
            PC_FreeToken(pt);
        }
    }

    return 1;
}

int PC_ExpandDefineIntoSource(source_t *source, define_t *define)
{
    token_t *firsttoken, *lasttoken;

    if (!PC_ExpandDefine(source, define, &firsttoken, &lasttoken)) return 0;

    if (firsttoken && lasttoken) {
        lasttoken->next = source->tokens;
        source->tokens = firsttoken;
        return 1;
    }
    return 0;
}

void PC_ConvertPath(char *path)
{
    char *ptr;

    for (ptr = path; *ptr;) {
        if ((*ptr == '\\' || *ptr == '/') &&
                (*(ptr+1) == '\\' || *(ptr+1) == '/')) {
            strcpy(ptr, ptr+1);
        } else {
            ptr++;
        }
    }

    for (ptr = path; *ptr;) {
        if (*ptr == '/' || *ptr == '\\') *ptr = PATHSEPERATOR_CHAR;
        ptr++;
    }
}

int PC_Directive_include(source_t *source)
{
    script_t *script;
    token_t token;
    char path[MAX_PATH];

    if (source->skip > 0) return 1;

    if (!PC_ReadSourceToken(source, &token)) {
        SourceError(source, "#include without file name");
        return 0;
    }
    if (token.linescrossed > 0) {
        SourceError(source, "#include without file name");
        return 0;
    }
    if (token.type == TT_STRING) {
        StripDoubleQuotes(token.string);
        PC_ConvertPath(token.string);
        script = LoadScriptFile(token.string);
        if (!script) {
            strcpy(path, source->includepath);
            strcat(path, token.string);
            script = LoadScriptFile(path);
        }
    } else if (token.type == TT_PUNCTUATION && *token.string == '<') {
        strcpy(path, source->includepath);
        while (PC_ReadSourceToken(source, &token)) {
            if (token.linescrossed > 0) {
                PC_UnreadSourceToken(source, &token);
                break;
            }
            if (token.type == TT_PUNCTUATION && *token.string == '>') break;
            strncat(path, token.string, MAX_PATH);
        }
        if (*token.string != '>') {
            SourceWarning(source, "#include missing trailing >");
        }
        if (!strlen(path)) {
            SourceError(source, "#include without file name between < >");
            return 0;
        }
        PC_ConvertPath(path);
        script = LoadScriptFile(path);
    } else {
        SourceError(source, "#include without file name");
        return 0;
    }
    if (!script) {
        SourceError(source, "file %s not found", path);
        return 0;
    }
    PC_PushScript(source, script);
    return 1;
}

int PC_ReadLine(source_t *source, token_t *token)
{
    int crossline;

    crossline = 0;
    do {
        if (!PC_ReadSourceToken(source, token)) return 0;
        
        if (token->linescrossed > crossline) {
            PC_UnreadSourceToken(source, token);
            return 0;
        }
        crossline = 1;
    } while (!strcmp(token->string, "\\"));
    return 1;
}

int PC_WhiteSpaceBeforeToken(token_t *token)
{
    return token->endwhitespace_p - token->whitespace_p > 0;
}

void PC_ClearTokenWhiteSpace(token_t *token)
{
    token->whitespace_p = (void *)0;
    token->endwhitespace_p = (void *)0;
    token->linescrossed = 0;
}

int PC_Directive_undef(source_t *source)
{
    token_t token;
    define_t *define, *lastdefine;
    int hash;

    if (source->skip > 0) return 1;

    if (!PC_ReadLine(source, &token)) {
        SourceError(source, "undef without name");
        return 0;
    }
    if (token.type != TT_NAME) {
        PC_UnreadSourceToken(source, &token);
        SourceError(source, "expected name, found %s", token.string);
        return 0;
    }

    hash = PC_NameHash(token.string);
    for (lastdefine = (void *)0, define = source->definehash[hash]; define; define = define->hashnext) {
        if (!strcmp(define->name, token.string)) {
            if (define->flags & DEFINE_FIXED) {
                SourceWarning(source, "can't undef %s", token.string);
            } else {
                if (lastdefine) lastdefine->hashnext = define->hashnext;
                else source->definehash[hash] = define->hashnext;
                PC_FreeDefine(define);
            }
            break;
        }
        lastdefine = define;
    }
    return 1;
}

int PC_Directive_define(source_t *source)
{
    token_t token, *t, *last;
    define_t *define;

    if (source->skip > 0) return 1;

    if (!PC_ReadLine(source, &token)) {
        SourceError(source, "#define without name");
        return 0;
    }
    if (token.type != TT_NAME) {
        PC_UnreadSourceToken(source, &token);
        SourceError(source, "expected name after #define, found %s", token.string);
        return 0;
    }

    define = PC_FindHashedDefine(source->definehash, token.string);
    if (define) {
        if (define->flags & DEFINE_FIXED) {
            SourceError(source, "can't redefine %s", token.string);
            return 0;
        }
        SourceWarning(source, "redefinition of %s", token.string);

        PC_UnreadSourceToken(source, &token);
        if (!PC_Directive_undef(source)) return 0;

        define = PC_FindHashedDefine(source->definehash, token.string);
    }

    define = (define_t *) GetMemory(sizeof(define_t) + strlen(token.string) + 1);
    memset(define, 0, sizeof(define_t));
    define->name = (char *) define + sizeof(define_t);
    strcpy(define->name, token.string);

    PC_AddDefineToHash(define, source->definehash);

    if (!PC_ReadLine(source, &token)) return 1;

    if (!PC_WhiteSpaceBeforeToken(&token) && !strcmp(token.string, "(")) {

        last = (void *)0;
        if (!PC_CheckTokenString(source, ")")) {
            while (1) {
                if (!PC_ReadLine(source, &token)) {
                    SourceError(source, "expected define parameter");
                    return 0;
                }

                if (token.type != TT_NAME) {
                    SourceError(source, "invalid define parameter");
                    return 0;
                }

                if (PC_FindDefineParm(define, token.string) >= 0) {
                    SourceError(source, "two the same define parameters");
                    return 0;
                }

                t = PC_CopyToken(&token);
                PC_ClearTokenWhiteSpace(t);
                t->next = (void *)0;
                if (last) last->next = t;
                else define->parms = t;
                last = t;
                define->numparms++;

                if (!PC_ReadLine(source, &token)) {
                    SourceError(source, "define parameters not terminated");
                    return 0;
                }

                if (!strcmp(token.string, ")")) break;

                if (strcmp(token.string, ",")) {
                    SourceError(source, "define not terminated");
                    return 0;
                }
            }
        }
        if (!PC_ReadLine(source, &token)) return 1;
    }

    last = (void *)0;
    do {
        t = PC_CopyToken(&token);
        if (t->type == TT_NAME && !strcmp(t->string, define->name)) {
            SourceError(source, "recursive define (removed recursion)");
            continue;
        }
        PC_ClearTokenWhiteSpace(t);
        t->next = (void *)0;
        if (last) last->next = t;
        else define->tokens = t;
        last = t;
    } while (PC_ReadLine(source, &token));

    if (last) {

        if (!strcmp(define->tokens->string, "##") ||
                !strcmp(last->string, "##")) {
            SourceError(source, "define with misplaced ##");
            return 0;
        }
    }
    return 1;
}

define_t *PC_DefineFromString(char *string)
{
    script_t *script;
    source_t src;
    token_t *t;
    int res, i;
    define_t *def;

    PC_InitTokenHeap();

    script = LoadScriptMemory(string, strlen(string), "*extern");

    memset(&src, 0, sizeof(source_t));
    strncpy(src.filename, "*extern", MAX_PATH);
    src.scriptstack = script;
    src.definehash = GetClearedMemory(DEFINEHASHSIZE * sizeof(define_t *));

    res = PC_Directive_define(&src);

    for (t = src.tokens; t; t = src.tokens) {
        src.tokens = src.tokens->next;
        PC_FreeToken(t);
    }
    def = (void *)0;
    for (i = 0; i < DEFINEHASHSIZE; i++) {
        if (src.definehash[i]) {
            def = src.definehash[i];
            break;
        }
    }

    FreeMemory(src.definehash);

    FreeScript(script);

    if (res > 0) return def;

    if (src.defines) PC_FreeDefine(def);

    return (void *)0;
}

int PC_AddDefine(source_t *source, char *string)
{
    define_t *define;

    define = PC_DefineFromString(string);
    if (!define) return 0;
    PC_AddDefineToHash(define, source->definehash);
    return 1;
}

int PC_AddGlobalDefine(char *string)
{
    define_t *define;

    define = PC_DefineFromString(string);
    if (!define) return 0;
    define->next = globaldefines;
    globaldefines = define;
    return 1;
}

int PC_RemoveGlobalDefine(char *name)
{
    define_t *define;

    define = PC_FindDefine(globaldefines, name);
    if (define) {
        PC_FreeDefine(define);
        return 1;
    }
    return 0;
}

void PC_RemoveAllGlobalDefines(void)
{
    define_t *define;

    for (define = globaldefines; define; define = globaldefines) {
        globaldefines = globaldefines->next;
        PC_FreeDefine(define);
    }
    globaldefines = (void *)0;
}

define_t *PC_CopyDefine(source_t *source, define_t *define)
{
    define_t *newdefine;
    token_t *token, *newtoken, *lasttoken;

    (void)source;
    newdefine = (define_t *) GetMemory(sizeof(define_t) + strlen(define->name) + 1);

    newdefine->name = (char *) newdefine + sizeof(define_t);
    strcpy(newdefine->name, define->name);
    newdefine->flags = define->flags;
    newdefine->builtin = define->builtin;
    newdefine->numparms = define->numparms;

    newdefine->next = (void *)0;
    newdefine->hashnext = (void *)0;

    newdefine->tokens = (void *)0;
    for (lasttoken = (void *)0, token = define->tokens; token; token = token->next) {
        newtoken = PC_CopyToken(token);
        newtoken->next = (void *)0;
        if (lasttoken) lasttoken->next = newtoken;
        else newdefine->tokens = newtoken;
        lasttoken = newtoken;
    }

    newdefine->parms = (void *)0;
    for (lasttoken = (void *)0, token = define->parms; token; token = token->next) {
        newtoken = PC_CopyToken(token);
        newtoken->next = (void *)0;
        if (lasttoken) lasttoken->next = newtoken;
        else newdefine->parms = newtoken;
        lasttoken = newtoken;
    }
    return newdefine;
}

void PC_AddGlobalDefinesToSource(source_t *source)
{
    define_t *define, *newdefine;

    for (define = globaldefines; define; define = define->next) {
        newdefine = PC_CopyDefine(source, define);
        PC_AddDefineToHash(newdefine, source->definehash);
    }
}

int PC_Directive_if_def(source_t *source, int type)
{
    token_t token;
    define_t *d;
    int skip;

    if (!PC_ReadLine(source, &token)) {
        SourceError(source, "#ifdef without name");
        return 0;
    }
    if (token.type != TT_NAME) {
        PC_UnreadSourceToken(source, &token);
        SourceError(source, "expected name after #ifdef, found %s", token.string);
        return 0;
    }
    d = PC_FindHashedDefine(source->definehash, token.string);
    skip = (type == INDENT_IFDEF) == (d == (void *)0);
    PC_PushIndent(source, type, skip);
    return 1;
}

int PC_Directive_ifdef(source_t *source)
{
    return PC_Directive_if_def(source, INDENT_IFDEF);
}

int PC_Directive_ifndef(source_t *source)
{
    return PC_Directive_if_def(source, INDENT_IFNDEF);
}

int PC_Directive_else(source_t *source)
{
    int type, skip;

    PC_PopIndent(source, &type, &skip);
    if (!type) {
        SourceError(source, "misplaced #else");
        return 0;
    }
    if (type == INDENT_ELSE) {
        SourceError(source, "#else after #else");
        return 0;
    }
    PC_PushIndent(source, INDENT_ELSE, !skip);
    return 1;
}

int PC_Directive_endif(source_t *source)
{
    int type, skip;

    PC_PopIndent(source, &type, &skip);
    if (!type) {
        SourceError(source, "misplaced #endif");
        return 0;
    }
    return 1;
}

typedef struct operator_s
{
    int operator;
    int priority;
    int parentheses;
    struct operator_s *prev, *next;
} operator_t;

typedef struct value_s
{
    signed long int intvalue;
    double floatvalue;
    int parentheses;
    struct value_s *prev, *next;
} value_t;

int PC_OperatorPriority(int op)
{
    switch(op) {
        case P_MUL: return 15;
        case P_DIV: return 15;
        case P_MOD: return 15;
        case P_ADD: return 14;
        case P_SUB: return 14;

        case P_LOGIC_AND: return 7;
        case P_LOGIC_OR: return 6;
        case P_LOGIC_GEQ: return 12;
        case P_LOGIC_LEQ: return 12;
        case P_LOGIC_EQ: return 11;
        case P_LOGIC_UNEQ: return 11;

        case P_LOGIC_NOT: return 16;
        case P_LOGIC_GREATER: return 12;
        case P_LOGIC_LESS: return 12;

        case P_RSHIFT: return 13;
        case P_LSHIFT: return 13;

        case P_BIN_AND: return 10;
        case P_BIN_OR: return 8;
        case P_BIN_XOR: return 9;
        case P_BIN_NOT: return 16;

        case P_COLON: return 5;
        case P_QUESTIONMARK: return 5;
    }
    return 0;
}

#define MAX_VALUES        64
#define MAX_OPERATORS    64
#define AllocValue(val)                                    \
    if (numvalues >= MAX_VALUES) {                        \
        SourceError(source, "out value space\n");        \
        error = 1;                                        \
        break;                                            \
    }                                                    \
    else                                                \
        val = &value_heap[numvalues++];
#define FreeValue(val)

#define AllocOperator(op)                                \
    if (numoperators >= MAX_OPERATORS) {                \
        SourceError(source, "out operator space\n");    \
        error = 1;                                        \
        break;                                            \
    }                                                    \
    else                                                \
        op = &operator_heap[numoperators++];
#define FreeOperator(op)

int PC_EvaluateTokens(source_t *source, token_t *tokens, signed long int *intvalue,
                                                                    double *floatvalue, int integer)
{
    operator_t *o, *firstoperator, *lastoperator;
    value_t *v, *firstvalue, *lastvalue, *v1, *v2;
    token_t *t;
    int brace = 0;
    int parentheses = 0;
    int error = 0;
    int lastwasvalue = 0;
    int negativevalue = 0;
    int questmarkintvalue = 0;
    double questmarkfloatvalue = 0;
    int gotquestmarkvalue = 0;
    int lastoperatortype = 0;

    operator_t operator_heap[MAX_OPERATORS];
    int numoperators = 0;
    value_t value_heap[MAX_VALUES];
    int numvalues = 0;

    firstoperator = lastoperator = (void *)0;
    firstvalue = lastvalue = (void *)0;
    if (intvalue) *intvalue = 0;
    if (floatvalue) *floatvalue = 0;
    for (t = tokens; t; t = t->next) {
        switch(t->type) {
            case TT_NAME: {
                if (lastwasvalue || negativevalue) {
                    SourceError(source, "syntax error in #if/#elif");
                    error = 1;
                    break;
                }
                if (strcmp(t->string, "defined")) {
                    SourceError(source, "undefined name %s in #if/#elif", t->string);
                    error = 1;
                    break;
                }
                t = t->next;
                if (!strcmp(t->string, "(")) {
                    brace = 1;
                    t = t->next;
                }
                if (!t || t->type != TT_NAME) {
                    SourceError(source, "defined without name in #if/#elif");
                    error = 1;
                    break;
                }

                AllocValue(v);
                if (PC_FindHashedDefine(source->definehash, t->string)) {
                    v->intvalue = 1;
                    v->floatvalue = 1;
                } else {
                    v->intvalue = 0;
                    v->floatvalue = 0;
                }
                v->parentheses = parentheses;
                v->next = (void *)0;
                v->prev = lastvalue;
                if (lastvalue) lastvalue->next = v;
                else firstvalue = v;
                lastvalue = v;
                if (brace) {
                    t = t->next;
                    if (!t || strcmp(t->string, ")")) {
                        SourceError(source, "defined without ) in #if/#elif");
                        error = 1;
                        break;
                    }
                }
                brace = 0;

                lastwasvalue = 1;
                break;
            }
            case TT_NUMBER: {
                if (lastwasvalue) {
                    SourceError(source, "syntax error in #if/#elif");
                    error = 1;
                    break;
                }

                AllocValue(v);
                if (negativevalue) {
                    v->intvalue = - (signed int) t->intvalue;
                    v->floatvalue = - t->floatvalue;
                } else {
                    v->intvalue = t->intvalue;
                    v->floatvalue = t->floatvalue;
                }
                v->parentheses = parentheses;
                v->next = (void *)0;
                v->prev = lastvalue;
                if (lastvalue) lastvalue->next = v;
                else firstvalue = v;
                lastvalue = v;

                lastwasvalue = 1;

                negativevalue = 0;
                break;
            }
            case TT_PUNCTUATION: {
                if (negativevalue) {
                    SourceError(source, "misplaced minus sign in #if/#elif");
                    error = 1;
                    break;
                }
                if (t->subtype == P_PARENTHESESOPEN) {
                    parentheses++;
                    break;
                } else if (t->subtype == P_PARENTHESESCLOSE) {
                    parentheses--;
                    if (parentheses < 0) {
                        SourceError(source, "too many ) in #if/#elsif");
                        error = 1;
                    }
                    break;
                }

                if (!integer) {
                    if (t->subtype == P_BIN_NOT || t->subtype == P_MOD ||
                        t->subtype == P_RSHIFT || t->subtype == P_LSHIFT ||
                        t->subtype == P_BIN_AND || t->subtype == P_BIN_OR ||
                        t->subtype == P_BIN_XOR) {
                        SourceError(source, "illigal operator %s on floating point operands\n", t->string);
                        error = 1;
                        break;
                    }
                }
                switch(t->subtype) {
                    case P_LOGIC_NOT:
                    case P_BIN_NOT: {
                        if (lastwasvalue) {
                            SourceError(source, "! or ~ after value in #if/#elif");
                            error = 1;
                            break;
                        }
                        break;
                    }
                    case P_SUB: {
                        if (!lastwasvalue) {
                            negativevalue = 1;
                            break;
                        }
                    }
                    /* fall through */
                    case P_MUL:
                    case P_DIV:
                    case P_MOD:
                    case P_ADD:

                    case P_LOGIC_AND:
                    case P_LOGIC_OR:
                    case P_LOGIC_GEQ:
                    case P_LOGIC_LEQ:
                    case P_LOGIC_EQ:
                    case P_LOGIC_UNEQ:

                    case P_LOGIC_GREATER:
                    case P_LOGIC_LESS:

                    case P_RSHIFT:
                    case P_LSHIFT:

                    case P_BIN_AND:
                    case P_BIN_OR:
                    case P_BIN_XOR:

                    case P_COLON:
                    case P_QUESTIONMARK: {
                        if (!lastwasvalue) {
                            SourceError(source, "operator %s after operator in #if/#elif", t->string);
                            error = 1;
                            break;
                        }
                        break;
                    }
                    default: {
                        SourceError(source, "invalid operator %s in #if/#elif", t->string);
                        error = 1;
                        break;
                    }
                }
                if (!error && !negativevalue) {

                    AllocOperator(o);
                    o->operator = t->subtype;
                    o->priority = PC_OperatorPriority(t->subtype);
                    o->parentheses = parentheses;
                    o->next = (void *)0;
                    o->prev = lastoperator;
                    if (lastoperator) lastoperator->next = o;
                    else firstoperator = o;
                    lastoperator = o;
                    lastwasvalue = 0;
                }
                break;
            }
            default: {
                SourceError(source, "unknown %s in #if/#elif", t->string);
                error = 1;
                break;
            }
        }
        if (error) break;
    }
    if (!error) {
        if (!lastwasvalue) {
            SourceError(source, "trailing operator in #if/#elif");
            error = 1;
        } else if (parentheses) {
            SourceError(source, "too many ( in #if/#elif");
            error = 1;
        }
    }

    gotquestmarkvalue = 0;
    questmarkintvalue = 0;
    questmarkfloatvalue = 0;

    while (!error && firstoperator) {
        v = firstvalue;
        for (o = firstoperator; o->next; o = o->next) {

            if (o->parentheses > o->next->parentheses) break;

            if (o->parentheses == o->next->parentheses) {

                if (o->priority >= o->next->priority) break;
            }

            if (o->operator != P_LOGIC_NOT
                    && o->operator != P_BIN_NOT) v = v->next;

            if (!v) {
                SourceError(source, "mising values in #if/#elif");
                error = 1;
                break;
            }
        }
        if (error) break;
        v1 = v;
        v2 = v->next;
        switch(o->operator) {
            case P_LOGIC_NOT:        v1->intvalue = !v1->intvalue;
                                    v1->floatvalue = !v1->floatvalue; break;
            case P_BIN_NOT:            v1->intvalue = ~v1->intvalue;
                                    break;
            case P_MUL:                v1->intvalue *= v2->intvalue;
                                    v1->floatvalue *= v2->floatvalue; break;
            case P_DIV:                v1->intvalue /= v2->intvalue;
                                    v1->floatvalue /= v2->floatvalue; break;
            case P_MOD:                v1->intvalue %= v2->intvalue; break;
            case P_ADD:                v1->intvalue += v2->intvalue;
                                    v1->floatvalue += v2->floatvalue; break;
            case P_SUB:                v1->intvalue -= v2->intvalue;
                                    v1->floatvalue -= v2->floatvalue; break;
            case P_LOGIC_AND:        v1->intvalue = v1->intvalue && v2->intvalue;
                                    v1->floatvalue = v1->floatvalue && v2->floatvalue; break;
            case P_LOGIC_OR:        v1->intvalue = v1->intvalue || v2->intvalue;
                                    v1->floatvalue = v1->floatvalue || v2->floatvalue; break;
            case P_LOGIC_GEQ:        v1->intvalue = v1->intvalue >= v2->intvalue;
                                    v1->floatvalue = v1->floatvalue >= v2->floatvalue; break;
            case P_LOGIC_LEQ:        v1->intvalue = v1->intvalue <= v2->intvalue;
                                    v1->floatvalue = v1->floatvalue <= v2->floatvalue; break;
            case P_LOGIC_EQ:        v1->intvalue = v1->intvalue == v2->intvalue;
                                    v1->floatvalue = v1->floatvalue == v2->floatvalue; break;
            case P_LOGIC_UNEQ:        v1->intvalue = v1->intvalue != v2->intvalue;
                                    v1->floatvalue = v1->floatvalue != v2->floatvalue; break;
            case P_LOGIC_GREATER:    v1->intvalue = v1->intvalue > v2->intvalue;
                                    v1->floatvalue = v1->floatvalue > v2->floatvalue; break;
            case P_LOGIC_LESS:        v1->intvalue = v1->intvalue < v2->intvalue;
                                    v1->floatvalue = v1->floatvalue < v2->floatvalue; break;
            case P_RSHIFT:            v1->intvalue >>= v2->intvalue;
                                    break;
            case P_LSHIFT:            v1->intvalue <<= v2->intvalue;
                                    break;
            case P_BIN_AND:            v1->intvalue &= v2->intvalue;
                                    break;
            case P_BIN_OR:            v1->intvalue |= v2->intvalue;
                                    break;
            case P_BIN_XOR:            v1->intvalue ^= v2->intvalue;
                                    break;
            case P_COLON: {
                if (!gotquestmarkvalue) {
                    SourceError(source, ": without ? in #if/#elif");
                    error = 1;
                    break;
                }
                if (integer) {
                    if (!questmarkintvalue) v1->intvalue = v2->intvalue;
                } else {
                    if (!questmarkfloatvalue) v1->floatvalue = v2->floatvalue;
                }
                gotquestmarkvalue = 0;
                break;
            }
            case P_QUESTIONMARK: {
                if (gotquestmarkvalue) {
                    SourceError(source, "? after ? in #if/#elif");
                    error = 1;
                    break;
                }
                questmarkintvalue = v1->intvalue;
                questmarkfloatvalue = v1->floatvalue;
                gotquestmarkvalue = 1;
                break;
            }
        }
        if (error) break;
        lastoperatortype = o->operator;
        (void)lastoperatortype;

        if (o->operator != P_LOGIC_NOT
                && o->operator != P_BIN_NOT) {

            if (o->operator != P_QUESTIONMARK) v = v->next;

            if (v->prev) v->prev->next = v->next;
            else firstvalue = v->next;
            if (v->next) v->next->prev = v->prev;
            else lastvalue = v->prev;

            FreeValue(v);
        }

        if (o->prev) o->prev->next = o->next;
        else firstoperator = o->next;
        if (o->next) o->next->prev = o->prev;
        else lastoperator = o->prev;

        FreeOperator(o);
    }
    if (firstvalue) {
        if (intvalue) *intvalue = firstvalue->intvalue;
        if (floatvalue) *floatvalue = firstvalue->floatvalue;
    }
    for (o = firstoperator; o; o = lastoperator) {
        lastoperator = o->next;

        FreeOperator(o);
    }
    for (v = firstvalue; v; v = lastvalue) {
        lastvalue = v->next;

        FreeValue(v);
    }
    if (!error) return 1;
    if (intvalue) *intvalue = 0;
    if (floatvalue) *floatvalue = 0;
    return 0;
}

int PC_Evaluate(source_t *source, signed long int *intvalue,
                                                double *floatvalue, int integer)
{
    token_t token, *firsttoken, *lasttoken;
    token_t *t, *nexttoken;
    define_t *define;
    int defined = 0;

    if (intvalue) *intvalue = 0;
    if (floatvalue) *floatvalue = 0;

    if (!PC_ReadLine(source, &token)) {
        SourceError(source, "no value after #if/#elif");
        return 0;
    }
    firsttoken = (void *)0;
    lasttoken = (void *)0;
    do {

        if (token.type == TT_NAME) {
            if (defined) {
                defined = 0;
                t = PC_CopyToken(&token);
                t->next = (void *)0;
                if (lasttoken) lasttoken->next = t;
                else firsttoken = t;
                lasttoken = t;
            } else if (!strcmp(token.string, "defined")) {
                defined = 1;
                t = PC_CopyToken(&token);
                t->next = (void *)0;
                if (lasttoken) lasttoken->next = t;
                else firsttoken = t;
                lasttoken = t;
            } else {

                define = PC_FindHashedDefine(source->definehash, token.string);
                if (!define) {
                    SourceError(source, "can't evaluate %s, not defined", token.string);
                    return 0;
                }
                if (!PC_ExpandDefineIntoSource(source, define)) return 0;
            }
        } else if (token.type == TT_NUMBER || token.type == TT_PUNCTUATION) {
            t = PC_CopyToken(&token);
            t->next = (void *)0;
            if (lasttoken) lasttoken->next = t;
            else firsttoken = t;
            lasttoken = t;
        } else {
            SourceError(source, "can't evaluate %s", token.string);
            return 0;
        }
    } while (PC_ReadLine(source, &token));

    if (!PC_EvaluateTokens(source, firsttoken, intvalue, floatvalue, integer)) return 0;

    for (t = firsttoken; t; t = nexttoken) {
        nexttoken = t->next;
        PC_FreeToken(t);
    }

    return 1;
}

int PC_DollarEvaluate(source_t *source, signed long int *intvalue,
                                                double *floatvalue, int integer)
{
    int indent, defined = 0;
    token_t token, *firsttoken, *lasttoken;
    token_t *t, *nexttoken;
    define_t *define;

    if (intvalue) *intvalue = 0;
    if (floatvalue) *floatvalue = 0;

    if (!PC_ReadSourceToken(source, &token)) {
        SourceError(source, "no leading ( after $evalint/$evalfloat");
        return 0;
    }
    if (!PC_ReadSourceToken(source, &token)) {
        SourceError(source, "nothing to evaluate");
        return 0;
    }
    indent = 1;
    firsttoken = (void *)0;
    lasttoken = (void *)0;
    do {

        if (token.type == TT_NAME) {
            if (defined) {
                defined = 0;
                t = PC_CopyToken(&token);
                t->next = (void *)0;
                if (lasttoken) lasttoken->next = t;
                else firsttoken = t;
                lasttoken = t;
            } else if (!strcmp(token.string, "defined")) {
                defined = 1;
                t = PC_CopyToken(&token);
                t->next = (void *)0;
                if (lasttoken) lasttoken->next = t;
                else firsttoken = t;
                lasttoken = t;
            } else {

                define = PC_FindHashedDefine(source->definehash, token.string);
                if (!define) {
                    SourceError(source, "can't evaluate %s, not defined", token.string);
                    return 0;
                }
                if (!PC_ExpandDefineIntoSource(source, define)) return 0;
            }
        } else if (token.type == TT_NUMBER || token.type == TT_PUNCTUATION) {
            if (*token.string == '(') indent++;
            else if (*token.string == ')') indent--;
            if (indent <= 0) break;
            t = PC_CopyToken(&token);
            t->next = (void *)0;
            if (lasttoken) lasttoken->next = t;
            else firsttoken = t;
            lasttoken = t;
        } else {
            SourceError(source, "can't evaluate %s", token.string);
            return 0;
        }
    } while (PC_ReadSourceToken(source, &token));

    if (!PC_EvaluateTokens(source, firsttoken, intvalue, floatvalue, integer)) return 0;

    for (t = firsttoken; t; t = nexttoken) {
        nexttoken = t->next;
        PC_FreeToken(t);
    }

    return 1;
}

int PC_Directive_elif(source_t *source)
{
    signed long int value;
    int type, skip;

    PC_PopIndent(source, &type, &skip);
    if (!type || type == INDENT_ELSE) {
        SourceError(source, "misplaced #elif");
        return 0;
    }
    if (!PC_Evaluate(source, &value, (void *)0, 1)) return 0;
    skip = (value == 0);
    PC_PushIndent(source, INDENT_ELIF, skip);
    return 1;
}

int PC_Directive_if(source_t *source)
{
    signed long int value;
    int skip;

    if (!PC_Evaluate(source, &value, (void *)0, 1)) return 0;
    skip = (value == 0);
    PC_PushIndent(source, INDENT_IF, skip);
    return 1;
}

int PC_Directive_line(source_t *source)
{
    SourceError(source, "#line directive not supported");
    return 0;
}

int PC_Directive_error(source_t *source)
{
    token_t token;

    strcpy(token.string, "");
    PC_ReadSourceToken(source, &token);
    SourceError(source, "#error directive: %s", token.string);
    return 0;
}

int PC_Directive_pragma(source_t *source)
{
    token_t token;

    SourceWarning(source, "#pragma directive not supported");
    while (PC_ReadLine(source, &token)) ;
    return 1;
}

void UnreadSignToken(source_t *source)
{
    token_t token;

    token.line = source->scriptstack->line;
    token.whitespace_p = source->scriptstack->script_p;
    token.endwhitespace_p = source->scriptstack->script_p;
    token.linescrossed = 0;
    strcpy(token.string, "-");
    token.type = TT_PUNCTUATION;
    token.subtype = P_SUB;
    PC_UnreadSourceToken(source, &token);
}

int PC_Directive_eval(source_t *source)
{
    signed long int value;
    token_t token;

    if (!PC_Evaluate(source, &value, (void *)0, 1)) return 0;

    token.line = source->scriptstack->line;
    token.whitespace_p = source->scriptstack->script_p;
    token.endwhitespace_p = source->scriptstack->script_p;
    token.linescrossed = 0;
    sprintf(token.string, "%d", abs((int)value));
    token.type = TT_NUMBER;
    token.subtype = TT_INTEGER|TT_LONG|TT_DECIMAL;
    PC_UnreadSourceToken(source, &token);
    if (value < 0) UnreadSignToken(source);
    return 1;
}

int PC_Directive_evalfloat(source_t *source)
{
    double value;
    token_t token;

    if (!PC_Evaluate(source, (void *)0, &value, 0)) return 0;
    token.line = source->scriptstack->line;
    token.whitespace_p = source->scriptstack->script_p;
    token.endwhitespace_p = source->scriptstack->script_p;
    token.linescrossed = 0;
    sprintf(token.string, "%1.2f", fabs((float)value));
    token.type = TT_NUMBER;
    token.subtype = TT_FLOAT|TT_LONG|TT_DECIMAL;
    PC_UnreadSourceToken(source, &token);
    if (value < 0) UnreadSignToken(source);
    return 1;
}

directive_t directives[20] = {
    {"if", PC_Directive_if},
    {"ifdef", PC_Directive_ifdef},
    {"ifndef", PC_Directive_ifndef},
    {"elif", PC_Directive_elif},
    {"else", PC_Directive_else},
    {"endif", PC_Directive_endif},
    {"include", PC_Directive_include},
    {"define", PC_Directive_define},
    {"undef", PC_Directive_undef},
    {"line", PC_Directive_line},
    {"error", PC_Directive_error},
    {"pragma", PC_Directive_pragma},
    {"eval", PC_Directive_eval},
    {"evalfloat", PC_Directive_evalfloat},
    {(void *)0, (void *)0}
};

int PC_ReadDirective(source_t *source)
{
    token_t token;
    int i;

    if (!PC_ReadSourceToken(source, &token)) {
        SourceError(source, "found # without name");
        return 0;
    }

    if (token.linescrossed > 0) {
        PC_UnreadSourceToken(source, &token);
        SourceError(source, "found # at end of line");
        return 0;
    }

    if (token.type == TT_NAME) {

        for (i = 0; directives[i].name; i++) {
            if (!strcmp(directives[i].name, token.string)) {
                return directives[i].func(source);
            }
        }
    }
    SourceError(source, "unknown precompiler directive %s", token.string);
    return 0;
}

int PC_DollarDirective_evalint(source_t *source)
{
    signed long int value;
    token_t token;

    if (!PC_DollarEvaluate(source, &value, (void *)0, 1)) return 0;

    token.line = source->scriptstack->line;
    token.whitespace_p = source->scriptstack->script_p;
    token.endwhitespace_p = source->scriptstack->script_p;
    token.linescrossed = 0;
    sprintf(token.string, "%d", abs((int)value));
    token.type = TT_NUMBER;
    token.subtype = TT_INTEGER|TT_LONG|TT_DECIMAL;
    token.intvalue = value;
    token.floatvalue = value;
    PC_UnreadSourceToken(source, &token);
    if (value < 0) UnreadSignToken(source);
    return 1;
}

int PC_DollarDirective_evalfloat(source_t *source)
{
    double value;
    token_t token;

    if (!PC_DollarEvaluate(source, (void *)0, &value, 0)) return 0;
    token.line = source->scriptstack->line;
    token.whitespace_p = source->scriptstack->script_p;
    token.endwhitespace_p = source->scriptstack->script_p;
    token.linescrossed = 0;
    sprintf(token.string, "%1.2f", fabs((float)value));
    token.type = TT_NUMBER;
    token.subtype = TT_FLOAT|TT_LONG|TT_DECIMAL;
    token.intvalue = (unsigned long) value;
    token.floatvalue = value;
    PC_UnreadSourceToken(source, &token);
    if (value < 0) UnreadSignToken(source);
    return 1;
}

directive_t dollardirectives[20] = {
    {"evalint", PC_DollarDirective_evalint},
    {"evalfloat", PC_DollarDirective_evalfloat},
    {(void *)0, (void *)0}
};

int PC_ReadDollarDirective(source_t *source)
{
    token_t token;
    int i;

    if (!PC_ReadSourceToken(source, &token)) {
        SourceError(source, "found $ without name");
        return 0;
    }

    if (token.linescrossed > 0) {
        PC_UnreadSourceToken(source, &token);
        SourceError(source, "found $ at end of line");
        return 0;
    }

    if (token.type == TT_NAME) {

        for (i = 0; dollardirectives[i].name; i++) {
            if (!strcmp(dollardirectives[i].name, token.string)) {
                return dollardirectives[i].func(source);
            }
        }
    }
    PC_UnreadSourceToken(source, &token);
    SourceError(source, "unknown precompiler directive %s", token.string);
    return 0;
}

int PC_ReadToken(source_t *source, token_t *token)
{
    define_t *define;

    while (1) {
        if (!PC_ReadSourceToken(source, token)) return 0;

        if (token->type == TT_PUNCTUATION && *token->string == '#') { {

                if (!PC_ReadDirective(source)) return 0;
                continue;
            }
        }
        if (token->type == TT_PUNCTUATION && *token->string == '$') { {

                if (!PC_ReadDollarDirective(source)) return 0;
                continue;
            }
        }

        if (source->skip) continue;

        if (token->type == TT_NAME) {

            define = PC_FindHashedDefine(source->definehash, token->string);

            if (define) {

                if (!PC_ExpandDefineIntoSource(source, define)) return 0;
                continue;
            }
        }

        fn_8c055d78(&source->token, token, sizeof(token_t));

        return 1;
    }
}

int PC_ExpectTokenString(source_t *source, char *string)
{
    token_t token;

    if (!PC_ReadToken(source, &token)) {
        SourceError(source, "couldn't find expected %s", string);
        return 0;
    }

    if (strcmp(token.string, string)) {
        SourceError(source, "expected %s, found %s", string, token.string);
        return 0;
    }
    return 1;
}

int PC_ExpectTokenType(source_t *source, int type, int subtype, token_t *token)
{
    char str[MAX_TOKEN];

    if (!PC_ReadToken(source, token)) {
        SourceError(source, "couldn't read expected token");
        return 0;
    }

    if (token->type != type) {
        strcpy(str, "");
        if (type == TT_STRING) strcpy(str, "string");
        if (type == TT_LITERAL) strcpy(str, "literal");
        if (type == TT_NUMBER) strcpy(str, "number");
        if (type == TT_NAME) strcpy(str, "name");
        if (type == TT_PUNCTUATION) strcpy(str, "punctuation");
        SourceError(source, "expected a %s, found %s", str, token->string);
        return 0;
    }
    if (token->type == TT_NUMBER) {
        if ((token->subtype & subtype) != subtype) {
            if (subtype & TT_DECIMAL) strcpy(str, "decimal");
            if (subtype & TT_HEX) strcpy(str, "hex");
            if (subtype & TT_OCTAL) strcpy(str, "octal");
            if (subtype & TT_BINARY) strcpy(str, "binary");
            if (subtype & TT_LONG) strcat(str, " long");
            if (subtype & TT_UNSIGNED) strcat(str, " unsigned");
            if (subtype & TT_FLOAT) strcat(str, " float");
            if (subtype & TT_INTEGER) strcat(str, " integer");
            SourceError(source, "expected %s, found %s", str, token->string);
            return 0;
        }
    } else if (token->type == TT_PUNCTUATION) {
        if (token->subtype != subtype) {
            SourceError(source, "found %s", token->string);
            return 0;
        }
    }
    return 1;
}

int PC_ExpectAnyToken(source_t *source, token_t *token)
{
    if (!PC_ReadToken(source, token)) {
        SourceError(source, "couldn't read expected token");
        return 0;
    } else {
        return 1;
    }
}

int PC_CheckTokenString(source_t *source, char *string)
{
    token_t tok;

    if (!PC_ReadToken(source, &tok)) return 0;

    if (!strcmp(tok.string, string)) return 1;

    PC_UnreadSourceToken(source, &tok);
    return 0;
}

int PC_CheckTokenType(source_t *source, int type, int subtype, token_t *token)
{
    token_t tok;

    if (!PC_ReadToken(source, &tok)) return 0;

    if (tok.type == type &&
            (tok.subtype & subtype) == subtype) {
        fn_8c055d78(token, &tok, sizeof(token_t));
        return 1;
    }

    PC_UnreadSourceToken(source, &tok);
    return 0;
}

int PC_SkipUntilString(source_t *source, char *string)
{
    token_t token;

    while (PC_ReadToken(source, &token)) {
        if (!strcmp(token.string, string)) return 1;
    }
    return 0;
}

void PC_UnreadLastToken(source_t *source)
{
    PC_UnreadSourceToken(source, &source->token);
}

void PC_UnreadToken(source_t *source, token_t *token)
{
    PC_UnreadSourceToken(source, token);
}

void PC_SetIncludePath(source_t *source, char *path)
{
    strncpy(source->includepath, path, MAX_PATH);

    if (source->includepath[strlen(source->includepath)-1] != '\\' &&
        source->includepath[strlen(source->includepath)-1] != '/') {
        strcat(source->includepath, PATHSEPERATOR_STR);
    }
}

void PC_SetPunctuations(source_t *source, punctuation_t *p)
{
    source->punctuations = p;
}

source_t *LoadSourceFile(const char *filename)
{
    source_t *source;
    script_t *script;

    PC_InitTokenHeap();

    script = LoadScriptFile(filename);
    if (!script) return (void *)0;

    script->next = (void *)0;

    source = (source_t *) GetMemory(sizeof(source_t));
    memset(source, 0, sizeof(source_t));

    strncpy(source->filename, filename, MAX_PATH);
    source->scriptstack = script;
    source->tokens = (void *)0;
    source->defines = (void *)0;
    source->indentstack = (void *)0;
    source->skip = 0;

    source->definehash = GetClearedMemory(DEFINEHASHSIZE * sizeof(define_t *));
    PC_AddGlobalDefinesToSource(source);
    return source;
}

source_t *LoadSourceMemory(char *ptr, int length, char *name)
{
    source_t *source;
    script_t *script;

    PC_InitTokenHeap();

    script = LoadScriptMemory(ptr, length, name);
    if (!script) return (void *)0;
    script->next = (void *)0;

    source = (source_t *) GetMemory(sizeof(source_t));
    memset(source, 0, sizeof(source_t));

    strncpy(source->filename, name, MAX_PATH);
    source->scriptstack = script;
    source->tokens = (void *)0;
    source->defines = (void *)0;
    source->indentstack = (void *)0;
    source->skip = 0;

    source->definehash = GetClearedMemory(DEFINEHASHSIZE * sizeof(define_t *));
    PC_AddGlobalDefinesToSource(source);
    return source;
}

void FreeSource(source_t *source)
{
    script_t *script;
    token_t *token;
    define_t *define;
    indent_t *indent;
    int i;

    while (source->scriptstack) {
        script = source->scriptstack;
        source->scriptstack = source->scriptstack->next;
        FreeScript(script);
    }

    while (source->tokens) {
        token = source->tokens;
        source->tokens = source->tokens->next;
        PC_FreeToken(token);
    }
    for (i = 0; i < DEFINEHASHSIZE; i++) {
        while (source->definehash[i]) {
            define = source->definehash[i];
            source->definehash[i] = source->definehash[i]->hashnext;
            PC_FreeDefine(define);
        }
    }

    while (source->indentstack) {
        indent = source->indentstack;
        source->indentstack = source->indentstack->next;
        FreeMemory(indent);
    }

    if (source->definehash) FreeMemory(source->definehash);

    FreeMemory(source);
}
