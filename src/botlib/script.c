/* l_script.c; the DC build uses 64-byte tokens and loads files through the botfiles folder. */
#define strcmp _builtin_strcmp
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
#define SCFL_NOSTRINGWHITESPACES 0x0004
#define SCFL_NOSTRINGESCAPECHARS 0x0008
#define SCFL_PRIMITIVE 0x0010
#define SCFL_NOBINARYNUMBERS 0x0020
#define SCFL_NONUMBERVALUES 0x0040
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

void BotImport_Print(int type, char *fmt, ...);
int Q_vsnprintf(char *dest, const char *fmt, char *args, int size);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, unsigned long n);
char *strcat(char *d, const char *s);
int strncmp(const char *a, const char *b, unsigned long n);
int strcmp(const char *a, const char *b);
void *memset(void *d, int c, unsigned long n);
void *fn_8c055d78(void *d, const void *s, unsigned long n);
void *GetMemory(unsigned long size);
void *GetClearedMemory(unsigned long size);
void FreeMemory(void *ptr);
int FS_FreeFile(void *p);
int FS_ReadFile(const char *path, char **buffer);

void PS_CreatePunctuationTable(script_t *script, punctuation_t *punctuations);
char *PunctuationFromNum(script_t *script, int num);
void ScriptError(script_t *script, char *str, ...);
void ScriptWarning(script_t *script, char *str, ...);
void SetScriptPunctuations(script_t *script, punctuation_t *p);
int PS_ReadWhiteSpace(script_t *script);
int PS_ReadEscapeCharacter(script_t *script, char *ch);
int PS_ReadString(script_t *script, token_t *token, int quote);
int PS_ReadName(script_t *script, token_t *token);
void NumberValue(char *string, int subtype, unsigned long int *intvalue,
                                                            float *floatvalue);
int PS_ReadNumber(script_t *script, token_t *token);
int PS_ReadLiteral(script_t *script, token_t *token);
int PS_ReadPunctuation(script_t *script, token_t *token);
int PS_ReadPrimitive(script_t *script, token_t *token);
int PS_ReadToken(script_t *script, token_t *token);
int PS_ExpectTokenString(script_t *script, char *string);
int PS_ExpectTokenType(script_t *script, int type, int subtype, token_t *token);
int PS_ExpectAnyToken(script_t *script, token_t *token);
int PS_CheckTokenString(script_t *script, char *string);
int PS_CheckTokenType(script_t *script, int type, int subtype, token_t *token);
int PS_SkipUntilString(script_t *script, char *string);
void PS_UnreadLastToken(script_t *script);
void PS_UnreadToken(script_t *script, token_t *token);
char PS_NextWhiteSpaceChar(script_t *script);
void StripDoubleQuotes(char *string);
void StripSingleQuotes(char *string);
long double ReadSignedFloat(script_t *script);
signed long int ReadSignedInt(script_t *script);
void SetScriptFlags(script_t *script, int flags);
int GetScriptFlags(script_t *script);
void ResetScript(script_t *script);
int EndOfScript(script_t *script);
int NumLinesCrossed(script_t *script);
int ScriptSkipTo(script_t *script, char *value);
script_t *LoadScriptFile(const char *filename);
script_t *LoadScriptMemory(char *ptr, int length, char *name);
void FreeScript(script_t *script);

