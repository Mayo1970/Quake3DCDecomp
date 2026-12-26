/* CRI SFA: counts the users of the audio decoder library. */
typedef long Sint32;

char *sfa_build = "\nSFA Ver.5.88 Build:Jun 23 2000 11:59:29\n";
Sint32 sfa_init_cnt = 0;

void SFA_Init(void)
{
    sfa_init_cnt++;
}

void SFA_Finish(void)
{
    sfa_init_cnt--;
}
