/* be_ai_weight.c */
#define strcmp _builtin_strcmp
#define strcpy _builtin_strcpy
#define MAX_QPATH 64
#define PRT_MESSAGE 1
#define PRT_WARNING 2
#define PRT_ERROR 3
#define TT_STRING 1
#define TT_NUMBER 3
#define TT_INTEGER 0x1000
#define WT_BALANCE 1
#define MAX_WEIGHTS 128
#define MAX_INVENTORYVALUE 999999
#define MAX_WEIGHT_FILES 128
#define random() (1.0f * rand() / 32767)
#define crandom() (2.0f * random() - 1)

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

typedef struct fuzzyseperator_s {
    int index;
    int value;
    int type;
    float weight;
    float minweight;
    float maxweight;
    struct fuzzyseperator_s *child;
    struct fuzzyseperator_s *next;
} fuzzyseperator_t;

typedef struct weight_s {
    char *name;
    struct fuzzyseperator_s *firstseperator;
} weight_t;

typedef struct weightconfig_s {
    int numweights;
    weight_t weights[MAX_WEIGHTS];
    char filename[MAX_QPATH];
} weightconfig_t;

extern weightconfig_t *weightFileList[MAX_WEIGHT_FILES];

void BotImport_Print(int type, char *fmt, ...);
float LibVarGetValue(char *var_name);
int strcmp(const char *a, const char *b);
char *strcpy(char *d, const char *s);
unsigned long strlen(const char *s);
int rand(void);
void Q_strncpyz(char *dest, const char *src, int destsize);
source_t *LoadSourceFile(const char *filename);
void FreeSource(source_t *source);
int PC_ReadToken(source_t *source, token_t *token);
int PC_ExpectAnyToken(source_t *source, token_t *token);
int PC_ExpectTokenType(source_t *source, int type, int subtype, token_t *token);
int PC_ExpectTokenString(source_t *source, char *string);
int PC_CheckTokenString(source_t *source, char *string);
void SourceError(source_t *source, char *str, ...);
void SourceWarning(source_t *source, char *str, ...);
void StripDoubleQuotes(char *string);
void *GetClearedMemory(unsigned long size);
void FreeMemory(void *ptr);

int ReadValue(source_t *source, float *value) {
    token_t token;

    if (!PC_ExpectAnyToken(source, &token)) return 0;
    if (!strcmp(token.string, "-")) {
        SourceWarning(source, "negative value set to zero\n");
        if (!PC_ExpectTokenType(source, TT_NUMBER, 0, &token)) return 0;
    }
    if (token.type != TT_NUMBER) {
        SourceError(source, "invalid return value %s\n", token.string);
        return 0;
    }
    *value = token.floatvalue;
    return 1;
}

int ReadFuzzyWeight(source_t *source, fuzzyseperator_t *fs) {
    if (PC_CheckTokenString(source, "balance")) {
        fs->type = WT_BALANCE;
        if (!PC_ExpectTokenString(source, "(")) return 0;
        if (!ReadValue(source, &fs->weight)) return 0;
        if (!PC_ExpectTokenString(source, ",")) return 0;
        if (!ReadValue(source, &fs->minweight)) return 0;
        if (!PC_ExpectTokenString(source, ",")) return 0;
        if (!ReadValue(source, &fs->maxweight)) return 0;
        if (!PC_ExpectTokenString(source, ")")) return 0;
    } else {
        fs->type = 0;
        if (!ReadValue(source, &fs->weight)) return 0;
        fs->minweight = fs->weight;
        fs->maxweight = fs->weight;
    }
    if (!PC_ExpectTokenString(source, ";")) return 0;
    return 1;
}

void FreeFuzzySeperators_r(fuzzyseperator_t *fs) {
    if (!fs) return;
    if (fs->child) FreeFuzzySeperators_r(fs->child);
    if (fs->next) FreeFuzzySeperators_r(fs->next);
    FreeMemory(fs);
}