#define NULL ((void *)0)
punctuation_t default_punctuations[] = {
    {">>=", 1, NULL},
    {"<<=", 2, NULL},
    {"...", 3, NULL},
    {"##", 4, NULL},
    {"&&", 5, NULL},
    {"||", 6, NULL},
    {">=", 7, NULL},
    {"<=", 8, NULL},
    {"==", 9, NULL},
    {"!=", 10, NULL},
    {"*=", 11, NULL},
    {"/=", 12, NULL},
    {"%=", 13, NULL},
    {"+=", 14, NULL},
    {"-=", 15, NULL},
    {"++", 16, NULL},
    {"--", 17, NULL},
    {"&=", 18, NULL},
    {"|=", 19, NULL},
    {"^=", 20, NULL},
    {">>", 21, NULL},
    {"<<", 22, NULL},
    {"->", 23, NULL},
    {"::", 24, NULL},
    {".*", 25, NULL},
    {"*", 26, NULL},
    {"/", 27, NULL},
    {"%", 28, NULL},
    {"+", 29, NULL},
    {"-", 30, NULL},
    {"=", 31, NULL},
    {"&", 32, NULL},
    {"|", 33, NULL},
    {"^", 34, NULL},
    {"~", 35, NULL},
    {"!", 36, NULL},
    {">", 37, NULL},
    {"<", 38, NULL},
    {".", 39, NULL},
    {",", 40, NULL},
    {";", 41, NULL},
    {":", 42, NULL},
    {"?", 43, NULL},
    {"(", 44, NULL},
    {")", 45, NULL},
    {"{", 46, NULL},
    {"}", 47, NULL},
    {"[", 48, NULL},
    {"]", 49, NULL},
    {"\\", 50, NULL},
    {"#", 51, NULL},
    {"$", 52, NULL},
    {NULL, 0, NULL}
};

void PS_CreatePunctuationTable(script_t *script, punctuation_t *punctuations)
{
    int i;
    punctuation_t *p, *lastp, *newp;

    if (!script->punctuationtable) script->punctuationtable = (punctuation_t **)
                                                GetMemory(256 * sizeof(punctuation_t *));
    memset(script->punctuationtable, 0, 256 * sizeof(punctuation_t *));

    for (i = 0; punctuations[i].p; i++) {
        newp = &punctuations[i];
        lastp = (void *)0;

        for (p = script->punctuationtable[(unsigned int) newp->p[0]]; p; p = p->next) {
            if (strlen(p->p) < strlen(newp->p)) {
                newp->next = p;
                if (lastp) lastp->next = newp;
                else script->punctuationtable[(unsigned int) newp->p[0]] = newp;
                break;
            }
            lastp = p;
        }
        if (!p) {
            newp->next = (void *)0;
            if (lastp) lastp->next = newp;
            else script->punctuationtable[(unsigned int) newp->p[0]] = newp;
        }
    }
}

char *PunctuationFromNum(script_t *script, int num)
{
    int i;

    for (i = 0; script->punctuations[i].p; i++) {
        if (script->punctuations[i].n == num) return script->punctuations[i].p;
    }
    return "unkown punctuation";
}

void ScriptError(script_t *script, char *str, ...)
{
    char text[128];
    char *ap;

    if (script->flags & SCFL_NOERRORS) return;

    VA_START(ap, str);
    Q_vsnprintf(text, str, ap, sizeof(text));
    BotImport_Print(PRT_ERROR, "file %s, line %d: %s\n", script->filename, script->line, text);
}

void ScriptWarning(script_t *script, char *str, ...)
{
    char text[128];
    char *ap;

    if (script->flags & SCFL_NOWARNINGS) return;

    VA_START(ap, str);
    Q_vsnprintf(text, str, ap, sizeof(text));
    BotImport_Print(PRT_WARNING, "file %s, line %d: %s\n", script->filename, script->line, text);
}

void SetScriptPunctuations(script_t *script, punctuation_t *p)
{
    if (p) PS_CreatePunctuationTable(script, p);
    else  PS_CreatePunctuationTable(script, default_punctuations);
    if (p) script->punctuations = p;
    else script->punctuations = default_punctuations;
}

int PS_ReadWhiteSpace(script_t *script)
{
    while (1) {

        while (*script->script_p <= ' ') {
            if (!*script->script_p) return 0;
            if (*script->script_p == '\n') script->line++;
            script->script_p++;
        }

        if (*script->script_p == '/') {

            if (*(script->script_p+1) == '/') {
                script->script_p++;
                do {
                    script->script_p++;
                    if (!*script->script_p) return 0;
                }
                while (*script->script_p != '\n');
                script->line++;
                script->script_p++;
                if (!*script->script_p) return 0;
                continue;
            } else if (*(script->script_p+1) == '*') {
                script->script_p++;
                do {
                    script->script_p++;
                    if (!*script->script_p) return 0;
                    if (*script->script_p == '\n') script->line++;
                }
                while (!(*script->script_p == '*' && *(script->script_p+1) == '/'));
                script->script_p++;
                if (!*script->script_p) return 0;
                script->script_p++;
                if (!*script->script_p) return 0;
                continue;
            }
        }
        break;
    }
    return 1;
}

