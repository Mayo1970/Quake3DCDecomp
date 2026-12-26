/* be_ai_chat.c; the DC build has 16 clients, older console message code, and a StringContainsWord
   that splits words only at spaces. */
#define strcmp _builtin_strcmp
#define strcpy _builtin_strcpy
#define MAX_CLIENTS 16
#define MAX_MESSAGE_SIZE 128
#define PRT_MESSAGE 1
#define PRT_WARNING 2
#define PRT_ERROR 3
#define PRT_FATAL 4

extern unsigned char _ctype[];
#define toupper(c) ((_ctype[(c) & 0xff] & 2) ? (c) - 32 : (c))

typedef struct bot_consolemessage_s {
    int handle;
    float time;
    int type;
    char message[MAX_MESSAGE_SIZE];
    struct bot_consolemessage_s *prev, *next;
} bot_consolemessage_t;

typedef struct bot_chatstate_s {
    int gender;
    char name[32];
    char chatmessage[MAX_MESSAGE_SIZE];
    int handle;
    bot_consolemessage_t *firstmessage;
    bot_consolemessage_t *lastmessage;
    int numconsolemessages;
    struct bot_chat_s *chat;
} bot_chatstate_t;

typedef struct bot_synonym_s {
    char *string;
    float weight;
    struct bot_synonym_s *next;
} bot_synonym_t;

typedef struct bot_synonymlist_s {
    unsigned long context;
    float totalweight;
    bot_synonym_t *firstsynonym;
    struct bot_synonymlist_s *next;
} bot_synonymlist_t;

typedef struct token_s {
    char string[64];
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
typedef struct source_s source_t;

#define TT_STRING 1
#define TT_NUMBER 3
#define TT_NAME 4
#define TT_PUNCTUATION 5
#define TT_INTEGER 0x1000
#define ESCAPE_CHAR 0x01
#define MT_VARIABLE 1
#define MT_STRING 2
#define random() (1.0f * rand() / 32767)

typedef struct bot_randomstring_s {
    char *string;
    struct bot_randomstring_s *next;
} bot_randomstring_t;

typedef struct bot_randomlist_s {
    char *string;
    int numstrings;
    bot_randomstring_t *firstrandomstring;
    struct bot_randomlist_s *next;
} bot_randomlist_t;

typedef struct bot_matchstring_s {
    char *string;
    struct bot_matchstring_s *next;
} bot_matchstring_t;

typedef struct bot_matchpiece_s {
    int type;
    bot_matchstring_t *firststring;
    int variable;
    struct bot_matchpiece_s *next;
} bot_matchpiece_t;

#define MAX_MATCHVARIABLES 8

typedef struct bot_matchtemplate_s {
    unsigned long context;
    int type;
    int subtype;
    bot_matchpiece_t *first;
    struct bot_matchtemplate_s *next;
} bot_matchtemplate_t;

typedef struct bot_matchvariable_s {
    char *ptr;
    int length;
} bot_matchvariable_t;

typedef struct bot_match_s {
    char string[MAX_MESSAGE_SIZE];
    int type;
    int subtype;
    bot_matchvariable_t variables[MAX_MATCHVARIABLES];
} bot_match_t;

typedef struct bot_stringlist_s {
    char *string;
    struct bot_stringlist_s *next;
} bot_stringlist_t;

#define CHATMESSAGE_RECENTTIME 20
#define RCKFL_AND 1
#define RCKFL_NOT 2
#define RCKFL_NAME 4
#define RCKFL_GENDERFEMALE 64
#define RCKFL_GENDERMALE 128
#define RCKFL_GENDERLESS 256
#define RCKFL_VARIABLES 16
#define RCKFL_BOTNAMES 32
#define RCKFL_STRING 8

typedef struct bot_chatmessage_s {
    char *chatmessage;
    float time;
    struct bot_chatmessage_s *next;
} bot_chatmessage_t;

typedef struct bot_chattype_s {
    char name[32];
    int numchatmessages;
    bot_chatmessage_t *firstchatmessage;
    struct bot_chattype_s *next;
} bot_chattype_t;

typedef struct bot_chat_s {
    bot_chattype_t *types;
} bot_chat_t;

typedef struct bot_replychatkey_s {
    int flags;
    char *string;
    bot_matchpiece_t *match;
    struct bot_replychatkey_s *next;
} bot_replychatkey_t;

typedef struct bot_replychat_s {
    bot_replychatkey_t *keys;
    float priority;
    int numchatmessages;
    bot_chatmessage_t *firstchatmessage;
    struct bot_replychat_s *next;
} bot_replychat_t;

#define MAX_CHATTYPE_NAME 32
#define BLERR_NOERROR 0
#define BLERR_CANNOTLOADICHAT 27

typedef struct bot_ichatdata_s {
    struct bot_chat_s *chat;
    int inuse;
    char filename[64];
    char chatname[64];
} bot_ichatdata_t;

extern bot_ichatdata_t ichatdata[MAX_CLIENTS];
float LibVarGetValue(char *var_name);
void *memset(void *d, int c, unsigned long n);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Q_stricmp(const char *s1, const char *s2);
#define CHAT_GENDERLESS 0
#define CHAT_GENDERFEMALE 1
#define CHAT_GENDERMALE 2
#define CHAT_TEAM 1
extern int bot_developer;
void *GetClearedMemory(unsigned long size);
void PC_UnreadLastToken(source_t *source);
int rand(void);
int sprintf(char *buf, const char *fmt, ...);
char *strcat(char *d, const char *s);

source_t *LoadSourceFile(const char *filename);
void FreeSource(source_t *source);
int PC_ReadToken(source_t *source, token_t *token);
int PC_ExpectTokenType(source_t *source, int type, int subtype, token_t *token);
int PC_ExpectTokenString(source_t *source, char *string);
int PC_CheckTokenString(source_t *source, char *string);
int PC_ExpectAnyToken(source_t *source, token_t *token);
void SourceError(source_t *source, char *str, ...);
void StripDoubleQuotes(char *string);
void BotImport_Print(int type, char *fmt, ...);
void FreeMemory(void *ptr);
void *GetClearedHunkMemory(unsigned long size);
float LibVarValue(char *var_name, char *value);
float AAS_Time(void);
unsigned long strlen(const char *s);
int strcmp(const char *a, const char *b);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, unsigned long n);
void *memmove(void *d, const void *s, unsigned long n);
void *fn_8c055d78(void *d, const void *s, unsigned long n);

extern bot_chatstate_t *botchatstates[MAX_CLIENTS + 1];
bot_consolemessage_t *consolemessageheap = 0;
bot_consolemessage_t *freeconsolemessages = 0;
bot_matchtemplate_t *matchtemplates = 0;
bot_synonymlist_t *synonyms = 0;
bot_randomlist_t *randomstrings = 0;
bot_replychat_t *replychats = 0;

bot_chatstate_t *BotChatStateFromHandle(int handle)
{
    if (handle <= 0 || handle > MAX_CLIENTS) {
        BotImport_Print(PRT_FATAL, "chat state handle %d out of range\n", handle);
        return 0;
    }
    if (!botchatstates[handle]) {
        BotImport_Print(PRT_FATAL, "invalid chat state %d\n", handle);
        return 0;
    }
    return botchatstates[handle];
}

void InitConsoleMessageHeap(void)
{
    int i, max_messages;

    if (consolemessageheap) FreeMemory(consolemessageheap);
    max_messages = (int)LibVarValue("max_messages", "16");
    consolemessageheap = (bot_consolemessage_t *)GetClearedHunkMemory(max_messages * sizeof(bot_consolemessage_t));
    consolemessageheap[0].prev = 0;
    consolemessageheap[0].next = &consolemessageheap[1];
    for (i = 1; i < max_messages - 1; i++) {
        consolemessageheap[i].prev = &consolemessageheap[i - 1];
        consolemessageheap[i].next = &consolemessageheap[i + 1];
    }
    consolemessageheap[max_messages - 1].prev = &consolemessageheap[max_messages - 2];
    consolemessageheap[max_messages - 1].next = 0;
    freeconsolemessages = consolemessageheap;
}

