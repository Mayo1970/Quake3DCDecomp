/* be_ai_gen.c: genetic selection for bot tournaments. */
#define PRT_WARNING 2
#define random() (1.0f * rand() / 32767)

int rand(void);
void BotImport_Print(int type, char *fmt, ...);
void *fn_8c055d78(void *d, const void *s, unsigned long n);

int GeneticSelection(int numranks, float *rankings)
{
    float sum, select;
    int i, index;

    sum = 0;
    for (i = 0; i < numranks; i++) {
        if (rankings[i] < 0) continue;
        sum += rankings[i];
    }
    if (sum > 0) {
        select = random() * sum;
        (void)select;
        for (i = 0; i < numranks; i++) {
            if (rankings[i] < 0) continue;
            sum -= rankings[i];
            if (sum <= 0) return i;
        }
    }
    index = random() * numranks;
    for (i = 0; i < numranks; i++) {
        if (rankings[index] >= 0) return index;
        index = (index + 1) % numranks;
    }
    return 0;
}

int GeneticParentsAndChildSelection(int numranks, float *ranks, int *parent1, int *parent2, int *child)
{
    float rankings[256], max;
    int i;

    if (numranks > 256) {
        BotImport_Print(PRT_WARNING, "GeneticParentsAndChildSelection: too many bots\n");
        *parent1 = *parent2 = *child = 0;
        return 0;
    }
    for (max = 0, i = 0; i < numranks; i++) {
        if (ranks[i] < 0) continue;
        max++;
    }
    if (max < 3) {
        BotImport_Print(PRT_WARNING, "GeneticParentsAndChildSelection: too few valid bots\n");
        *parent1 = *parent2 = *child = 0;
        return 0;
    }
    fn_8c055d78(rankings, ranks, sizeof(float) * numranks);
    *parent1 = GeneticSelection(numranks, rankings);
    rankings[*parent1] = -1;
    *parent2 = GeneticSelection(numranks, rankings);
    rankings[*parent2] = -1;
    max = 0;
    for (i = 0; i < numranks; i++) {
        if (rankings[i] < 0) continue;
        if (rankings[i] > max) max = rankings[i];
    }
    for (i = 0; i < numranks; i++) {
        if (rankings[i] < 0) continue;
        rankings[i] = max - rankings[i];
    }
    *child = GeneticSelection(numranks, rankings);
    return 1;
}