int PS_ReadEscapeCharacter(script_t *script, char *ch)
{
    int c, val, i;

    script->script_p++;

    switch (*script->script_p) {
        case '\\': c = '\\'; break;
        case 'n': c = '\n'; break;
        case 'r': c = '\r'; break;
        case 't': c = '\t'; break;
        case 'v': c = '\v'; break;
        case 'b': c = '\b'; break;
        case 'f': c = '\f'; break;
        case 'a': c = '\a'; break;
        case '\'': c = '\''; break;
        case '\"': c = '\"'; break;
        case '\?': c = '\?'; break;
        case 'x': {
            script->script_p++;
            for (i = 0, val = 0; ; i++, script->script_p++) {
                c = *script->script_p;
                if (c >= '0' && c <= '9') c = c - '0';
                else if (c >= 'A' && c <= 'Z') c = c - 'A' + 10;
                else if (c >= 'a' && c <= 'z') c = c - 'a' + 10;
                else break;
                val = (val << 4) + c;
            }
            script->script_p--;
            if (val > 0xFF) {
                ScriptWarning(script, "too large value in escape character");
                val = 0xFF;
            }
            c = val;
            break;
        }
        default: {
            if (*script->script_p < '0' || *script->script_p > '9') ScriptError(script, "unknown escape char");
            for (i = 0, val = 0; ; i++, script->script_p++) {
                c = *script->script_p;
                if (c >= '0' && c <= '9') c = c - '0';
                else break;
                val = val * 10 + c;
            }
            script->script_p--;
            if (val > 0xFF) {
                ScriptWarning(script, "too large value in escape character");
                val = 0xFF;
            }
            c = val;
            break;
        }
    }

    script->script_p++;

    *ch = c;

    return 1;
}

int PS_ReadString(script_t *script, token_t *token, int quote)
{
    int len, tmpline;
    char *tmpscript_p;

    if (quote == '\"') token->type = TT_STRING;
    else token->type = TT_LITERAL;

    len = 0;

    token->string[len++] = *script->script_p++;

    while (1) {

        if (len >= MAX_TOKEN - 2) {
            ScriptError(script, "string longer than MAX_TOKEN = %d", MAX_TOKEN);
            return 0;
        }

        if (*script->script_p == '\\' && !(script->flags & SCFL_NOSTRINGESCAPECHARS)) {
            if (!PS_ReadEscapeCharacter(script, &token->string[len])) {
                token->string[len] = 0;
                return 0;
            }
            len++;
        } else if (*script->script_p == quote) {

            script->script_p++;

            if (script->flags & SCFL_NOSTRINGWHITESPACES) break;

            tmpscript_p = script->script_p;
            tmpline = script->line;

            if (!PS_ReadWhiteSpace(script)) {
                script->script_p = tmpscript_p;
                script->line = tmpline;
                break;
            }

            if (*script->script_p != quote) {
                script->script_p = tmpscript_p;
                script->line = tmpline;
                break;
            }

            script->script_p++;
        } else {
            if (*script->script_p == '\0') {
                token->string[len] = 0;
                ScriptError(script, "missing trailing quote");
                return 0;
            }
          if (*script->script_p == '\n') {
                token->string[len] = 0;
                ScriptError(script, "newline inside string %s", token->string);
                return 0;
            }
            token->string[len++] = *script->script_p++;
        }
    }

    token->string[len++] = quote;

    token->string[len] = '\0';

    token->subtype = len;
    return 1;
}