bot_consolemessage_t *AllocConsoleMessage(void)
{
    bot_consolemessage_t *message;

    message = freeconsolemessages;
    if (freeconsolemessages) freeconsolemessages = freeconsolemessages->next;
    if (freeconsolemessages) freeconsolemessages->prev = 0;
    return message;
}

void FreeConsoleMessage(bot_consolemessage_t *message)
{
    if (freeconsolemessages) freeconsolemessages->prev = message;
    message->prev = 0;
    message->next = freeconsolemessages;
    freeconsolemessages = message;
}

void BotRemoveConsoleMessage(int chatstate, int handle)
{
    bot_consolemessage_t *m, *nextm;
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return;
    for (m = cs->firstmessage; m; m = nextm) {
        nextm = m->next;
        if (m->handle == handle) {
            if (m->next) m->next->prev = m->prev;
            else cs->lastmessage = m->prev;
            if (m->prev) m->prev->next = m->next;
            else cs->firstmessage = m->next;
            FreeConsoleMessage(m);
            cs->numconsolemessages--;
            break;
        }
    }
}

void BotQueueConsoleMessage(int chatstate, int type, char *message)
{
    bot_consolemessage_t *m;
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return;
    m = AllocConsoleMessage();
    if (!m) {
        BotImport_Print(PRT_ERROR, "empty console message heap\n");
        return;
    }
    cs->handle++;
    if (cs->handle <= 0 || cs->handle > 8192) cs->handle = 1;
    m->handle = cs->handle;
    m->time = AAS_Time();
    m->type = type;
    strncpy(m->message, message, MAX_MESSAGE_SIZE);
    m->next = 0;
    if (cs->lastmessage) {
        cs->lastmessage->next = m;
        m->prev = cs->lastmessage;
        cs->lastmessage = m;
    } else {
        cs->lastmessage = m;
        cs->firstmessage = m;
        m->prev = 0;
    }
    cs->numconsolemessages++;
}

int BotNextConsoleMessage(int chatstate, bot_consolemessage_t *cm)
{
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return 0;
    if (cs->firstmessage) {
        fn_8c055d78(cm, cs->firstmessage, sizeof(bot_consolemessage_t));
        cm->next = cm->prev = 0;
        return cm->handle;
    }
    return 0;
}

int BotNumConsoleMessages(int chatstate)
{
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return 0;
    return cs->numconsolemessages;
}

int IsWhiteSpace(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
        c == '(' || c == ')' || c == '?' || c == '\'' || c == ':' || c == ',' ||
        c == '[' || c == ']' || c == '-' || c == '_' || c == '+' || c == '=') return 0;
    return 1;
}

void BotRemoveTildes(char *message)
{
    int i;

    for (i = 0; message[i]; i++) {
        if (message[i] == '~') {
            memmove(&message[i], &message[i + 1], strlen(&message[i + 1]) + 1);
        }
    }
}

void UnifyWhiteSpaces(char *string)
{
    char *ptr, *oldptr;

    for (ptr = oldptr = string; *ptr; oldptr = ptr) {
        while (*ptr && IsWhiteSpace(*ptr)) ptr++;
        if (ptr > oldptr) {
            if (oldptr > string && *ptr) *oldptr++ = ' ';
            if (ptr > oldptr) memmove(oldptr, ptr, strlen(ptr) + 1);
        }
        while (*ptr && !IsWhiteSpace(*ptr)) ptr++;
    }
}

int StringContains(char *str1, char *str2, int casesensitive)
{
    int len, i, j, index;

    if (str1 == 0 || str2 == 0) return -1;
    len = strlen(str1) - strlen(str2);
    index = 0;
    for (i = 0; i <= len; i++, str1++, index++) {
        for (j = 0; str2[j]; j++) {
            if (casesensitive) {
                if (str1[j] != str2[j]) break;
            } else {
                if (toupper(str1[j]) != toupper(str2[j])) break;
            }
        }
        if (!str2[j]) return index;
    }
    return -1;
}

char *StringContainsWord(char *str1, char *str2, int casesensitive)
{
    int len, i, j;

    len = strlen(str1) - strlen(str2);
    for (i = 0; i <= len; i++, str1++) {
        if (i) {
            while (*str1 && *str1 != ' ') str1++;
            if (!*str1) break;
            str1++;
        }
        for (j = 0; str2[j]; j++) {
            if (casesensitive) {
                if (str1[j] != str2[j]) break;
            } else {
                if (toupper(str1[j]) != toupper(str2[j])) break;
            }
        }
        if (!str2[j]) {
            if (!str1[j] || str1[j] == ' ') return str1;
        }
    }
    return 0;
}

void StringReplaceWords(char *string, char *synonym, char *replacement)
{
    char *str, *str2;

    str = StringContainsWord(string, synonym, 0);
    while (str) {
        str2 = StringContainsWord(string, replacement, 0);
        while (str2) {
            if (str2 <= str && str < str2 + strlen(replacement)) break;
            str2 = StringContainsWord(str2 + 1, replacement, 0);
        }
        if (!str2) {
            memmove(str + strlen(replacement), str + strlen(synonym), strlen(str + strlen(synonym)) + 1);
            fn_8c055d78(str, replacement, strlen(replacement));
        }
        str = StringContainsWord(str + strlen(replacement), synonym, 0);
    }
}

void BotDumpSynonymList(void *synlist)
{
    (void)synlist;
}

bot_synonymlist_t *BotLoadSynonyms(char *filename)
{
    int pass, size, contextlevel, numsynonyms;
    unsigned long context, contextstack[32];
    char *ptr = 0;
    source_t *source;
    token_t token;
    bot_synonymlist_t *synlist, *lastsyn, *syn;
    bot_synonym_t *synonym, *lastsynonym;
    char *buf = 0;

    size = 0;
    synlist = 0;
    syn = 0;
    synonym = 0;
    for (pass = 0; pass < 2; pass++) {
        if (pass && size) {
            ptr = buf = (char *)GetClearedHunkMemory(size);
            size = 0;
        }
        source = LoadSourceFile(filename);
        if (!source) {
            BotImport_Print(PRT_ERROR, "counldn't load %s\n", filename);
            return 0;
        }
        context = 0;
        contextlevel = 0;
        synlist = 0;
        lastsyn = 0;
        while (PC_ReadToken(source, &token)) {
            if (token.type == TT_NUMBER) {
                context |= token.intvalue;
                contextstack[contextlevel] = token.intvalue;
                contextlevel++;
                if (contextlevel >= 32) {
                    SourceError(source, "more than 32 context levels");
                    FreeSource(source);
                    return 0;
                }
                if (!PC_ExpectTokenString(source, "{")) {
                    FreeSource(source);
                    return 0;
                }
            } else if (token.type == TT_PUNCTUATION) {
                if (!strcmp(token.string, "}")) {
                    contextlevel--;
                    if (contextlevel < 0) {
                        SourceError(source, "too many }");
                        FreeSource(source);
                        return 0;
                    }
                    context &= ~contextstack[contextlevel];
                } else if (!strcmp(token.string, "[")) {
                    size += sizeof(bot_synonymlist_t);
                    if (pass) {
                        syn = (bot_synonymlist_t *)ptr;
                        ptr = buf + size;
                        syn->context = context;
                        syn->firstsynonym = 0;
                        syn->next = 0;
                        if (lastsyn) lastsyn->next = syn;
                        else synlist = syn;
                        lastsyn = syn;
                    }
                    numsynonyms = 0;
                    lastsynonym = 0;
                    while (1) {
                        if (!PC_ExpectTokenString(source, "(") ||
                            !PC_ExpectTokenType(source, TT_STRING, 0, &token)) {
                            FreeSource(source);
                            return 0;
                        }
                        StripDoubleQuotes(token.string);
                        if (strlen(token.string) <= 0) {
                            SourceError(source, "empty string", token.string);
                            FreeSource(source);
                            return 0;
                        }
                        size += sizeof(bot_synonym_t) + strlen(token.string) + 1;
                        size = (size + 3) & ~3;
                        if (pass) {
                            synonym = (bot_synonym_t *)ptr;
                            ptr += sizeof(bot_synonym_t);
                            synonym->string = ptr;
                            strcpy(synonym->string, token.string);
                            ptr = buf + size;
                            if (lastsynonym) lastsynonym->next = synonym;
                            else syn->firstsynonym = synonym;
                            lastsynonym = synonym;
                        }
                        numsynonyms++;
                        if (!PC_ExpectTokenString(source, ",") ||
                            !PC_ExpectTokenType(source, TT_NUMBER, 0, &token) ||
                            !PC_ExpectTokenString(source, ")")) {
                            FreeSource(source);
                            return 0;
                        }
                        if (pass) {
                            synonym->weight = token.floatvalue;
                            syn->totalweight += synonym->weight;
                        }
                        if (PC_CheckTokenString(source, "]")) break;
                        if (!PC_ExpectTokenString(source, ",")) {
                            FreeSource(source);
                            return 0;
                        }
                    }
                    if (numsynonyms < 2) {
                        SourceError(source, "synonym must have at least two entries\n");
                        FreeSource(source);
                        return 0;
                    }
                } else {
                    SourceError(source, "unexpected %s", token.string);
                    FreeSource(source);
                    return 0;
                }
            }
        }
        FreeSource(source);
        if (contextlevel > 0) {
            SourceError(source, "missing }");
            return 0;
        }
    }
    BotImport_Print(PRT_MESSAGE, "loaded %s\n", filename);
    return synlist;
}

