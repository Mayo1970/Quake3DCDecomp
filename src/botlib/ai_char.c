/* be_ai_char.c; the DC build keeps integer skills and 16 clients. */
#define MAX_CLIENTS 16
#define strcmp _builtin_strcmp
#define strcpy _builtin_strcpy
#define MAX_CHARACTERISTICS 80
#define CT_INTEGER 1
#define CT_FLOAT 2
#define CT_STRING 3
#define DEFAULT_CHARACTER "bots/default_c.c"
#define PRT_MESSAGE 1
#define PRT_WARNING 2
#define PRT_ERROR 3
#define PRT_FATAL 4
#define TT_STRING 1
#define TT_NUMBER 3
#define TT_INTEGER 0x1000
#define TT_FLOAT 0x800

typedef union { char *string; int integer; float _float; } cvalue;
typedef struct { char type; cvalue value; } bot_characteristic_t;
typedef struct {
    char filename[64];
    int skill;
    bot_characteristic_t c[1];
} bot_character_t;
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

void BotImport_Print(int type, char *fmt, ...);
void FreeMemory(void *ptr);
void *GetClearedMemory(unsigned long size);
void *GetMemory(unsigned long size);
float LibVarGetValue(char *var_name);
source_t *LoadSourceFile(const char *filename);
void FreeSource(source_t *source);
int PC_ReadToken(source_t *source, token_t *token);
int PC_ExpectTokenType(source_t *source, int type, int subtype, token_t *token);
int PC_ExpectTokenString(source_t *source, char *string);
int PC_ExpectAnyToken(source_t *source, token_t *token);
void SourceError(source_t *source, char *str, ...);
void StripDoubleQuotes(char *string);
unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
int strcmp(const char *a, const char *b);
char *strncpy(char *d, const char *s, unsigned long n);

extern bot_character_t *botcharacters[MAX_CLIENTS + 1];

bot_character_t *BotCharacterFromHandle(int handle)
{
    if (handle <= 0 || handle > MAX_CLIENTS) {
        BotImport_Print(PRT_FATAL, "character handle %d out of range\n", handle);
        return 0;
    }
    if (!botcharacters[handle]) {
        BotImport_Print(PRT_FATAL, "invalid character %d\n", handle);
        return 0;
    }
    return botcharacters[handle];
}

void BotDumpCharacter(bot_character_t *ch)
{
    (void)ch;
}

void BotFreeCharacterStrings(bot_character_t *ch)
{
    int i;

    for (i = 0; i < MAX_CHARACTERISTICS; i++) {
        if (ch->c[i].type == CT_STRING) {
            FreeMemory(ch->c[i].value.string);
        }
    }
}

void BotFreeCharacter2(int handle)
{
    if (handle <= 0 || handle > MAX_CLIENTS) {
        BotImport_Print(PRT_FATAL, "character handle %d out of range\n", handle);
        return;
    }
    if (!botcharacters[handle]) {
        BotImport_Print(PRT_FATAL, "invalid character %d\n", handle);
        return;
    }
    BotFreeCharacterStrings(botcharacters[handle]);
    FreeMemory(botcharacters[handle]);
    botcharacters[handle] = 0;
}

void BotFreeCharacter(int handle)
{
    if (!LibVarGetValue("bot_reloadcharacters")) return;
    BotFreeCharacter2(handle);
}

void BotDefaultCharacteristics(bot_character_t *ch, bot_character_t *defaultch)
{
    int i;

    for (i = 0; i < MAX_CHARACTERISTICS; i++) {
        if (ch->c[i].type) continue;
        if (defaultch->c[i].type == CT_FLOAT) {
            ch->c[i].type = CT_FLOAT;
            ch->c[i].value._float = defaultch->c[i].value._float;
        } else if (defaultch->c[i].type == CT_INTEGER) {
            ch->c[i].type = CT_INTEGER;
            ch->c[i].value.integer = defaultch->c[i].value.integer;
        } else if (defaultch->c[i].type == CT_STRING) {
            ch->c[i].type = CT_STRING;
            ch->c[i].value.string = (char *)GetMemory(strlen(defaultch->c[i].value.string) + 1);
            strcpy(ch->c[i].value.string, defaultch->c[i].value.string);
        }
    }
}