void FreeWeightConfig2(weightconfig_t *config) {
    int i;

    for (i = 0; i < config->numweights; i++) {
        FreeFuzzySeperators_r(config->weights[i].firstseperator);
        if (config->weights[i].name) FreeMemory(config->weights[i].name);
    }
    FreeMemory(config);
}

void FreeWeightConfig(weightconfig_t *config) {
    if (!LibVarGetValue("bot_reloadcharacters")) return;
    FreeWeightConfig2(config);
}

fuzzyseperator_t *ReadFuzzySeperators_r(source_t *source) {
    int newindent, index, def, founddefault;
    token_t token;
    fuzzyseperator_t *fs, *lastfs, *firstfs;

    founddefault = 0;
    firstfs = (void *)0;
    lastfs = (void *)0;
    if (!PC_ExpectTokenString(source, "(")) return (void *)0;
    if (!PC_ExpectTokenType(source, TT_NUMBER, TT_INTEGER, &token)) return (void *)0;
    index = token.intvalue;
    if (!PC_ExpectTokenString(source, ")")) return (void *)0;
    if (!PC_ExpectTokenString(source, "{")) return (void *)0;
    if (!PC_ExpectAnyToken(source, &token)) return (void *)0;
    do {
        def = !strcmp(token.string, "default");
        if (def || !strcmp(token.string, "case")) {
            fs = (fuzzyseperator_t *) GetClearedMemory(sizeof(fuzzyseperator_t));
            fs->index = index;
            if (lastfs) lastfs->next = fs;
            else firstfs = fs;
            lastfs = fs;
            if (def) {
                if (founddefault) {
                    SourceError(source, "switch already has a default\n");
                    FreeFuzzySeperators_r(firstfs);
                    return (void *)0;
                }
                fs->value = MAX_INVENTORYVALUE;
                founddefault = 1;
            } else {
                if (!PC_ExpectTokenType(source, TT_NUMBER, TT_INTEGER, &token)) {
                    FreeFuzzySeperators_r(firstfs);
                    return (void *)0;
                }
                fs->value = token.intvalue;
            }
            if (!PC_ExpectTokenString(source, ":") || !PC_ExpectAnyToken(source, &token)) {
                FreeFuzzySeperators_r(firstfs);
                return (void *)0;
            }
            newindent = 0;
            if (!strcmp(token.string, "{")) {
                newindent = 1;
                if (!PC_ExpectAnyToken(source, &token)) {
                    FreeFuzzySeperators_r(firstfs);
                    return (void *)0;
                }
            }
            if (!strcmp(token.string, "return")) {
                if (!ReadFuzzyWeight(source, fs)) {
                    FreeFuzzySeperators_r(firstfs);
                    return (void *)0;
                }
            } else if (!strcmp(token.string, "switch")) {
                fs->child = ReadFuzzySeperators_r(source);
                if (!fs->child) {
                    FreeFuzzySeperators_r(firstfs);
                    return (void *)0;
                }
            } else {
                SourceError(source, "invalid name %s\n", token.string);
                return (void *)0;
            }
            if (newindent) {
                if (!PC_ExpectTokenString(source, "}")) {
                    FreeFuzzySeperators_r(firstfs);
                    return (void *)0;
                }
            }
        } else {
            FreeFuzzySeperators_r(firstfs);
            SourceError(source, "invalid name %s\n", token.string);
            return (void *)0;
        }
        if (!PC_ExpectAnyToken(source, &token)) {
            FreeFuzzySeperators_r(firstfs);
            return (void *)0;
        }
    } while(strcmp(token.string, "}"));

    if (!founddefault) {
        SourceWarning(source, "switch without default\n");
        fs = (fuzzyseperator_t *) GetClearedMemory(sizeof(fuzzyseperator_t));
        fs->index = index;
        fs->value = MAX_INVENTORYVALUE;
        fs->weight = 0;
        fs->next = (void *)0;
        fs->child = (void *)0;
        if (lastfs) lastfs->next = fs;
        else firstfs = fs;
        lastfs = fs;
    }

    return firstfs;
}