void BotReplaceSynonyms(char *string, unsigned long context)
{
    bot_synonymlist_t *syn;
    bot_synonym_t *synonym;

    for (syn = synonyms; syn; syn = syn->next) {
        if (!(syn->context & context)) continue;
        for (synonym = syn->firstsynonym->next; synonym; synonym = synonym->next) {
            StringReplaceWords(string, synonym->string, syn->firstsynonym->string);
        }
    }
}

void BotReplaceWeightedSynonyms(char *string, unsigned long context)
{
    bot_synonymlist_t *syn;
    bot_synonym_t *synonym, *replacement;
    float weight, curweight;

    for (syn = synonyms; syn; syn = syn->next) {
        if (!(syn->context & context)) continue;
        weight = random() * syn->totalweight;
        if (!weight) continue;
        curweight = 0;
        for (replacement = syn->firstsynonym; replacement; replacement = replacement->next) {
            curweight += replacement->weight;
            if (weight < curweight) break;
        }
        if (!replacement) continue;
        for (synonym = syn->firstsynonym; synonym; synonym = synonym->next) {
            if (synonym == replacement) continue;
            StringReplaceWords(string, synonym->string, replacement->string);
        }
    }
}

void BotReplaceReplySynonyms(char *string, unsigned long context)
{
    char *str1, *str2, *replacement;
    bot_synonymlist_t *syn;
    bot_synonym_t *synonym;

    for (str1 = string; *str1;) {
        while (*str1 && *str1 <= ' ') str1++;
        if (!*str1) break;
        for (syn = synonyms; syn; syn = syn->next) {
            if (!(syn->context & context)) continue;
            for (synonym = syn->firstsynonym->next; synonym; synonym = synonym->next) {
                str2 = StringContainsWord(str1, synonym->string, 0);
                if (!str2 || str2 != str1) continue;
                replacement = syn->firstsynonym->string;
                str2 = StringContainsWord(str1, replacement, 0);
                if (str2 && str2 == str1) continue;
                memmove(str1 + strlen(replacement), str1 + strlen(synonym->string),
                        strlen(str1 + strlen(synonym->string)) + 1);
                fn_8c055d78(str1, replacement, strlen(replacement));
                break;
            }
            if (synonym) break;
        }
        while (*str1 && *str1 > ' ') str1++;
        if (!*str1) break;
    }
}

int BotLoadChatMessage(source_t *source, char *chatmessagestring)
{
    char *ptr;
    token_t token;

    ptr = chatmessagestring;
    *ptr = 0;
    while (1) {
        if (!PC_ExpectAnyToken(source, &token)) return 0;
        if (token.type == TT_STRING) {
            StripDoubleQuotes(token.string);
            if (strlen(ptr) + strlen(token.string) + 1 > MAX_MESSAGE_SIZE) {
                SourceError(source, "chat message too long\n");
                return 0;
            }
            strcat(ptr, token.string);
        } else if (token.type == TT_NUMBER && (token.subtype & TT_INTEGER)) {
            if (strlen(ptr) + 7 > MAX_MESSAGE_SIZE) {
                SourceError(source, "chat message too long\n");
                return 0;
            }
            sprintf(&ptr[strlen(ptr)], "%cv%d%c", ESCAPE_CHAR, (int)token.intvalue, ESCAPE_CHAR);
        } else if (token.type == TT_NAME) {
            if (strlen(ptr) + 7 > MAX_MESSAGE_SIZE) {
                SourceError(source, "chat message too long\n");
                return 0;
            }
            sprintf(&ptr[strlen(ptr)], "%cr%s%c", ESCAPE_CHAR, token.string, ESCAPE_CHAR);
        } else {
            SourceError(source, "unknown message component %s\n", token.string);
            return 0;
        }
        if (PC_CheckTokenString(source, ";")) break;
        if (!PC_ExpectTokenString(source, ",")) return 0;
    }
    return 1;
}

void BotDumpRandomStringList(bot_randomlist_t *randomlist)
{
    (void)randomlist;
}

bot_randomlist_t *BotLoadRandomStrings(char *filename)
{
    int pass, size;
    char *ptr = 0, chatmessagestring[MAX_MESSAGE_SIZE];
    source_t *source;
    token_t token;
    bot_randomlist_t *randomlist, *lastrandom, *random;
    bot_randomstring_t *randomstring;

    size = 0;
    randomlist = 0;
    random = 0;
    for (pass = 0; pass < 2; pass++) {
        if (pass && size) ptr = (char *)GetClearedHunkMemory(size);
        source = LoadSourceFile(filename);
        if (!source) {
            BotImport_Print(PRT_ERROR, "counldn't load %s\n", filename);
            return 0;
        }
        randomlist = 0;
        lastrandom = 0;
        while (PC_ReadToken(source, &token)) {
            if (token.type != TT_NAME) {
                SourceError(source, "unknown random %s", token.string);
                FreeSource(source);
                return 0;
            }
            size += sizeof(bot_randomlist_t) + strlen(token.string) + 1;
            if (pass) {
                random = (bot_randomlist_t *)ptr;
                ptr += sizeof(bot_randomlist_t);
                random->string = ptr;
                ptr += strlen(token.string) + 1;
                strcpy(random->string, token.string);
                random->firstrandomstring = 0;
                random->numstrings = 0;
                if (lastrandom) lastrandom->next = random;
                else randomlist = random;
                lastrandom = random;
            }
            if (!PC_ExpectTokenString(source, "=") ||
                !PC_ExpectTokenString(source, "{")) {
                FreeSource(source);
                return 0;
            }
            while (!PC_CheckTokenString(source, "}")) {
                if (!BotLoadChatMessage(source, chatmessagestring)) {
                    FreeSource(source);
                    return 0;
                }
                size += sizeof(bot_randomstring_t) + strlen(chatmessagestring) + 1;
                if (pass) {
                    randomstring = (bot_randomstring_t *)ptr;
                    ptr += sizeof(bot_randomstring_t);
                    randomstring->string = ptr;
                    ptr += strlen(chatmessagestring) + 1;
                    strcpy(randomstring->string, chatmessagestring);
                    random->numstrings++;
                    randomstring->next = random->firstrandomstring;
                    random->firstrandomstring = randomstring;
                }
            }
        }
        FreeSource(source);
    }
    BotImport_Print(PRT_MESSAGE, "loaded %s\n", filename);
    return randomlist;
}

char *RandomString(char *name)
{
    bot_randomlist_t *random;
    bot_randomstring_t *rs;
    int i;

    for (random = randomstrings; random; random = random->next) {
        if (!strcmp(random->string, name)) {
            i = random() * random->numstrings;
            for (rs = random->firstrandomstring; rs; rs = rs->next) {
                if (--i < 0) break;
            }
            if (rs) {
                return rs->string;
            }
        }
    }
    return 0;
}

void BotDumpMatchTemplates(void *matches)
{
    (void)matches;
}