int PS_ReadName(script_t *script, token_t *token)
{
    int len = 0;
    char c;

    token->type = TT_NAME;
    do {
        token->string[len++] = *script->script_p++;
        if (len >= MAX_TOKEN) {
            ScriptError(script, "name longer than MAX_TOKEN = %d", MAX_TOKEN);
            return 0;
        }
        c = *script->script_p;
   } while ((c >= 'a' && c <= 'z') ||
                (c >= 'A' && c <= 'Z') ||
                (c >= '0' && c <= '9') ||
                c == '_');
    token->string[len] = '\0';

    token->subtype = len;
    return 1;
}

void NumberValue(char *string, int subtype, unsigned long int *intvalue,
                                                            float *floatvalue)
{
    unsigned long int dotfound = 0;

    *intvalue = 0;
    *floatvalue = 0;

    if (subtype & TT_FLOAT) {
        while (*string) {
            if (*string == '.') {
                if (dotfound) return;
                dotfound = 10;
                string++;
            }
            if (dotfound) {
                *floatvalue = *floatvalue + (long double) (*string - '0') /
                                                                    (long double) dotfound;
                dotfound *= 10;
            } else {
                *floatvalue = *floatvalue * 10.0 + (long double) (*string - '0');
            }
            string++;
        }
        *intvalue = (unsigned long) *floatvalue;
    } else if (subtype & TT_DECIMAL) {
        while (*string) *intvalue = *intvalue * 10 + (*string++ - '0');
        *floatvalue = *intvalue;
    } else if (subtype & TT_HEX) {

        string += 2;
        while (*string) {
            *intvalue <<= 4;
            if (*string >= 'a' && *string <= 'f') *intvalue += *string - 'a' + 10;
            else if (*string >= 'A' && *string <= 'F') *intvalue += *string - 'A' + 10;
            else *intvalue += *string - '0';
            string++;
        }
        *floatvalue = *intvalue;
    } else if (subtype & TT_OCTAL) {

        string += 1;
        while (*string) *intvalue = (*intvalue << 3) + (*string++ - '0');
        *floatvalue = *intvalue;
    } else if (subtype & TT_BINARY) {

        string += 2;
        while (*string) *intvalue = (*intvalue << 1) + (*string++ - '0');
        *floatvalue = *intvalue;
    }
}

int PS_ReadNumber(script_t *script, token_t *token)
{
    int len = 0, i;
    int octal, dot;
    char c;

    token->type = TT_NUMBER;

    if (*script->script_p == '0' &&
        (*(script->script_p + 1) == 'x' ||
        *(script->script_p + 1) == 'X')) {
        token->string[len++] = *script->script_p++;
        token->string[len++] = *script->script_p++;
        c = *script->script_p;

        while ((c >= '0' && c <= '9') ||
                    (c >= 'a' && c <= 'f') ||
                    (c >= 'A' && c <= 'A')) {
            token->string[len++] = *script->script_p++;
            if (len >= MAX_TOKEN) {
                ScriptError(script, "hexadecimal number longer than MAX_TOKEN = %d", MAX_TOKEN);
                return 0;
            }
            c = *script->script_p;
        }
        token->subtype |= TT_HEX;
    } else if (*script->script_p == '0' &&
        (*(script->script_p + 1) == 'b' ||
        *(script->script_p + 1) == 'B')) {
        token->string[len++] = *script->script_p++;
        token->string[len++] = *script->script_p++;
        c = *script->script_p;

        while (c == '0' || c == '1') {
            token->string[len++] = *script->script_p++;
            if (len >= MAX_TOKEN) {
                ScriptError(script, "binary number longer than MAX_TOKEN = %d", MAX_TOKEN);
                return 0;
            }
            c = *script->script_p;
        }
        token->subtype |= TT_BINARY;
    } else {
        octal = 0;
        dot = 0;
        if (*script->script_p == '0') octal = 1;
        while (1) {
            token->string[len++] = *script->script_p++;
            if (len >= MAX_TOKEN) {
                ScriptError(script, "number longer than MAX_TOKEN = %d", MAX_TOKEN);
                return 0;
            }
            c = *script->script_p;
            if (c == '.') dot = 1;
            else if (c == '8' || c == '9') octal = 0;
            else if (c < '0' || c > '9') break;
        }
        if (octal) token->subtype |= TT_OCTAL;
        else token->subtype |= TT_DECIMAL;
        if (dot) token->subtype |= TT_FLOAT;
    }
    for (i = 0; i < 2; i++) {
        c = *script->script_p;

        if (c == 'l' || (c == 'L' && !(token->subtype & TT_LONG))) {
            script->script_p++;
            token->subtype |= TT_LONG;
        } else if (c == 'u' || (c == 'U' && !(token->subtype & (TT_UNSIGNED | TT_FLOAT)))) {
            script->script_p++;
            token->subtype |= TT_UNSIGNED;
        }
    }
    token->string[len] = '\0';
    NumberValue(token->string, token->subtype, &token->intvalue, &token->floatvalue);
    if (!(token->subtype & TT_FLOAT)) token->subtype |= TT_INTEGER;
    return 1;
}