bot_character_t *BotLoadCharacterFromFile(char *charfile, int skill)
{
    int indent, index, foundcharacter;
    bot_character_t *ch;
    source_t *source;
    token_t token;

    foundcharacter = 0;
    source = LoadSourceFile(charfile);
    if (!source) {
        BotImport_Print(PRT_ERROR, "counldn't load %s\n", charfile);
        return 0;
    }
    ch = (bot_character_t *)GetClearedMemory(sizeof(bot_character_t) + MAX_CHARACTERISTICS * sizeof(bot_characteristic_t));
    strcpy(ch->filename, charfile);
    while (PC_ReadToken(source, &token)) {
        if (!strcmp(token.string, "skill")) {
            if (!PC_ExpectTokenType(source, TT_NUMBER, 0, &token)) {
                FreeSource(source);
                BotFreeCharacterStrings(ch);
                FreeMemory(ch);
                return 0;
            }
            if (!PC_ExpectTokenString(source, "{")) {
                FreeSource(source);
                BotFreeCharacterStrings(ch);
                FreeMemory(ch);
                return 0;
            }
            if (skill < 0 || (int)token.intvalue == skill) {
                foundcharacter = 1;
                ch->skill = token.intvalue;
                while (PC_ExpectAnyToken(source, &token)) {
                    if (!strcmp(token.string, "}")) break;
                    if (token.type != TT_NUMBER || !(token.subtype & TT_INTEGER)) {
                        SourceError(source, "expected integer index, found %s\n", token.string);
                        FreeSource(source);
                        BotFreeCharacterStrings(ch);
                        FreeMemory(ch);
                        return 0;
                    }
                    index = token.intvalue;
                    if (index < 0 || index > MAX_CHARACTERISTICS) {
                        SourceError(source, "characteristic index out of range [0, %d]\n", MAX_CHARACTERISTICS);
                        FreeSource(source);
                        BotFreeCharacterStrings(ch);
                        FreeMemory(ch);
                        return 0;
                    }
                    if (ch->c[index].type) {
                        SourceError(source, "characteristic %d already initialized\n", index);
                        FreeSource(source);
                        BotFreeCharacterStrings(ch);
                        FreeMemory(ch);
                        return 0;
                    }
                    if (!PC_ExpectAnyToken(source, &token)) {
                        FreeSource(source);
                        BotFreeCharacterStrings(ch);
                        FreeMemory(ch);
                        return 0;
                    }
                    if (token.type == TT_NUMBER) {
                        if (token.subtype & TT_FLOAT) {
                            ch->c[index].value._float = token.floatvalue;
                            ch->c[index].type = CT_FLOAT;
                        } else {
                            ch->c[index].value.integer = token.intvalue;
                            ch->c[index].type = CT_INTEGER;
                        }
                    } else if (token.type == TT_STRING) {
                        StripDoubleQuotes(token.string);
                        ch->c[index].value.string = GetMemory(strlen(token.string) + 1);
                        strcpy(ch->c[index].value.string, token.string);
                        ch->c[index].type = CT_STRING;
                    } else {
                        SourceError(source, "expected integer, float or string, found %s\n", token.string);
                        FreeSource(source);
                        BotFreeCharacterStrings(ch);
                        FreeMemory(ch);
                        return 0;
                    }
                }
                break;
            } else {
                indent = 1;
                while (indent) {
                    if (!PC_ExpectAnyToken(source, &token)) {
                        FreeSource(source);
                        BotFreeCharacterStrings(ch);
                        FreeMemory(ch);
                        return 0;
                    }
                    if (!strcmp(token.string, "{")) indent++;
                    else if (!strcmp(token.string, "}")) indent--;
                }
            }
        } else {
            SourceError(source, "unknown definition %s\n", token.string);
            FreeSource(source);
            BotFreeCharacterStrings(ch);
            FreeMemory(ch);
            return 0;
        }
    }
    FreeSource(source);
    if (!foundcharacter) {
        BotFreeCharacterStrings(ch);
        FreeMemory(ch);
        return 0;
    }
    return ch;
}

int BotFindCachedCharacter(char *charfile, int skill)
{
    int handle;

    for (handle = 1; handle <= MAX_CLIENTS; handle++) {
        if (!botcharacters[handle]) continue;
        if (strcmp(botcharacters[handle]->filename, charfile) == 0 &&
            (skill < 0 || botcharacters[handle]->skill == skill)) {
            return handle;
        }
    }
    return 0;
}