void BotFreeMatchPieces(bot_matchpiece_t *matchpieces)
{
    bot_matchpiece_t *mp, *nextmp;
    bot_matchstring_t *ms, *nextms;

    for (mp = matchpieces; mp; mp = nextmp) {
        nextmp = mp->next;
        if (mp->type == MT_STRING) {
            for (ms = mp->firststring; ms; ms = nextms) {
                nextms = ms->next;
                FreeMemory(ms);
            }
        }
        FreeMemory(mp);
    }
}

bot_matchpiece_t *BotLoadMatchPieces(source_t *source, char *endtoken)
{
    int lastwasvariable, emptystring;
    token_t token;
    bot_matchpiece_t *matchpiece, *firstpiece, *lastpiece;
    bot_matchstring_t *matchstring, *lastmatchstring;

    firstpiece = 0;
    lastpiece = 0;
    lastwasvariable = 0;
    while (PC_ReadToken(source, &token)) {
        if (token.type == TT_NUMBER && (token.subtype & TT_INTEGER)) {
            if (token.intvalue < 0 || token.intvalue >= MAX_MATCHVARIABLES) {
                SourceError(source, "can't have more than %d match variables\n", MAX_MATCHVARIABLES);
                FreeSource(source);
                BotFreeMatchPieces(firstpiece);
                return 0;
            }
            if (lastwasvariable) {
                SourceError(source, "not allowed to have adjacent variables\n");
                FreeSource(source);
                BotFreeMatchPieces(firstpiece);
                return 0;
            }
            lastwasvariable = 1;
            matchpiece = (bot_matchpiece_t *)GetClearedHunkMemory(sizeof(bot_matchpiece_t));
            matchpiece->type = MT_VARIABLE;
            matchpiece->variable = token.intvalue;
            matchpiece->next = 0;
            if (lastpiece) lastpiece->next = matchpiece;
            else firstpiece = matchpiece;
            lastpiece = matchpiece;
        } else if (token.type == TT_STRING) {
            matchpiece = (bot_matchpiece_t *)GetClearedHunkMemory(sizeof(bot_matchpiece_t));
            matchpiece->firststring = 0;
            matchpiece->type = MT_STRING;
            matchpiece->variable = 0;
            matchpiece->next = 0;
            if (lastpiece) lastpiece->next = matchpiece;
            else firstpiece = matchpiece;
            lastpiece = matchpiece;
            lastmatchstring = 0;
            emptystring = 0;
            do {
                if (matchpiece->firststring) {
                    if (!PC_ExpectTokenType(source, TT_STRING, 0, &token)) {
                        FreeSource(source);
                        BotFreeMatchPieces(firstpiece);
                        return 0;
                    }
                }
                StripDoubleQuotes(token.string);
                matchstring = (bot_matchstring_t *)GetClearedHunkMemory(sizeof(bot_matchstring_t) + strlen(token.string) + 1);
                matchstring->string = (char *)matchstring + sizeof(bot_matchstring_t);
                strcpy(matchstring->string, token.string);
                if (!strlen(token.string)) emptystring = 1;
                matchstring->next = 0;
                if (lastmatchstring) lastmatchstring->next = matchstring;
                else matchpiece->firststring = matchstring;
                lastmatchstring = matchstring;
            } while (PC_CheckTokenString(source, "|"));
            if (!emptystring) lastwasvariable = 0;
        } else {
            SourceError(source, "invalid token %s\n", token.string);
            FreeSource(source);
            BotFreeMatchPieces(firstpiece);
            return 0;
        }
        if (PC_CheckTokenString(source, endtoken)) break;
        if (!PC_ExpectTokenString(source, ",")) {
            FreeSource(source);
            BotFreeMatchPieces(firstpiece);
            return 0;
        }
    }
    return firstpiece;
}

void BotFreeMatchTemplates(bot_matchtemplate_t *mt)
{
    bot_matchtemplate_t *nextmt;

    for (; mt; mt = nextmt) {
        nextmt = mt->next;
        BotFreeMatchPieces(mt->first);
        FreeMemory(mt);
    }
}

bot_matchtemplate_t *BotLoadMatchTemplates(char *matchfile)
{
    source_t *source;
    token_t token;
    bot_matchtemplate_t *matchtemplate, *matches, *lastmatch;
    unsigned long context;

    source = LoadSourceFile(matchfile);
    if (!source) {
        BotImport_Print(PRT_ERROR, "counldn't load %s\n", matchfile);
        return 0;
    }
    matches = 0;
    lastmatch = 0;
    while (PC_ReadToken(source, &token)) {
        if (token.type != TT_NUMBER || !(token.subtype & TT_INTEGER)) {
            SourceError(source, "expected integer, found %s\n", token.string);
            BotFreeMatchTemplates(matches);
            FreeSource(source);
            return 0;
        }
        context = token.intvalue;
        if (!PC_ExpectTokenString(source, "{")) {
            BotFreeMatchTemplates(matches);
            FreeSource(source);
            return 0;
        }
        while (PC_ReadToken(source, &token)) {
            if (!strcmp(token.string, "}")) break;
            PC_UnreadLastToken(source);
            matchtemplate = (bot_matchtemplate_t *)GetClearedHunkMemory(sizeof(bot_matchtemplate_t));
            matchtemplate->context = context;
            matchtemplate->next = 0;
            if (lastmatch) lastmatch->next = matchtemplate;
            else matches = matchtemplate;
            lastmatch = matchtemplate;
            matchtemplate->first = BotLoadMatchPieces(source, "=");
            if (!matchtemplate->first) {
                BotFreeMatchTemplates(matches);
                return 0;
            }
            if (!PC_ExpectTokenString(source, "(") ||
                !PC_ExpectTokenType(source, TT_NUMBER, TT_INTEGER, &token)) {
                BotFreeMatchTemplates(matches);
                FreeSource(source);
                return 0;
            }
            matchtemplate->type = token.intvalue;
            if (!PC_ExpectTokenString(source, ",") ||
                !PC_ExpectTokenType(source, TT_NUMBER, TT_INTEGER, &token)) {
                BotFreeMatchTemplates(matches);
                FreeSource(source);
                return 0;
            }
            matchtemplate->subtype = token.intvalue;
            if (!PC_ExpectTokenString(source, ")") ||
                !PC_ExpectTokenString(source, ";")) {
                BotFreeMatchTemplates(matches);
                FreeSource(source);
                return 0;
            }
        }
    }
    FreeSource(source);
    BotImport_Print(PRT_MESSAGE, "loaded %s\n", matchfile);
    return matches;
}

int StringsMatch(bot_matchpiece_t *pieces, bot_match_t *match)
{
    int lastvariable, index;
    char *strptr, *newstrptr;
    bot_matchpiece_t *mp;
    bot_matchstring_t *ms;

    lastvariable = -1;
    strptr = match->string;
    for (mp = pieces; mp; mp = mp->next) {
        if (mp->type == MT_STRING) {
            newstrptr = 0;
            for (ms = mp->firststring; ms; ms = ms->next) {
                if (!strlen(ms->string)) {
                    newstrptr = strptr;
                    break;
                }
                index = StringContains(strptr, ms->string, 0);
                if (index >= 0) {
                    newstrptr = strptr + index;
                    if (lastvariable >= 0) {
                        match->variables[lastvariable].length = newstrptr - match->variables[lastvariable].ptr;
                        lastvariable = -1;
                        break;
                    } else if (index == 0) {
                        break;
                    }
                    newstrptr = 0;
                }
            }
            if (!newstrptr) return 0;
            strptr = newstrptr + strlen(ms->string);
        } else if (mp->type == MT_VARIABLE) {
            match->variables[mp->variable].ptr = strptr;
            lastvariable = mp->variable;
        }
    }
    if (!mp && (lastvariable >= 0 || !strlen(strptr))) {
        if (lastvariable >= 0) {
            match->variables[lastvariable].length = strlen(match->variables[lastvariable].ptr);
        }
        return 1;
    }
    return 0;
}

int BotFindMatch(char *str, bot_match_t *match, unsigned long context)
{
    int i;
    bot_matchtemplate_t *ms;

    strncpy(match->string, str, MAX_MESSAGE_SIZE);
    while (strlen(match->string) &&
           match->string[strlen(match->string) - 1] == '\n') {
        match->string[strlen(match->string) - 1] = '\0';
    }
    for (ms = matchtemplates; ms; ms = ms->next) {
        if (!(ms->context & context)) continue;
        for (i = 0; i < MAX_MATCHVARIABLES; i++) match->variables[i].ptr = 0;
        if (StringsMatch(ms->first, match)) {
            match->type = ms->type;
            match->subtype = ms->subtype;
            return 1;
        }
    }
    return 0;
}

