/* ui_gameinfo.c; the 1.17 single player score/award helpers. On DC a score is a place from 1 to 4, and arenas
   are static. */
#define MAX_INFO_VALUE 1024

char *va(char *format, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
int sprintf(char *s, const char *format, ...);
char *Info_ValueForKey(const char *s, const char *key);
void Info_SetValueForKey(char *s, const char *key, const char *value);
int atoi(const char *s);
void Cvar_VariableStringBuffer(const char *var_name, char *buffer, int bufsize);
int Cvar_VariableIntegerValue(const char *var_name);
void Cvar_Set(const char *var_name, const char *value);
void Cvar_Reset(const char *var_name);

void UI_GetBestScore(int level, int *score, int *skill)
{
    int n;
    int skillScore;
    int bestScore;
    int bestScoreSkill;
    char arenaKey[16];
    char scores[MAX_INFO_VALUE];

    bestScore = 0;
    bestScoreSkill = 0;

    for (n = 1; n <= 5; n++) {
        Cvar_VariableStringBuffer(va("g_spScores%i", n), scores, MAX_INFO_VALUE);

        Com_sprintf(arenaKey, sizeof(arenaKey), "l%i", level);
        skillScore = atoi(Info_ValueForKey(scores, arenaKey));

        if (skillScore < 1 || skillScore > 4) {
            continue;
        }

        if (!bestScore || skillScore <= bestScore) {
            bestScore = skillScore;
            bestScoreSkill = n;
        }
    }

    *score = bestScore;
    *skill = bestScoreSkill;
}

void UI_SetBestScore(int level, int score)
{
    int skill;
    int oldScore;
    char arenaKey[16];
    char scores[MAX_INFO_VALUE];

    if (score < 1 || score > 4) {
        return;
    }

    skill = Cvar_VariableIntegerValue("g_spSkill");
    if (skill < 1 || skill > 5) {
        return;
    }

    Cvar_VariableStringBuffer(va("g_spScores%i", skill), scores, MAX_INFO_VALUE);

    Com_sprintf(arenaKey, sizeof(arenaKey), "l%i", level);
    oldScore = atoi(Info_ValueForKey(scores, arenaKey));
    if (oldScore && oldScore <= score) {
        return;
    }

    Info_SetValueForKey(scores, arenaKey, va("%i", score));
    Cvar_Set(va("g_spScores%i", skill), scores);
}

/* DC only: the tier (1 to 5) of the highest-numbered level won with first place at a skill, or 1 if there is none. */
int UI_GetHighestTier(int skill)
{
    int last;
    char scores[MAX_INFO_VALUE];
    char key[8];
    int i;
    int score;

    Cvar_VariableStringBuffer(va("g_spScores%i", skill), scores, MAX_INFO_VALUE);

    last = 0;
    for (i = 0; i < 20; i++) {
        sprintf(key, "l%d", i);
        score = atoi(Info_ValueForKey(scores, key));
        if (score == 1) {
            last = i;
        }
    }
    return last / 4 + 1;
}

void UI_LogAwardData(int award, int data)
{
    char key[16];
    char awardData[MAX_INFO_VALUE];
    int oldValue;

    if (data == 0) {
        return;
    }

    Cvar_VariableStringBuffer("g_spAwards", awardData, sizeof(awardData));

    Com_sprintf(key, sizeof(key), "a%i", award);
    oldValue = atoi(Info_ValueForKey(awardData, key));

    Info_SetValueForKey(awardData, key, va("%i", oldValue + data));
    Cvar_Set("g_spAwards", awardData);
}

int UI_GetAwardLevel(int award)
{
    char key[16];
    char awardData[MAX_INFO_VALUE];

    Cvar_VariableStringBuffer("g_spAwards", awardData, sizeof(awardData));

    Com_sprintf(key, sizeof(key), "a%i", award);
    return atoi(Info_ValueForKey(awardData, key));
}

void UI_NewGame(void)
{
    Cvar_Reset("g_spSkill");
    Cvar_Reset("g_spScores1");
    Cvar_Reset("g_spScores2");
    Cvar_Reset("g_spScores3");
    Cvar_Reset("g_spScores4");
    Cvar_Reset("g_spScores5");
    Cvar_Reset("g_spAwards");
}

char *ui_medalNames[] = {"ACCURACY", "IMPRESSIVE", "EXCELLENT", "GAUNTLET", "FRAGS", "PERFECT"};