int BotLoadCachedCharacter(char *charfile, int skill, int reload)
{
    int handle, cachedhandle;
    bot_character_t *ch = 0;

    for (handle = 1; handle <= MAX_CLIENTS; handle++) {
        if (!botcharacters[handle]) break;
    }
    if (handle > MAX_CLIENTS) return 0;
    if (!reload) {
        cachedhandle = BotFindCachedCharacter(charfile, skill);
        if (cachedhandle) {
            BotImport_Print(PRT_MESSAGE, "loaded cached skill %d from %s\n", skill, charfile);
            return cachedhandle;
        }
    }
    ch = BotLoadCharacterFromFile(charfile, skill);
    if (ch) {
        botcharacters[handle] = ch;
        BotImport_Print(PRT_MESSAGE, "loaded skill %d from %s\n", skill, charfile);
        return handle;
    }
    BotImport_Print(PRT_WARNING, "couldn't find skill %d in %s\n", skill, charfile);
    if (!reload) {
        cachedhandle = BotFindCachedCharacter(DEFAULT_CHARACTER, skill);
        if (cachedhandle) {
            BotImport_Print(PRT_MESSAGE, "loaded cached default skill %d from %s\n", skill, charfile);
            return cachedhandle;
        }
    }
    ch = BotLoadCharacterFromFile(DEFAULT_CHARACTER, skill);
    if (ch) {
        botcharacters[handle] = ch;
        BotImport_Print(PRT_MESSAGE, "loaded default skill %d from %s\n", skill, charfile);
        return handle;
    }
    if (!reload) {
        cachedhandle = BotFindCachedCharacter(charfile, -1);
        if (cachedhandle) {
            BotImport_Print(PRT_MESSAGE, "loaded cached skill %d from %s\n", botcharacters[cachedhandle]->skill, charfile);
            return cachedhandle;
        }
    }
    ch = BotLoadCharacterFromFile(charfile, -1);
    if (ch) {
        botcharacters[handle] = ch;
        BotImport_Print(PRT_MESSAGE, "loaded skill %d from %s\n", ch->skill, charfile);
        return handle;
    }
    if (!reload) {
        cachedhandle = BotFindCachedCharacter(DEFAULT_CHARACTER, -1);
        if (cachedhandle) {
            BotImport_Print(PRT_MESSAGE, "loaded cached default skill %d from %s\n", botcharacters[cachedhandle]->skill, charfile);
            return cachedhandle;
        }
    }
    ch = BotLoadCharacterFromFile(DEFAULT_CHARACTER, -1);
    if (ch) {
        botcharacters[handle] = ch;
        BotImport_Print(PRT_MESSAGE, "loaded default skill %d from %s\n", ch->skill, charfile);
        return handle;
    }
    BotImport_Print(PRT_WARNING, "couldn't load any skill from %s\n", charfile);
    return 0;
}

int BotLoadCharacterSkill(char *charfile, int skill)
{
    int ch, defaultch;

    defaultch = BotLoadCachedCharacter(DEFAULT_CHARACTER, skill, 0);
    ch = BotLoadCachedCharacter(charfile, skill, LibVarGetValue("bot_reloadcharacters"));
    if (defaultch && ch) {
        BotDefaultCharacteristics(botcharacters[ch], botcharacters[defaultch]);
    }
    return ch;
}

int BotInterpolateCharacters(int handle1, int handle2, int desiredskill)
{
    bot_character_t *ch1, *ch2, *out;
    int i, handle;
    float scale;

    ch1 = BotCharacterFromHandle(handle1);
    ch2 = BotCharacterFromHandle(handle2);
    if (!ch1 || !ch2) return 0;
    for (handle = 1; handle <= MAX_CLIENTS; handle++) {
        if (!botcharacters[handle]) break;
    }
    if (handle > MAX_CLIENTS) return 0;
    out = (bot_character_t *)GetClearedMemory(sizeof(bot_character_t) + MAX_CHARACTERISTICS * sizeof(bot_characteristic_t));
    out->skill = desiredskill;
    strcpy(out->filename, ch1->filename);
    botcharacters[handle] = out;

    scale = (float)(desiredskill - 1) / (ch2->skill - ch1->skill);
    for (i = 0; i < MAX_CHARACTERISTICS; i++) {
        if (ch1->c[i].type == CT_FLOAT && ch2->c[i].type == CT_FLOAT) {
            out->c[i].type = CT_FLOAT;
            out->c[i].value._float = ch1->c[i].value._float +
                (ch2->c[i].value._float - ch1->c[i].value._float) * scale;
        } else if (ch1->c[i].type == CT_INTEGER) {
            out->c[i].type = CT_INTEGER;
            out->c[i].value.integer = ch1->c[i].value.integer;
        } else if (ch1->c[i].type == CT_STRING) {
            out->c[i].type = CT_STRING;
            out->c[i].value.string = (char *)GetMemory(strlen(ch1->c[i].value.string) + 1);
            strcpy(out->c[i].value.string, ch1->c[i].value.string);
        }
    }
    return handle;
}