void BotMatchVariable(bot_match_t *match, int variable, char *buf, int size)
{
    if (variable < 0 || variable >= MAX_MATCHVARIABLES) {
        BotImport_Print(PRT_FATAL, "BotMatchVariable: variable out of range\n");
        strcpy(buf, "");
        return;
    }
    if (match->variables[variable].ptr) {
        if (match->variables[variable].length < size)
            size = match->variables[variable].length + 1;
        strncpy(buf, match->variables[variable].ptr, size - 1);
        buf[size - 1] = '\0';
    } else {
        strcpy(buf, "");
    }
    return;
}

bot_stringlist_t *BotFindStringInList(bot_stringlist_t *list, char *string)
{
    bot_stringlist_t *s;

    for (s = list; s; s = s->next) {
        if (!strcmp(s->string, string)) return s;
    }
    return 0;
}

bot_stringlist_t *BotCheckChatMessageIntegrety(char *message, bot_stringlist_t *stringlist)
{
    int i;
    char *msgptr;
    char temp[MAX_MESSAGE_SIZE];
    bot_stringlist_t *s;

    msgptr = message;
    while (*msgptr) {
        if (*msgptr == ESCAPE_CHAR) {
            msgptr++;
            switch (*msgptr) {
            case 'v': {
                msgptr++;
                while (*msgptr && *msgptr != ESCAPE_CHAR) msgptr++;
                if (*msgptr) msgptr++;
                break;
            }
            case 'r': {
                msgptr++;
                for (i = 0; (*msgptr && *msgptr != ESCAPE_CHAR); i++) {
                    temp[i] = *msgptr++;
                }
                temp[i] = '\0';
                if (*msgptr) msgptr++;
                if (!RandomString(temp)) {
                    if (!BotFindStringInList(stringlist, temp)) {
                        s = GetClearedMemory(sizeof(bot_stringlist_t) + strlen(temp) + 1);
                        s->string = (char *)s + sizeof(bot_stringlist_t);
                        strcpy(s->string, temp);
                        s->next = stringlist;
                        stringlist = s;
                    }
                }
                break;
            }
            default: {
                BotImport_Print(PRT_FATAL, "BotCheckChatMessageIntegrety: message \"%s\" invalid escape char\n", message);
                break;
            }
            }
        } else {
            msgptr++;
        }
    }
    return stringlist;
}

void BotCheckReplyChatIntegrety(bot_replychat_t *replychat)
{
    bot_replychat_t *rp;
    bot_chatmessage_t *cm;
    bot_stringlist_t *stringlist, *s, *nexts;

    stringlist = 0;
    for (rp = replychat; rp; rp = rp->next) {
        for (cm = rp->firstchatmessage; cm; cm = cm->next) {
            stringlist = BotCheckChatMessageIntegrety(cm->chatmessage, stringlist);
        }
    }
    for (s = stringlist; s; s = nexts) {
        nexts = s->next;
        FreeMemory(s);
    }
}

void BotCheckInitialChatIntegrety(bot_chat_t *chat)
{
    bot_chattype_t *t;
    bot_chatmessage_t *cm;
    bot_stringlist_t *stringlist, *s, *nexts;

    stringlist = 0;
    for (t = chat->types; t; t = t->next) {
        for (cm = t->firstchatmessage; cm; cm = cm->next) {
            stringlist = BotCheckChatMessageIntegrety(cm->chatmessage, stringlist);
        }
    }
    for (s = stringlist; s; s = nexts) {
        nexts = s->next;
        FreeMemory(s);
    }
}

void BotDumpReplyChat(bot_replychat_t *replychat)
{
    (void)replychat;
}

void BotFreeReplyChat(bot_replychat_t *replychat)
{
    bot_replychat_t *rp, *nextrp;
    bot_replychatkey_t *key, *nextkey;
    bot_chatmessage_t *cm, *nextcm;

    for (rp = replychat; rp; rp = nextrp) {
        nextrp = rp->next;
        for (key = rp->keys; key; key = nextkey) {
            nextkey = key->next;
            if (key->match) BotFreeMatchPieces(key->match);
            if (key->string) FreeMemory(key->string);
            FreeMemory(key);
        }
        for (cm = rp->firstchatmessage; cm; cm = nextcm) {
            nextcm = cm->next;
            FreeMemory(cm);
        }
        FreeMemory(rp);
    }
}

bot_replychat_t *BotLoadReplyChat(char *filename)
{
    char chatmessagestring[MAX_MESSAGE_SIZE];
    char namebuffer[MAX_MESSAGE_SIZE];
    source_t *source;
    token_t token;
    bot_chatmessage_t *chatmessage = 0;
    bot_replychat_t *replychat, *replychatlist;
    bot_replychatkey_t *key;

    source = LoadSourceFile(filename);
    if (!source) {
        BotImport_Print(PRT_ERROR, "counldn't load %s\n", filename);
        return 0;
    }
    replychatlist = 0;
    while (PC_ReadToken(source, &token)) {
        if (strcmp(token.string, "[")) {
            SourceError(source, "expected [, found %s", token.string);
            BotFreeReplyChat(replychatlist);
            FreeSource(source);
            return 0;
        }
        replychat = GetClearedHunkMemory(sizeof(bot_replychat_t));
        replychat->keys = 0;
        replychat->next = replychatlist;
        replychatlist = replychat;
        do {
            key = (bot_replychatkey_t *)GetClearedHunkMemory(sizeof(bot_replychatkey_t));
            key->flags = 0;
            key->string = 0;
            key->match = 0;
            key->next = replychat->keys;
            replychat->keys = key;
            if (PC_CheckTokenString(source, "&")) key->flags |= RCKFL_AND;
            else if (PC_CheckTokenString(source, "!")) key->flags |= RCKFL_NOT;
            if (PC_CheckTokenString(source, "name")) key->flags |= RCKFL_NAME;
            else if (PC_CheckTokenString(source, "female")) key->flags |= RCKFL_GENDERFEMALE;
            else if (PC_CheckTokenString(source, "male")) key->flags |= RCKFL_GENDERMALE;
            else if (PC_CheckTokenString(source, "it")) key->flags |= RCKFL_GENDERLESS;
            else if (PC_CheckTokenString(source, "(")) {
                key->flags |= RCKFL_VARIABLES;
                key->match = BotLoadMatchPieces(source, ")");
                if (!key->match) {
                    BotFreeReplyChat(replychatlist);
                    return 0;
                }
            } else if (PC_CheckTokenString(source, "<")) {
                key->flags |= RCKFL_BOTNAMES;
                strcpy(namebuffer, "");
                do {
                    if (!PC_ExpectTokenType(source, TT_STRING, 0, &token)) {
                        BotFreeReplyChat(replychatlist);
                        FreeSource(source);
                        return 0;
                    }
                    StripDoubleQuotes(token.string);
                    if (strlen(namebuffer)) strcat(namebuffer, "\\");
                    strcat(namebuffer, token.string);
                } while (PC_CheckTokenString(source, ","));
                if (!PC_ExpectTokenString(source, ">")) {
                    BotFreeReplyChat(replychatlist);
                    FreeSource(source);
                    return 0;
                }
                key->string = (char *)GetClearedHunkMemory(strlen(namebuffer) + 1);
                strcpy(key->string, namebuffer);
            } else {
                key->flags |= RCKFL_STRING;
                if (!PC_ExpectTokenType(source, TT_STRING, 0, &token)) {
                    BotFreeReplyChat(replychatlist);
                    FreeSource(source);
                    return 0;
                }
                StripDoubleQuotes(token.string);
                key->string = (char *)GetClearedHunkMemory(strlen(token.string) + 1);
                strcpy(key->string, token.string);
            }
            PC_CheckTokenString(source, ",");
        } while (!PC_CheckTokenString(source, "]"));
        if (!PC_ExpectTokenString(source, "=") ||
            !PC_ExpectTokenType(source, TT_NUMBER, 0, &token)) {
            BotFreeReplyChat(replychatlist);
            FreeSource(source);
            return 0;
        }
        replychat->priority = token.floatvalue;
        if (!PC_ExpectTokenString(source, "{")) {
            BotFreeReplyChat(replychatlist);
            FreeSource(source);
            return 0;
        }
        replychat->numchatmessages = 0;
        while (!PC_CheckTokenString(source, "}")) {
            if (!BotLoadChatMessage(source, chatmessagestring)) {
                BotFreeReplyChat(replychatlist);
                FreeSource(source);
                return 0;
            }
            chatmessage = (bot_chatmessage_t *)GetClearedHunkMemory(sizeof(bot_chatmessage_t) + strlen(chatmessagestring) + 1);
            chatmessage->chatmessage = (char *)chatmessage + sizeof(bot_chatmessage_t);
            strcpy(chatmessage->chatmessage, chatmessagestring);
            chatmessage->time = -2 * CHATMESSAGE_RECENTTIME;
            chatmessage->next = replychat->firstchatmessage;
            replychat->firstchatmessage = chatmessage;
            replychat->numchatmessages++;
        }
    }
    FreeSource(source);
    BotImport_Print(PRT_MESSAGE, "loaded %s\n", filename);
    if (bot_developer) {
        BotCheckReplyChatIntegrety(replychatlist);
    }
    if (!replychatlist) BotImport_Print(PRT_MESSAGE, "no rchats\n");
    return replychatlist;
}