int PS_ReadLiteral(script_t *script, token_t *token)
{
    token->type = TT_LITERAL;

    token->string[0] = *script->script_p++;

    if (!*script->script_p) {
        ScriptError(script, "end of file before trailing \'");
        return 0;
    }

    if (*script->script_p == '\\') {
        if (!PS_ReadEscapeCharacter(script, &token->string[1])) return 0;
    } else {
        token->string[1] = *script->script_p++;
    }

    if (*script->script_p != '\'') {
        ScriptWarning(script, "too many characters in literal, ignored");
        while (*script->script_p &&
                *script->script_p != '\'' &&
                *script->script_p != '\n') {
            script->script_p++;
        }
        if (*script->script_p == '\'') script->script_p++;
    }

    token->string[2] = *script->script_p++;

    token->string[3] = '\0';

    token->subtype = token->string[1];

    return 1;
}

int PS_ReadPunctuation(script_t *script, token_t *token)
{
    int len;
    char *p;
    punctuation_t *punc;

    for (punc = script->punctuationtable[(unsigned int)*script->script_p]; punc; punc = punc->next) {
        p = punc->p;
        len = strlen(p);

        if (script->script_p + len <= script->end_p) {

            if (!strncmp(script->script_p, p, len)) {
                strncpy(token->string, p, MAX_TOKEN);
                script->script_p += len;
                token->type = TT_PUNCTUATION;

                token->subtype = punc->n;
                return 1;
            }
        }
    }
    return 0;
}

int PS_ReadPrimitive(script_t *script, token_t *token)
{
    int len;

    len = 0;
    while (*script->script_p > ' ' && *script->script_p != ';') {
        if (len >= MAX_TOKEN) {
            ScriptError(script, "primitive token longer than MAX_TOKEN = %d", MAX_TOKEN);
            return 0;
        }
        token->string[len++] = *script->script_p++;
    }
    token->string[len] = 0;

    fn_8c055d78(&script->token, token, sizeof(token_t));

    return 1;
}

int PS_ReadToken(script_t *script, token_t *token)
{

    if (script->tokenavailable) {
        script->tokenavailable = 0;
        fn_8c055d78(token, &script->token, sizeof(token_t));
        return 1;
    }

    script->lastscript_p = script->script_p;

    script->lastline = script->line;

    memset(token, 0, sizeof(token_t));

    script->whitespace_p = script->script_p;
    token->whitespace_p = script->script_p;

    if (!PS_ReadWhiteSpace(script)) return 0;

    script->endwhitespace_p = script->script_p;
    token->endwhitespace_p = script->script_p;

    token->line = script->line;

    token->linescrossed = script->line - script->lastline;

    if (*script->script_p == '\"') {
        if (!PS_ReadString(script, token, '\"')) return 0;
    } else if (*script->script_p == '\'') {

        if (!PS_ReadString(script, token, '\'')) return 0;
    } else if ((*script->script_p >= '0' && *script->script_p <= '9') ||
                (*script->script_p == '.' &&
                (*(script->script_p + 1) >= '0' && *(script->script_p + 1) <= '9'))) {
        if (!PS_ReadNumber(script, token)) return 0;
    } else if (script->flags & SCFL_PRIMITIVE) {
        return PS_ReadPrimitive(script, token);
    } else if ((*script->script_p >= 'a' && *script->script_p <= 'z') ||
        (*script->script_p >= 'A' && *script->script_p <= 'Z') ||
        *script->script_p == '_') {
        if (!PS_ReadName(script, token)) return 0;
    } else if (!PS_ReadPunctuation(script, token)) {
        ScriptError(script, "can't read token");
        return 0;
    }

    fn_8c055d78(&script->token, token, sizeof(token_t));

    return 1;
}

