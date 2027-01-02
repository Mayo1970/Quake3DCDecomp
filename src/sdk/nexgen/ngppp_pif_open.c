typedef struct NGpppif {
    int pad0[3];
    int flags;
    unsigned long addr;
    unsigned long dstaddr;
    char pad24[140];
    int pif_state;
    int pif_event;
    char pad172[12];
    int pif_ona_state;
    int pif_ona_flags;
    char pad192[56];
    unsigned char pif_pap_reqtimeo;
    char pad249[3];
    int pif_chap_chtimeo;
    char pad256[8];
    int pif_chap_retimeo;
    char pad268[48];
    int pif_lcp_wopt_flags;
    char pad320[44];
    unsigned long pif_init_addr;
    unsigned long pif_init_dstaddr;
    char pad372[24];
    int pif_ipcp_wopt;
} NGpppif;

int ngPppifOpen(NGpppif *pif)
{
    if (pif->flags & 0x40) {
        return -10;
    }
    if (pif->addr == 0) {
        pif->pif_ipcp_wopt |= 0x2000;
    }
    if (pif->dstaddr == 0) {
        pif->pif_ipcp_wopt |= 0x1000;
    }
    pif->pif_init_addr = pif->addr;
    pif->pif_init_dstaddr = pif->dstaddr;
    pif->pif_lcp_wopt_flags |= 0x180;
    pif->pif_state = 1;
    pif->pif_event = 0;
    pif->pif_ona_state = 0;
    pif->pif_ona_flags = 0;
    pif->pif_chap_chtimeo = 0;
    pif->pif_chap_retimeo = 0;
    pif->pif_pap_reqtimeo = 0;
    pif->flags |= 0x40;
    return 0;
}
