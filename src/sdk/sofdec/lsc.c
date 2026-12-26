/* CRI LSC: empty functions in place of the stream lists, for programs that do not play lists. */
void LSC_Init(void)
{
}

void LSC_Finish(void)
{
}

void LSC_EntryErrFunc(void)
{
}

/* Not null, because the player treats null as a failure. */
void *LSC_Create(void *sj)
{
    (void)sj;
    return (void *)-1;
}

void LSC_Destroy(void *list)
{
    (void)list;
}

void LSC_Stop(void *list)
{
    (void)list;
}

void LSC_ExecServer(void)
{
}