weightconfig_t *ReadWeightConfig(char *filename) {
    int newindent, avail = 0, n;
    token_t token;
    source_t *source;
    fuzzyseperator_t *fs;
    weightconfig_t *config = (void *)0;

    if (!LibVarGetValue("bot_reloadcharacters")) {
        avail = -1;
        for( n = 0; n < MAX_WEIGHT_FILES; n++ ) {
            config = weightFileList[n];
            if( !config ) {
                if( avail == -1 ) {
                    avail = n;
                }
                continue;
            }
            if( strcmp( filename, config->filename ) == 0 ) {

                return config;
            }
        }

        if( avail == -1 ) {
            BotImport_Print( PRT_ERROR, "weightFileList was full trying to load %s\n", filename );
            return (void *)0;
        }
    }

    source = LoadSourceFile(filename);
    if (!source) {
        BotImport_Print(PRT_ERROR, "counldn't load %s\n", filename);
        return (void *)0;
    }

    config = (weightconfig_t *) GetClearedMemory(sizeof(weightconfig_t));
    config->numweights = 0;
    Q_strncpyz( config->filename, filename, sizeof(config->filename) );

    while(PC_ReadToken(source, &token)) {
        if (!strcmp(token.string, "weight")) {
            if (config->numweights >= MAX_WEIGHTS) {
                SourceWarning(source, "too many fuzzy weights\n");
                break;
            }
            if (!PC_ExpectTokenType(source, TT_STRING, 0, &token)) {
                FreeWeightConfig(config);
                FreeSource(source);
                return (void *)0;
            }
            StripDoubleQuotes(token.string);
            config->weights[config->numweights].name = (char *) GetClearedMemory(strlen(token.string) + 1);
            strcpy(config->weights[config->numweights].name, token.string);
            if (!PC_ExpectAnyToken(source, &token)) {
                FreeWeightConfig(config);
                FreeSource(source);
                return (void *)0;
            }
            newindent = 0;
            if (!strcmp(token.string, "{")) {
                newindent = 1;
                if (!PC_ExpectAnyToken(source, &token)) {
                    FreeWeightConfig(config);
                    FreeSource(source);
                    return (void *)0;
                }
            }
            if (!strcmp(token.string, "switch")) {
                fs = ReadFuzzySeperators_r(source);
                if (!fs) {
                    FreeWeightConfig(config);
                    FreeSource(source);
                    return (void *)0;
                }
                config->weights[config->numweights].firstseperator = fs;
            } else if (!strcmp(token.string, "return")) {
                fs = (fuzzyseperator_t *) GetClearedMemory(sizeof(fuzzyseperator_t));
                fs->index = 0;
                fs->value = MAX_INVENTORYVALUE;
                fs->next = (void *)0;
                fs->child = (void *)0;
                if (!ReadFuzzyWeight(source, fs)) {
                    FreeMemory(fs);
                    FreeWeightConfig(config);
                    FreeSource(source);
                    return (void *)0;
                }
                config->weights[config->numweights].firstseperator = fs;
            } else {
                SourceError(source, "invalid name %s\n", token.string);
                FreeWeightConfig(config);
                FreeSource(source);
                return (void *)0;
            }
            if (newindent) {
                if (!PC_ExpectTokenString(source, "}")) {
                    FreeWeightConfig(config);
                    FreeSource(source);
                    return (void *)0;
                }
            }
            config->numweights++;
        } else {
            SourceError(source, "invalid name %s\n", token.string);
            FreeWeightConfig(config);
            FreeSource(source);
            return (void *)0;
        }
    }

    FreeSource(source);

    BotImport_Print(PRT_MESSAGE, "loaded %s\n", filename);

    if (!LibVarGetValue("bot_reloadcharacters")) {
        weightFileList[avail] = config;
    }

    return config;
}