void BotDumpInitialChat(bot_chat_t *chat)
{
    (void)chat;
}

bot_chat_t *BotLoadInitialChat(char *chatfile, char *chatname)
{
    int pass, foundchat, indent, size;
    char *ptr = 0, *buf = 0;
    char chatmessagestring[MAX_MESSAGE_SIZE];
    source_t *source;
    token_t token;
    bot_chat_t *chat = 0;
    bot_chattype_t *chattype = 0;
    bot_chatmessage_t *chatmessage = 0;

    size = 0;
    foundchat = 0;
    for (pass = 0; pass < 2; pass++) {
        if (pass && size) ptr = buf = (char *)GetClearedMemory(size);
        source = LoadSourceFile(chatfile);
        if (!source) {
            BotImport_Print(PRT_ERROR, "counldn't load %s\n", chatfile);
            return 0;
        }
        size = sizeof(bot_chat_t);
        if (pass) {
            chat = (bot_chat_t *)ptr;
            ptr = buf + size;
        }
        while (PC_ReadToken(source, &token)) {
            if (!strcmp(token.string, "chat")) {
                if (!PC_ExpectTokenType(source, TT_STRING, 0, &token)) {
                    FreeSource(source);
                    return 0;
                }
                StripDoubleQuotes(token.string);
                if (!PC_ExpectTokenString(source, "{")) {
                    FreeSource(source);
                    return 0;
                }
                if (!Q_stricmp(token.string, chatname)) {
                    foundchat = 1;
                    while (1) {
                        if (!PC_ExpectAnyToken(source, &token)) {
                            FreeSource(source);
                            return 0;
                        }
                        if (!strcmp(token.string, "}")) break;
                        if (strcmp(token.string, "type")) {
                            SourceError(source, "expected type found %s\n", token.string);
                            FreeSource(source);
                            return 0;
                        }
                        if (!PC_ExpectTokenType(source, TT_STRING, 0, &token) ||
                            !PC_ExpectTokenString(source, "{")) {
                            FreeSource(source);
                            return 0;
                        }
                        StripDoubleQuotes(token.string);
                        size += sizeof(bot_chattype_t);
                        if (pass) {
                            chattype = (bot_chattype_t *)ptr;
                            strncpy(chattype->name, token.string, MAX_CHATTYPE_NAME);
                            chattype->firstchatmessage = 0;
                            chattype->next = chat->types;
                            chat->types = chattype;
                            ptr = buf + size;
                        }
                        while (!PC_CheckTokenString(source, "}")) {
                            if (!BotLoadChatMessage(source, chatmessagestring)) {
                                FreeSource(source);
                                return 0;
                            }
                            size += sizeof(bot_chatmessage_t) + strlen(chatmessagestring) + 1;
                            size = (size + 3) & ~3;
                            if (pass) {
                                chatmessage = (bot_chatmessage_t *)ptr;
                                chatmessage->time = -2 * CHATMESSAGE_RECENTTIME;
                                chatmessage->next = chattype->firstchatmessage;
                                chattype->firstchatmessage = chatmessage;
                                ptr += sizeof(bot_chatmessage_t);
                                chatmessage->chatmessage = ptr;
                                strcpy(chatmessage->chatmessage, chatmessagestring);
                                ptr = buf + size;
                                chattype->numchatmessages++;
                            }
                        }
                    }
                } else {
                    indent = 1;
                    while (indent) {
                        if (!PC_ExpectAnyToken(source, &token)) {
                            FreeSource(source);
                            return 0;
                        }
                        if (!strcmp(token.string, "{")) indent++;
                        else if (!strcmp(token.string, "}")) indent--;
                    }
                }
            } else {
                SourceError(source, "unknown definition %s\n", token.string);
                FreeSource(source);
                return 0;
            }
        }
        FreeSource(source);
        if (!foundchat) {
            BotImport_Print(PRT_ERROR, "couldn't find chat %s in %s\n", chatname, chatfile);
            return 0;
        }
    }
    BotImport_Print(PRT_MESSAGE, "loaded %s from %s\n", chatname, chatfile);
    if (bot_developer) {
        BotCheckInitialChatIntegrety(chat);
    }
    return chat;
}

void BotFreeChatFile(int chatstate)
{
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return;
    if (cs->chat) FreeMemory(cs->chat);
    cs->chat = 0;
}

int BotLoadChatFile(int chatstate, char *chatfile, char *chatname)
{
    bot_chatstate_t *cs;
    int n, avail = 0;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return BLERR_CANNOTLOADICHAT;
    BotFreeChatFile(chatstate);
    if (!LibVarGetValue("bot_reloadcharacters")) {
        avail = -1;
        for (n = 0; n < MAX_CLIENTS; n++) {
            if (!ichatdata[n].inuse) {
                if (avail == -1) {
                    avail = n;
                }
                continue;
            }
            if (strcmp(chatfile, ichatdata[n].filename) != 0) {
                continue;
            }
            if (strcmp(chatname, ichatdata[n].chatname) != 0) {
                continue;
            }
            cs->chat = ichatdata[n].chat;
            return BLERR_NOERROR;
        }
        if (avail == -1) {
            BotImport_Print(PRT_FATAL, "ichatdata table full; couldn't load chat %s from %s\n", chatname, chatfile);
            return BLERR_CANNOTLOADICHAT;
        }
    }
    cs->chat = BotLoadInitialChat(chatfile, "");
    if (!cs->chat) {
        BotImport_Print(PRT_FATAL, "couldn't load chat %s from %s\n", chatname, chatfile);
        return BLERR_CANNOTLOADICHAT;
    }
    if (!LibVarGetValue("bot_reloadcharacters")) {
        ichatdata[avail].chat = cs->chat;
        Q_strncpyz(ichatdata[avail].chatname, chatname, sizeof(ichatdata[avail].chatname));
        Q_strncpyz(ichatdata[avail].filename, chatfile, sizeof(ichatdata[avail].filename));
        ichatdata[avail].inuse = 1;
    }
    return BLERR_NOERROR;
}

