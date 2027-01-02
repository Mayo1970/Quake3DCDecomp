typedef struct NGpppif {
    char pad0[164];
    int pif_state;
    int pad168;
    int pif_options;
    char pad176[44];
    int pif_termmax;
    int pif_confmax;
    int pif_failmax;
    int pif_restartmax;
    int pad236;
    int pif_auth_user;
    int pif_auth_secret;
    char pad248[12];
    int pif_chap_chperiod;
    char pad264[52];
    int pif_lcp_wopt_flags;
    int pad320;
    union {
        unsigned long addr;
        int mask;
    } pif_lcp_wopt_accm;
    char pad328[28];
    unsigned short pif_lcp_peeropt_mru;
    char pad358[22];
    int pif_init_dns1_addr;
    int pif_init_dns2_addr;
    char pad388[8];
    int pif_ipcp_wopt;
    char pad400[16];
    int pif_ipcp_vj_table;
    unsigned char pif_ipcp_vj_tablemax;
} NGpppif;

int ngPppifInit(NGpppif *pif)
{
    pif->pif_state = 1;
    pif->pif_lcp_wopt_flags = 4;
    pif->pif_lcp_wopt_accm.addr = 0;
    pif->pif_lcp_wopt_accm.mask = -1;
    pif->pif_lcp_peeropt_mru = 1500;
    pif->pif_termmax = 3;
    pif->pif_confmax = 10;
    pif->pif_failmax = 10;
    pif->pif_restartmax = 15;
    pif->pif_options = 0;
    pif->pif_auth_user = 0;
    pif->pif_auth_secret = 0;
    pif->pif_chap_chperiod = 0;
    pif->pif_ipcp_wopt = 0;
    pif->pif_init_dns1_addr = 0;
    pif->pif_init_dns2_addr = 0;
    pif->pif_ipcp_vj_table = 0;
    pif->pif_ipcp_vj_tablemax = 0;
    return 0;
}