int FindFuzzyWeight(weightconfig_t *wc, char *name) {
    int i;

    for (i = 0; i < wc->numweights; i++) {
        if (!strcmp(wc->weights[i].name, name)) {
            return i;
        }
    }
    return -1;
}

float FuzzyWeight_r(int *inventory, fuzzyseperator_t *fs) {
    float scale, w1, w2;

    if (inventory[fs->index] < fs->value) {
        if (fs->child) return FuzzyWeight_r(inventory, fs->child);
        else return fs->weight;
    } else if (fs->next) {
        if (inventory[fs->index] < fs->next->value) {

            if (fs->child) w1 = FuzzyWeight_r(inventory, fs->child);
            else w1 = fs->weight;

            if (fs->next->child) w2 = FuzzyWeight_r(inventory, fs->next->child);
            else w2 = fs->next->weight;

            scale = (inventory[fs->index] - fs->value) / (fs->next->value - fs->value);

            return scale * w1 + (1 - scale) * w2;
        }
        return FuzzyWeight_r(inventory, fs->next);
    }
    return fs->weight;
}

float FuzzyWeightUndecided_r(int *inventory, fuzzyseperator_t *fs) {
    float scale, w1, w2;

    if (inventory[fs->index] < fs->value) {
        if (fs->child) return FuzzyWeightUndecided_r(inventory, fs->child);
        else return fs->minweight + random() * (fs->maxweight - fs->minweight);
    } else if (fs->next) {
        if (inventory[fs->index] < fs->next->value) {

            if (fs->child) w1 = FuzzyWeightUndecided_r(inventory, fs->child);
            else w1 = fs->minweight + random() * (fs->maxweight - fs->minweight);

            if (fs->next->child) w2 = FuzzyWeight_r(inventory, fs->next->child);
            else w2 = fs->next->minweight + random() * (fs->next->maxweight - fs->next->minweight);

            scale = (inventory[fs->index] - fs->value) / (fs->next->value - fs->value);

            return scale * w1 + (1 - scale) * w2;
        }
        return FuzzyWeightUndecided_r(inventory, fs->next);
    }
    return fs->weight;
}

float FuzzyWeight(int *inventory, weightconfig_t *wc, int weightnum) {
    return FuzzyWeight_r(inventory, wc->weights[weightnum].firstseperator);
}

float FuzzyWeightUndecided(int *inventory, weightconfig_t *wc, int weightnum) {
    return FuzzyWeightUndecided_r(inventory, wc->weights[weightnum].firstseperator);
}

void EvolveFuzzySeperator_r(fuzzyseperator_t *fs) {
    if (fs->child) {
        EvolveFuzzySeperator_r(fs->child);
    } else if (fs->type == WT_BALANCE) {

        if (random() < 0.01) fs->weight += crandom() * (fs->maxweight - fs->minweight);
        else fs->weight += crandom() * (fs->maxweight - fs->minweight) * 0.5;

        if (fs->weight < fs->minweight) fs->minweight = fs->weight;
        else if (fs->weight > fs->maxweight) fs->maxweight = fs->weight;
    }
    if (fs->next) EvolveFuzzySeperator_r(fs->next);
}

void EvolveWeightConfig(weightconfig_t *config) {
    int i;

    for (i = 0; i < config->numweights; i++) {
        EvolveFuzzySeperator_r(config->weights[i].firstseperator);
    }
}

void ScaleFuzzySeperator_r(fuzzyseperator_t *fs, float scale) {
    if (fs->child) {
        ScaleFuzzySeperator_r(fs->child, scale);
    } else if (fs->type == WT_BALANCE) {

        fs->weight = (fs->maxweight + fs->minweight) * scale;

        if (fs->weight < fs->minweight) fs->weight = fs->minweight;
        else if (fs->weight > fs->maxweight) fs->weight = fs->maxweight;
    }
    if (fs->next) ScaleFuzzySeperator_r(fs->next, scale);
}