int BotExpandChatMessage(char *outmessage, char *message, unsigned long mcontext,
                         bot_matchvariable_t *variables, unsigned long vcontext, int reply)
{
    int num, len, i, expansion;
    char *outputbuf, *ptr, *msgptr;
    char temp[MAX_MESSAGE_SIZE];

    expansion = 0;
    msgptr = message;
    outputbuf = outmessage;
    len = 0;
    while (*msgptr) {
        if (*msgptr == ESCAPE_CHAR) {
            msgptr++;
            switch (*msgptr) {
            case 'v': {
                msgptr++;
                num = 0;
                while (*msgptr && *msgptr != ESCAPE_CHAR) {
                    num = num * 10 + (*msgptr++) - '0';
                }
                if (*msgptr) msgptr++;
                if (num > MAX_MATCHVARIABLES) {
                    BotImport_Print(PRT_ERROR, "BotConstructChat: message %s variable %d out of range\n", message, num);
                    return 0;
                }
                ptr = variables[num].ptr;
                if (ptr) {
                    for (i = 0; i < variables[num].length; i++) {
                        temp[i] = ptr[i];
                    }
                    temp[i] = 0;
                    if (reply) {
                        BotReplaceReplySynonyms(temp, vcontext);
                    } else {
                        BotReplaceSynonyms(temp, vcontext);
                    }
                    if (len + strlen(temp) >= MAX_MESSAGE_SIZE) {
                        BotImport_Print(PRT_ERROR, "BotConstructChat: message %s too long\n", message);
                        return 0;
                    }
                    strcpy(&outputbuf[len], temp);
                    len += strlen(temp);
                }
                break;
            }
            case 'r': {
                msgptr++;
                for (i = 0; (*msgptr && *msgptr != ESCAPE_CHAR); i++) {
                    temp[i] = *msgptr++;
                }
                temp[i] = '\0';
                if (*msgptr) msgptr++;
                ptr = RandomString(temp);
                if (!ptr) {
                    BotImport_Print(PRT_ERROR, "BotConstructChat: unknown random string %s\n", temp);
                    return 0;
                }
                if (len + strlen(ptr) >= MAX_MESSAGE_SIZE) {
                    BotImport_Print(PRT_ERROR, "BotConstructChat: message \"%s\" too long\n", message);
                    return 0;
                }
                strcpy(&outputbuf[len], ptr);
                len += strlen(ptr);
                expansion = 1;
                break;
            }
            default: {
                BotImport_Print(PRT_FATAL, "BotConstructChat: message \"%s\" invalid escape char\n", message);
                break;
            }
            }
        } else {
            outputbuf[len++] = *msgptr++;
            if (len >= MAX_MESSAGE_SIZE) {
                BotImport_Print(PRT_ERROR, "BotConstructChat: message \"%s\" too long\n", message);
                break;
            }
        }
    }
    outputbuf[len] = '\0';
    BotReplaceWeightedSynonyms(outputbuf, mcontext);
    return expansion;
}

void BotConstructChatMessage(bot_chatstate_t *chatstate, char *message, unsigned long mcontext,
                             bot_matchvariable_t *variables, unsigned long vcontext, int reply)
{
    int i;
    char srcmessage[MAX_MESSAGE_SIZE];

    strcpy(srcmessage, message);
    for (i = 0; i < 10; i++) {
        if (!BotExpandChatMessage(chatstate->chatmessage, srcmessage, mcontext, variables, vcontext, reply)) {
            break;
        }
        strcpy(srcmessage, chatstate->chatmessage);
    }
    if (i >= 10) {
        BotImport_Print(PRT_WARNING, "too many expansions in chat message\n");
        BotImport_Print(PRT_WARNING, "%s\n", chatstate->chatmessage);
    }
}

char *BotChooseInitialChatMessage(bot_chatstate_t *cs, char *type)
{
    int n, numchatmessages;
    float besttime;
    bot_chattype_t *t;
    bot_chatmessage_t *m, *bestchatmessage;
    bot_chat_t *chat;

    chat = cs->chat;
    for (t = chat->types; t; t = t->next) {
        if (!Q_stricmp(t->name, type)) {
            numchatmessages = 0;
            for (m = t->firstchatmessage; m; m = m->next) {
                if (m->time > AAS_Time()) continue;
                numchatmessages++;
            }
            if (numchatmessages <= 0) {
                besttime = 0;
                bestchatmessage = 0;
                for (m = t->firstchatmessage; m; m = m->next) {
                    if (!besttime || m->time < besttime) {
                        bestchatmessage = m;
                        besttime = m->time;
                    }
                }
                if (bestchatmessage) return bestchatmessage->chatmessage;
            } else {
                n = random() * numchatmessages;
                for (m = t->firstchatmessage; m; m = m->next) {
                    if (m->time > AAS_Time()) continue;
                    if (--n < 0) {
                        m->time = AAS_Time() + CHATMESSAGE_RECENTTIME;
                        return m->chatmessage;
                    }
                }
            }
            return 0;
        }
    }
    return 0;
}

int BotNumInitialChats(int chatstate, char *type)
{
    bot_chatstate_t *cs;
    bot_chattype_t *t;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return 0;
    for (t = cs->chat->types; t; t = t->next) {
        if (!Q_stricmp(t->name, type)) {
            if (LibVarGetValue("bot_testichat")) {
                BotImport_Print(PRT_MESSAGE, "%s has %d chat lines\n", type, t->numchatmessages);
                BotImport_Print(PRT_MESSAGE, "-------------------\n");
            }
            return t->numchatmessages;
        }
    }
    return 0;
}

void BotInitialChat(int chatstate, char *type, int mcontext, char *var0, char *var1, char *var2,
                    char *var3, char *var4, char *var5, char *var6, char *var7)
{
    char *message;
    bot_matchvariable_t variables[MAX_MATCHVARIABLES];
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return;
    if (!cs->chat) return;
    message = BotChooseInitialChatMessage(cs, type);
    if (!message) {
        return;
    }
    memset(variables, 0, sizeof(variables));
    if (var0) {
        variables[0].ptr = var0;
        variables[0].length = strlen(var0);
    }
    if (var1) {
        variables[1].ptr = var1;
        variables[1].length = strlen(var1);
    }
    if (var2) {
        variables[2].ptr = var2;
        variables[2].length = strlen(var2);
    }
    if (var3) {
        variables[3].ptr = var3;
        variables[3].length = strlen(var3);
    }
    if (var4) {
        variables[4].ptr = var4;
        variables[4].length = strlen(var4);
    }
    if (var5) {
        variables[5].ptr = var5;
        variables[5].length = strlen(var5);
    }
    if (var6) {
        variables[6].ptr = var6;
        variables[6].length = strlen(var6);
    }
    if (var7) {
        variables[7].ptr = var7;
        variables[7].length = strlen(var7);
    }
    BotConstructChatMessage(cs, message, mcontext, variables, 0, 0);
}

void BotPrintReplyChatKeys(bot_replychat_t *replychat)
{
    bot_replychatkey_t *key;
    bot_matchpiece_t *mp;

    BotImport_Print(PRT_MESSAGE, "[");
    for (key = replychat->keys; key; key = key->next) {
        if (key->flags & RCKFL_AND) BotImport_Print(PRT_MESSAGE, "&");
        else if (key->flags & RCKFL_NOT) BotImport_Print(PRT_MESSAGE, "!");
        if (key->flags & RCKFL_NAME) BotImport_Print(PRT_MESSAGE, "name");
        else if (key->flags & RCKFL_GENDERFEMALE) BotImport_Print(PRT_MESSAGE, "female");
        else if (key->flags & RCKFL_GENDERMALE) BotImport_Print(PRT_MESSAGE, "male");
        else if (key->flags & RCKFL_GENDERLESS) BotImport_Print(PRT_MESSAGE, "it");
        else if (key->flags & RCKFL_VARIABLES) {
            BotImport_Print(PRT_MESSAGE, "(");
            for (mp = key->match; mp; mp = mp->next) {
                if (mp->type == MT_STRING) BotImport_Print(PRT_MESSAGE, "\"%s\"", mp->firststring->string);
                else BotImport_Print(PRT_MESSAGE, "%d", mp->variable);
                if (mp->next) BotImport_Print(PRT_MESSAGE, ", ");
            }
            BotImport_Print(PRT_MESSAGE, ")");
        } else if (key->flags & RCKFL_STRING) {
            BotImport_Print(PRT_MESSAGE, "\"%s\"", key->string);
        }
        if (key->next) BotImport_Print(PRT_MESSAGE, ", ");
        else BotImport_Print(PRT_MESSAGE, "] = %1.0f\n", replychat->priority);
    }
    BotImport_Print(PRT_MESSAGE, "{\n");
}