int BotLoadCharacter(char *charfile, int skill)
{
    int firstskill, secondskill, handle;

    if (skill < 1) skill = 1;
    else if (skill > 5) skill = 5;
    if (skill == 1 || skill == 4 || skill == 5) {
        return BotLoadCharacterSkill(charfile, skill);
    }
    handle = BotFindCachedCharacter(charfile, skill);
    if (handle) {
        BotImport_Print(PRT_MESSAGE, "loaded cached skill %d from %s\n", skill, charfile);
        return handle;
    }
    firstskill = BotLoadCharacterSkill(charfile, 1);
    if (!firstskill) return 0;
    secondskill = BotLoadCharacterSkill(charfile, 4);
    if (!secondskill) return firstskill;
    handle = BotInterpolateCharacters(firstskill, secondskill, skill);
    if (!handle) return 0;
    return handle;
}

int CheckCharacteristicIndex(int character, int index)
{
    bot_character_t *ch;

    ch = BotCharacterFromHandle(character);
    if (!ch) return 0;
    if (index < 0 || index >= MAX_CHARACTERISTICS) {
        BotImport_Print(PRT_ERROR, "characteristic %d does not exist\n", index);
        return 0;
    }
    if (!ch->c[index].type) {
        BotImport_Print(PRT_ERROR, "characteristic %d is not initialized\n", index);
        return 0;
    }
    return 1;
}

float Characteristic_Float(int character, int index)
{
    bot_character_t *ch;

    ch = BotCharacterFromHandle(character);
    if (!ch) return 0;
    if (!CheckCharacteristicIndex(character, index)) return 0;
    if (ch->c[index].type == CT_INTEGER) {
        return (float)ch->c[index].value.integer;
    } else if (ch->c[index].type == CT_FLOAT) {
        return ch->c[index].value._float;
    } else {
        BotImport_Print(PRT_ERROR, "characteristic %d is not a float\n", index);
        return 0;
    }
    return 0;
}

float Characteristic_BFloat(int character, int index, float min, float max)
{
    float value;
    bot_character_t *ch;

    ch = BotCharacterFromHandle(character);
    if (!ch) return 0;
    if (min > max) {
        BotImport_Print(PRT_ERROR, "cannot bound characteristic %d between %f and %f\n", index, min, max);
        return 0;
    }
    value = Characteristic_Float(character, index);
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

int Characteristic_Integer(int character, int index)
{
    bot_character_t *ch;

    ch = BotCharacterFromHandle(character);
    if (!ch) return 0;
    if (!CheckCharacteristicIndex(character, index)) return 0;
    if (ch->c[index].type == CT_INTEGER) {
        return ch->c[index].value.integer;
    } else if (ch->c[index].type == CT_FLOAT) {
        return (int)ch->c[index].value._float;
    } else {
        BotImport_Print(PRT_ERROR, "characteristic %d is not a integer\n", index);
        return 0;
    }
    return 0;
}

int Characteristic_BInteger(int character, int index, int min, int max)
{
    int value;
    bot_character_t *ch;

    ch = BotCharacterFromHandle(character);
    if (!ch) return 0;
    if (min > max) {
        BotImport_Print(PRT_ERROR, "cannot bound characteristic %d between %d and %d\n", index, min, max);
        return 0;
    }
    value = Characteristic_Integer(character, index);
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

void Characteristic_String(int character, int index, char *buf, int size)
{
    bot_character_t *ch;

    ch = BotCharacterFromHandle(character);
    if (!ch) return;
    if (!CheckCharacteristicIndex(character, index)) return;
    if (ch->c[index].type == CT_STRING) {
        strncpy(buf, ch->c[index].value.string, size - 1);
        buf[size - 1] = '\0';
        return;
    } else {
        BotImport_Print(PRT_ERROR, "characteristic %d is not a string\n", index);
        return;
    }
    return;
}

void BotShutdownCharacters(void)
{
    int handle;

    for (handle = 1; handle <= MAX_CLIENTS; handle++) {
        if (botcharacters[handle]) {
            BotFreeCharacter2(handle);
        }
    }
}