int PS_ExpectTokenString(script_t *script, char *string)
{
    token_t token;

    if (!PS_ReadToken(script, &token)) {
        ScriptError(script, "couldn't find expected %s", string);
        return 0;
    }

    if (strcmp(token.string, string)) {
        ScriptError(script, "expected %s, found %s", string, token.string);
        return 0;
    }
    return 1;
}

int PS_ExpectTokenType(script_t *script, int type, int subtype, token_t *token)
{
    char str[MAX_TOKEN];

    if (!PS_ReadToken(script, token)) {
        ScriptError(script, "couldn't read expected token");
        return 0;
    }

    if (token->type != type) {
        if (type == TT_STRING) strcpy(str, "string");
        if (type == TT_LITERAL) strcpy(str, "literal");
        if (type == TT_NUMBER) strcpy(str, "number");
        if (type == TT_NAME) strcpy(str, "name");
        if (type == TT_PUNCTUATION) strcpy(str, "punctuation");
        ScriptError(script, "expected a %s, found %s", str, token->string);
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
            ScriptError(script, "expected %s, found %s", str, token->string);
            return 0;
        }
    } else if (token->type == TT_PUNCTUATION) {
        if (subtype < 0) {
            ScriptError(script, "BUG: wrong punctuation subtype");
            return 0;
        }
        if (token->subtype != subtype) {
            ScriptError(script, "expected %s, found %s",
                            script->punctuations[subtype], token->string);
            return 0;
        }
    }
    return 1;
}

int PS_ExpectAnyToken(script_t *script, token_t *token)
{
    if (!PS_ReadToken(script, token)) {
        ScriptError(script, "couldn't read expected token");
        return 0;
    } else {
        return 1;
    }
}

int PS_CheckTokenString(script_t *script, char *string)
{
    token_t tok;

    if (!PS_ReadToken(script, &tok)) return 0;

    if (!strcmp(tok.string, string)) return 1;

    script->script_p = script->lastscript_p;
    return 0;
}

int PS_CheckTokenType(script_t *script, int type, int subtype, token_t *token)
{
    token_t tok;

    if (!PS_ReadToken(script, &tok)) return 0;

    if (tok.type == type &&
            (tok.subtype & subtype) == subtype) {
        fn_8c055d78(token, &tok, sizeof(token_t));
        return 1;
    }

    script->script_p = script->lastscript_p;
    return 0;
}

int PS_SkipUntilString(script_t *script, char *string)
{
    token_t token;

    while (PS_ReadToken(script, &token)) {
        if (!strcmp(token.string, string)) return 1;
    }
    return 0;
}

void PS_UnreadLastToken(script_t *script)
{
    script->tokenavailable = 1;
}

void PS_UnreadToken(script_t *script, token_t *token)
{
    fn_8c055d78(&script->token, token, sizeof(token_t));
    script->tokenavailable = 1;
}

char PS_NextWhiteSpaceChar(script_t *script)
{
    if (script->whitespace_p != script->endwhitespace_p) {
        return *script->whitespace_p++;
    } else {
        return 0;
    }
}

void StripDoubleQuotes(char *string)
{
    if (*string == '\"') {
        strcpy(string, string+1);
    }
    if (string[strlen(string)-1] == '\"') {
        string[strlen(string)-1] = '\0';
    }
}

void StripSingleQuotes(char *string)
{
    if (*string == '\'') {
        strcpy(string, string+1);
    }
    if (string[strlen(string)-1] == '\'') {
        string[strlen(string)-1] = '\0';
    }
}