int BotReplyChat(int chatstate, char *message, int mcontext, int vcontext, char *var0, char *var1,
                 char *var2, char *var3, char *var4, char *var5, char *var6, char *var7)
{
    bot_chatstate_t *cs;
    bot_replychat_t *rchat, *bestrchat;
    bot_replychatkey_t *key;
    bot_chatmessage_t *m, *bestchatmessage;
    bot_match_t match, bestmatch;
    int bestpriority, num, found, res, numchatmessages;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return 0;
    memset(&match, 0, sizeof(bot_match_t));
    strcpy(match.string, message);
    bestpriority = -1;
    bestchatmessage = (void *)0;
    bestrchat = (void *)0;
    for (rchat = replychats; rchat; rchat = rchat->next) {
        found = 0;
        for (key = rchat->keys; key; key = key->next) {
            res = 0;
            if (key->flags & RCKFL_NAME) res = (StringContains(message, cs->name, 0) != -1);
            else if (key->flags & RCKFL_BOTNAMES) res = (StringContains(key->string, cs->name, 0) != -1);
            else if (key->flags & RCKFL_GENDERFEMALE) res = (cs->gender == CHAT_GENDERFEMALE);
            else if (key->flags & RCKFL_GENDERMALE) res = (cs->gender == CHAT_GENDERMALE);
            else if (key->flags & RCKFL_GENDERLESS) res = (cs->gender == CHAT_GENDERLESS);
            else if (key->flags & RCKFL_VARIABLES) res = StringsMatch(key->match, &match);
            else if (key->flags & RCKFL_STRING) res = (StringContainsWord(message, key->string, 0) != 0);
            if (key->flags & RCKFL_AND) {
                if (!res) {
                    found = 0;
                    break;
                }
            } else if (key->flags & RCKFL_NOT) {
                if (res) {
                    found = 0;
                    break;
                }
            } else if (res) {
                found = 1;
            }
        }
        if (found) {
            if (rchat->priority > bestpriority) {
                numchatmessages = 0;
                for (m = rchat->firstchatmessage; m; m = m->next) {
                    if (m->time > AAS_Time()) continue;
                    numchatmessages++;
                }
                num = random() * numchatmessages;
                for (m = rchat->firstchatmessage; m; m = m->next) {
                    if (--num < 0) break;
                    if (m->time > AAS_Time()) continue;
                }
                if (m) {
                    fn_8c055d78(&bestmatch, &match, sizeof(bot_match_t));
                    bestchatmessage = m;
                    bestrchat = rchat;
                    bestpriority = rchat->priority;
                }
            }
        }
    }
    if (bestchatmessage) {
        if (var0) {
            bestmatch.variables[0].ptr = var0;
            bestmatch.variables[0].length = strlen(var0);
        }
        if (var1) {
            bestmatch.variables[1].ptr = var1;
            bestmatch.variables[1].length = strlen(var1);
        }
        if (var2) {
            bestmatch.variables[2].ptr = var2;
            bestmatch.variables[2].length = strlen(var2);
        }
        if (var3) {
            bestmatch.variables[3].ptr = var3;
            bestmatch.variables[3].length = strlen(var3);
        }
        if (var4) {
            bestmatch.variables[4].ptr = var4;
            bestmatch.variables[4].length = strlen(var4);
        }
        if (var5) {
            bestmatch.variables[5].ptr = var5;
            bestmatch.variables[5].length = strlen(var5);
        }
        if (var6) {
            bestmatch.variables[6].ptr = var6;
            bestmatch.variables[6].length = strlen(var6);
        }
        if (var7) {
            bestmatch.variables[7].ptr = var7;
            bestmatch.variables[7].length = strlen(var7);
        }
        if (LibVarGetValue("bot_testrchat")) {
            for (m = bestrchat->firstchatmessage; m; m = m->next) {
                BotConstructChatMessage(cs, m->chatmessage, mcontext, bestmatch.variables, vcontext, 1);
                BotRemoveTildes(cs->chatmessage);
                BotImport_Print(PRT_MESSAGE, "%s\n", cs->chatmessage);
            }
        } else {
            bestchatmessage->time = AAS_Time() + CHATMESSAGE_RECENTTIME;
            BotConstructChatMessage(cs, bestchatmessage->chatmessage, mcontext, bestmatch.variables, vcontext, 1);
        }
        return 1;
    }
    return 0;
}

int BotChatLength(int chatstate)
{
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return 0;
    return strlen(cs->chatmessage);
}

void EA_Say(int client, char *str);
void EA_SayTeam(int client, char *str);
char *LibVarString(char *var_name, char *value);

void BotEnterChat(int chatstate, int client, int sendto)
{
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return;
    if (strlen(cs->chatmessage)) {
        BotRemoveTildes(cs->chatmessage);
        if (LibVarGetValue("bot_testichat")) {
            BotImport_Print(PRT_MESSAGE, "%s\n", cs->chatmessage);
        } else if (sendto == CHAT_TEAM) {
            EA_SayTeam(client, cs->chatmessage);
        } else {
            EA_Say(client, cs->chatmessage);
        }
        strcpy(cs->chatmessage, "");
    }
}

void BotGetChatMessage(int chatstate, char *buf, int size)
{
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return;
    BotRemoveTildes(cs->chatmessage);
    strncpy(buf, cs->chatmessage, size - 1);
    buf[size - 1] = '\0';
    strcpy(cs->chatmessage, "");
}

void BotSetChatGender(int chatstate, int gender)
{
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return;
    switch (gender) {
    case CHAT_GENDERFEMALE: cs->gender = CHAT_GENDERFEMALE; break;
    case CHAT_GENDERMALE: cs->gender = CHAT_GENDERMALE; break;
    default: cs->gender = CHAT_GENDERLESS; break;
    }
}

void BotSetChatName(int chatstate, char *name)
{
    bot_chatstate_t *cs;

    cs = BotChatStateFromHandle(chatstate);
    if (!cs) return;
    memset(cs->name, 0, sizeof(cs->name));
    strncpy(cs->name, name, sizeof(cs->name));
    cs->name[sizeof(cs->name) - 1] = '\0';
}

void BotResetChatAI(void)
{
    bot_replychat_t *rchat;
    bot_chatmessage_t *m;

    for (rchat = replychats; rchat; rchat = rchat->next) {
        for (m = rchat->firstchatmessage; m; m = m->next) {
            m->time = 0;
        }
    }
}

int BotAllocChatState(void)
{
    int i;

    for (i = 1; i <= MAX_CLIENTS; i++) {
        if (!botchatstates[i]) {
            botchatstates[i] = GetClearedMemory(sizeof(bot_chatstate_t));
            return i;
        }
    }
    return 0;
}

void BotFreeChatState(int handle)
{
    bot_consolemessage_t m;
    int h;

    if (handle <= 0 || handle > MAX_CLIENTS) {
        BotImport_Print(PRT_FATAL, "chat state handle %d out of range\n", handle);
        return;
    }
    if (!botchatstates[handle]) {
        BotImport_Print(PRT_FATAL, "invalid chat state %d\n", handle);
        return;
    }
    if (LibVarGetValue("bot_reloadcharacters")) {
        BotFreeChatFile(handle);
    }
    for (h = BotNextConsoleMessage(handle, &m); h; h = BotNextConsoleMessage(handle, &m)) {
        BotRemoveConsoleMessage(handle, h);
    }
    FreeMemory(botchatstates[handle]);
    botchatstates[handle] = (void *)0;
}

int BotSetupChatAI(void)
{
    char *file;

    file = LibVarString("synfile", "syn.c");
    synonyms = BotLoadSynonyms(file);
    file = LibVarString("matchfile", "match.c");
    matchtemplates = BotLoadMatchTemplates(file);
    InitConsoleMessageHeap();
    return 0;
}

void BotShutdownChatAI(void)
{
    int i;

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (botchatstates[i]) BotFreeChatState(i);
    }
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (ichatdata[i].inuse) {
            FreeMemory(ichatdata[i].chat);
            ichatdata[i].inuse = 0;
        }
    }
    if (consolemessageheap) FreeMemory(consolemessageheap);
    consolemessageheap = (void *)0;
    if (matchtemplates) BotFreeMatchTemplates(matchtemplates);
    matchtemplates = (void *)0;
    if (randomstrings) FreeMemory(randomstrings);
    randomstrings = (void *)0;
    if (synonyms) FreeMemory(synonyms);
    synonyms = (void *)0;
    if (replychats) BotFreeReplyChat(replychats);
    replychats = (void *)0;
}