void ScaleWeight(weightconfig_t *config, char *name, float scale) {
    int i;

    if (scale < 0) scale = 0;
    else if (scale > 1) scale = 1;
    for (i = 0; i < config->numweights; i++) {
        if (!strcmp(name, config->weights[i].name)) {
            ScaleFuzzySeperator_r(config->weights[i].firstseperator, scale);
            break;
        }
    }
}

void ScaleFuzzySeperatorBalanceRange_r(fuzzyseperator_t *fs, float scale) {
    if (fs->child) {
        ScaleFuzzySeperatorBalanceRange_r(fs->child, scale);
    } else if (fs->type == WT_BALANCE) {
        float mid = (fs->minweight + fs->maxweight) * 0.5;

        fs->maxweight = mid + (fs->maxweight - mid) * scale;
        fs->minweight = mid + (fs->minweight - mid) * scale;
        if (fs->maxweight < fs->minweight) {
            fs->maxweight = fs->minweight;
        }
    }
    if (fs->next) ScaleFuzzySeperatorBalanceRange_r(fs->next, scale);
}

void ScaleFuzzyBalanceRange(weightconfig_t *config, float scale) {
    int i;

    if (scale < 0) scale = 0;
    else if (scale > 100) scale = 100;
    for (i = 0; i < config->numweights; i++) {
        ScaleFuzzySeperatorBalanceRange_r(config->weights[i].firstseperator, scale);
    }
}

int InterbreedFuzzySeperator_r(fuzzyseperator_t *fs1, fuzzyseperator_t *fs2,
                                fuzzyseperator_t *fsout) {
    if (fs1->child) {
        if (!fs2->child || !fsout->child) {
            BotImport_Print(PRT_ERROR, "cannot interbreed weight configs, unequal child\n");
            return 0;
        }
        if (!InterbreedFuzzySeperator_r(fs2->child, fs2->child, fsout->child)) {
            return 0;
        }
    } else if (fs1->type == WT_BALANCE) {
        if (fs2->type != WT_BALANCE || fsout->type != WT_BALANCE) {
            BotImport_Print(PRT_ERROR, "cannot interbreed weight configs, unequal balance\n");
            return 0;
        }
        fsout->weight = (fs1->weight + fs2->weight) / 2;
        if (fsout->weight > fsout->maxweight) fsout->maxweight = fsout->weight;
        if (fsout->weight > fsout->minweight) fsout->minweight = fsout->weight;
    }
    if (fs1->next) {
        if (!fs2->next || !fsout->next) {
            BotImport_Print(PRT_ERROR, "cannot interbreed weight configs, unequal next\n");
            return 0;
        }
        if (!InterbreedFuzzySeperator_r(fs1->next, fs2->next, fsout->next)) {
            return 0;
        }
    }
    return 1;
}

void InterbreedWeightConfigs(weightconfig_t *config1, weightconfig_t *config2,
                                weightconfig_t *configout) {
    int i;

    if (config1->numweights != config2->numweights ||
        config1->numweights != configout->numweights) {
        BotImport_Print(PRT_ERROR, "cannot interbreed weight configs, unequal numweights\n");
        return;
    }
    for (i = 0; i < config1->numweights; i++) {
        InterbreedFuzzySeperator_r(config1->weights[i].firstseperator,
                                    config2->weights[i].firstseperator,
                                    configout->weights[i].firstseperator);
    }
}

void BotShutdownWeights(void) {
    int i;

    for( i = 0; i < MAX_WEIGHT_FILES; i++ ) {
        if (weightFileList[i]) {
            FreeWeightConfig2(weightFileList[i]);
            weightFileList[i] = (void *)0;
        }
    }
}