long double ReadSignedFloat(script_t *script)
{
    token_t token;
    long double sign = 1;

    PS_ExpectAnyToken(script, &token);
    if (!strcmp(token.string, "-")) {
        sign = -1;
        PS_ExpectTokenType(script, TT_NUMBER, 0, &token);
    } else if (token.type != TT_NUMBER) {
        ScriptError(script, "expected float value, found %s\n", token.string);
    }
    return sign * token.floatvalue;
}

signed long int ReadSignedInt(script_t *script)
{
    token_t token;
    signed long int sign = 1;

    PS_ExpectAnyToken(script, &token);
    if (!strcmp(token.string, "-")) {
        sign = -1;
        PS_ExpectTokenType(script, TT_NUMBER, TT_INTEGER, &token);
    } else if (token.type != TT_NUMBER || token.subtype == TT_FLOAT) {
        ScriptError(script, "expected integer value, found %s\n", token.string);
    }
    return sign * token.intvalue;
}

void SetScriptFlags(script_t *script, int flags)
{
    script->flags = flags;
}

int GetScriptFlags(script_t *script)
{
    return script->flags;
}

void ResetScript(script_t *script)
{

    script->script_p = script->buffer;

    script->lastscript_p = script->buffer;

    script->whitespace_p = (void *)0;

    script->endwhitespace_p = (void *)0;

    script->tokenavailable = 0;

    script->line = 1;
    script->lastline = 1;

    memset(&script->token, 0, sizeof(token_t));
}

int EndOfScript(script_t *script)
{
    return script->script_p >= script->end_p;
}

int NumLinesCrossed(script_t *script)
{
    return script->line - script->lastline;
}

int ScriptSkipTo(script_t *script, char *value)
{
    int len;
    char firstchar;

    firstchar = *value;
    len = strlen(value);
    do {
        if (!PS_ReadWhiteSpace(script)) return 0;
        if (*script->script_p == firstchar) {
            if (!strncmp(script->script_p, value, len)) {
                return 1;
            }
        }
        script->script_p++;
    } while (1);
}

script_t *LoadScriptFile(const char *filename)
{
    char *buffer;
    char pathname[MAX_PATH];
    int length;
    script_t *script;

    BotImport_Print(PRT_MESSAGE, "LoadScriptFile: %s\n", filename);
    Com_sprintf(pathname, sizeof(pathname), "botfiles/%s", filename);
    length = FS_ReadFile(pathname, &buffer);
    if (length <= 0) return (void *)0;
    script = (script_t *)GetClearedMemory(sizeof(script_t));
    strcpy(script->filename, filename);
    script->buffer = buffer;
    script->length = length;
    script->script_p = script->buffer;
    script->lastscript_p = script->buffer;
    script->end_p = &script->buffer[length];
    script->tokenavailable = 0;
    script->line = 1;
    script->lastline = 1;
    SetScriptPunctuations(script, (void *)0);
    return script;
}

script_t *LoadScriptMemory(char *ptr, int length, char *name)
{
    void *buffer;
    script_t *script;

    buffer = GetClearedMemory(sizeof(script_t) + length + 1);
    script = (script_t *) buffer;
    memset(script, 0, sizeof(script_t));
    strcpy(script->filename, name);
    script->buffer = (char *) buffer + sizeof(script_t);
    script->buffer[length] = 0;
    script->length = length;

    script->script_p = script->buffer;

    script->lastscript_p = script->buffer;

    script->end_p = &script->buffer[length];

    script->tokenavailable = 0;

    script->line = 1;
    script->lastline = 1;

    SetScriptPunctuations(script, (void *)0);

    fn_8c055d78(script->buffer, ptr, length);

    return script;
}

void FreeScript(script_t *script)
{
    BotImport_Print(PRT_MESSAGE, "FreeScript: %s\n", script->filename);
    if (script->punctuationtable) FreeMemory(script->punctuationtable);
    FreeMemory(script);
    if (script->buffer != (char *)script + sizeof(script_t)) FS_FreeFile(script->buffer);
}

