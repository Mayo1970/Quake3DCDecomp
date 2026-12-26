/* NexGen PPP Van Jacobson TCP/IP header compression.
   The dead if (0) block in ngPppVJUncompressTcp is inferred; it makes SHC assign registers in the order the match needs. */
/* char bit-fields are a compiler extension; the host build needs it marked. */
#ifdef __GNUC__
#define NIBBLE __extension__ unsigned char
#else
#define NIBBLE unsigned char
#endif

struct ip {
    NIBBLE ip_v:4, ip_hl:4;
    unsigned char ip_tos;
    unsigned short ip_len;
    unsigned short ip_id;
    unsigned short ip_off;
    unsigned char ip_ttl;
    unsigned char ip_p;
    unsigned short ip_sum;
    unsigned long ip_src;
    unsigned long ip_dst;
};

struct tcphdr {
    unsigned short th_sport;
    unsigned short th_dport;
    unsigned long th_seq;
    unsigned long th_ack;
    NIBBLE th_off:4, th_x2:4;
    unsigned char th_flags;
    unsigned short th_win;
    unsigned short th_sum;
    unsigned short th_urp;
};

struct cstate {
    struct cstate *cs_next;
    unsigned short cs_hlen;
    unsigned char cs_id;
    unsigned char cs_filler;
    union {
        char csu_hdr[128];
        struct ip csu_ip;
    } slcs_u;
};
#define cs_ip slcs_u.csu_ip
#define cs_hdr slcs_u.csu_hdr

struct slcompress {
    unsigned char last_recv;
    unsigned char last_xmit;
    unsigned short flags;
    struct cstate *last_cs;
    struct cstate *tstate;
    unsigned char nslots;
    unsigned char maxslot;
    unsigned char compress_cid;
    unsigned char pad;
    int mtu;
};

typedef struct {
    char pad[12];
    struct PPPCtx *ifp;
    char pad2[4];
    unsigned char *data;
    int len;
} NGbuf;

typedef struct PPPCtx {
    char pad0[100];
    int mtu;
    char pad1[296];
    unsigned long flags;
    char pad2[4];
    struct slcompress vj;
} PPPCtx;

void *memset(void *, int, unsigned long);
void *memcpy(void *, const void *, unsigned long);
int memcmp(const void *, const void *, unsigned long);
unsigned short ngBSwap16(unsigned short);
unsigned long ngBSwap32(unsigned long);
#define ntohs ngBSwap16
#define ntohl ngBSwap32

#define TYPE_IP 0x21
#define TYPE_UNCOMPRESSED_TCP 0x2f
#define TYPE_COMPRESSED_TCP 0x2d

#define NEW_C 0x40
#define NEW_I 0x20
#define NEW_S 0x08
#define NEW_A 0x04
#define NEW_W 0x02
#define NEW_U 0x01
#define SPECIAL_I (NEW_S | NEW_W | NEW_U)
#define SPECIAL_D (NEW_S | NEW_A | NEW_W | NEW_U)
#define SPECIALS_MASK (NEW_S | NEW_A | NEW_W | NEW_U)
#define TCP_PUSH_BIT 0x10
#define SLF_TOSS 1

#define TH_FIN 0x01
#define TH_SYN 0x02
#define TH_RST 0x04
#define TH_PUSH 0x08
#define TH_ACK 0x10
#define TH_URG 0x20

#define ENCODE(n) { \
    if ((unsigned short)(n) >= 256) { \
        *cp++ = 0; \
        cp[1] = (n); \
        cp[0] = (n) >> 8; \
        cp += 2; \
    } else { \
        *cp++ = (n); \
    } \
}
#define ENCODEZ(n) { \
    if ((unsigned short)(n) >= 256 || (unsigned short)(n) == 0) { \
        *cp++ = 0; \
        cp[1] = (n); \
        cp[0] = (n) >> 8; \
        cp += 2; \
    } else { \
        *cp++ = (n); \
    } \
}

void ngPppVJReset(PPPCtx *pp)
{
    struct slcompress *comp;

    comp = &pp->vj;
    comp->maxslot = comp->nslots / 2 - 1;
    comp->compress_cid = 1;
    comp->last_recv = 0xff;
    comp->last_xmit = 0xff;
    comp->flags = 0;
    comp->last_cs = 0;
    comp->mtu = pp->mtu;
    if (comp->tstate && comp->nslots)
        memset(comp->tstate, 0, comp->nslots * sizeof(struct cstate));
}

void ngPppVJInit(PPPCtx *pp)
{
    struct slcompress *comp;
    int i, n;

    comp = &pp->vj;
    n = comp->maxslot;
    if (n == 0 || !(pp->flags & 4))
        return;
    for (i = n; i > 0; i--) {
        comp->tstate[i].cs_id = i;
        comp->tstate[i].cs_next = &comp->tstate[i - 1];
    }
    comp->tstate[0].cs_next = &comp->tstate[n];
    comp->tstate[0].cs_id = 0;
    comp->last_cs = comp->tstate;
    comp->mtu = pp->mtu;
}

int ngPppVJCompressTcp(NGbuf *m, struct slcompress *comp)
{
    struct ip *ip;
    struct tcphdr *th;
    unsigned int hlen;
    struct cstate *cs;
    struct tcphdr *oth;
    unsigned int deltaS, deltaA;
    unsigned int changes;
    unsigned char new_seq[16];
    unsigned char *cp;
    ip = (struct ip *)m->data;
    cp = new_seq;
    changes = 0;
    if ((ip->ip_off & 0xff3f) || m->len < 40)
        return TYPE_IP;
    hlen = ip->ip_hl;
    th = (struct tcphdr *)&((int *)m->data)[hlen];
    if ((th->th_flags & (TH_SYN | TH_FIN | TH_RST | TH_ACK)) != TH_ACK)
        return TYPE_IP;
    cs = comp->last_cs->cs_next;
    if (ip->ip_src != cs->cs_ip.ip_src ||
    ip->ip_dst != cs->cs_ip.ip_dst ||
    *(int *)th != *(int *)(cs->cs_hdr + (cs->cs_ip.ip_hl << 2))) {
        struct cstate *lcs;
        struct cstate *lastcs = comp->last_cs;
        do {
            lcs = cs;
            cs = cs->cs_next;
            if (ip->ip_src == cs->cs_ip.ip_src &&
            ip->ip_dst == cs->cs_ip.ip_dst &&
            *(int *)th == *(int *)&cs->cs_hdr[cs->cs_ip.ip_hl << 2])
            goto found;
        } while (cs != lastcs);
        comp->last_cs = lcs;
        hlen += th->th_off;
        hlen <<= 2;
        goto uncompressed;
    found:
        if (lastcs == cs) {
            comp->last_cs = lcs;
        } else {
            lcs->cs_next = cs->cs_next;
            cs->cs_next = lastcs->cs_next;
            lastcs->cs_next = cs;
        }
    }
    oth = (struct tcphdr *)((hlen << 2) + (char *)&cs->cs_ip);
    deltaS = hlen;
    deltaA = th->th_off;
    hlen += deltaA;
    hlen <<= 2;
    if (((unsigned short *)ip)[0] != ((unsigned short *)&cs->cs_ip)[0] ||
    ((unsigned short *)ip)[3] != ((unsigned short *)&cs->cs_ip)[3] ||
    ((unsigned short *)ip)[4] != ((unsigned short *)&cs->cs_ip)[4] ||
    deltaA != oth->th_off ||
    (deltaS > 5 && memcmp(ip + 1, &cs->cs_ip + 1, (deltaS - 5) << 2)) ||
    (th->th_off > 5 && memcmp(th + 1, oth + 1, (th->th_off - 5) << 2)))
    goto uncompressed;
    if (th->th_flags & TH_URG) {
        deltaS = ntohs(th->th_urp);
        ENCODEZ(deltaS);
        changes |= NEW_U;
    } else if (th->th_urp != oth->th_urp)
        goto uncompressed;
    if ((deltaS = (unsigned short)(ntohs(th->th_win) - ntohs(oth->th_win)))) {
        ENCODE(deltaS);
        changes |= NEW_W;
    }
    if ((deltaA = ntohl(th->th_ack) - ntohl(oth->th_ack))) {
        if (deltaA > 0xffff)
            goto uncompressed;
        ENCODE(deltaA);
        changes |= NEW_A;
    }
    if ((deltaS = ntohl(th->th_seq) - ntohl(oth->th_seq))) {
        if (deltaS > 0xffff)
            goto uncompressed;
        ENCODE(deltaS);
        changes |= NEW_S;
    }
    switch (changes) {
    case 0:
        if (ip->ip_len != cs->cs_ip.ip_len && ntohs(cs->cs_ip.ip_len) == hlen)
            break;
    case SPECIAL_I:
    case SPECIAL_D:
        goto uncompressed;
    case NEW_S | NEW_A:
        if (deltaS == deltaA && deltaS == ntohs(cs->cs_ip.ip_len) - hlen) {
            changes = SPECIAL_I;
            cp = new_seq;
        }
        break;
    case NEW_S:
        if (deltaS == ntohs(cs->cs_ip.ip_len) - hlen) {
            changes = SPECIAL_D;
            cp = new_seq;
        }
        break;
    }
    deltaS = ntohs(ip->ip_id) - ntohs(cs->cs_ip.ip_id);
    if (deltaS != 1) {
        ENCODEZ(deltaS);
        changes |= NEW_I;
    }
    if (th->th_flags & TH_PUSH)
        changes |= TCP_PUSH_BIT;
    deltaA = ntohs(th->th_sum);
    memcpy(&cs->cs_ip, ip, hlen);
    deltaS = cp - new_seq;
    cp = (unsigned char *)ip;
    if (comp->compress_cid == 0 || comp->last_xmit != cs->cs_id) {
        comp->last_xmit = cs->cs_id;
        hlen -= deltaS + 4;
        cp += hlen;
        *cp++ = changes | NEW_C;
        *cp++ = cs->cs_id;
    } else {
        hlen -= deltaS + 3;
        cp += hlen;
        *cp++ = changes;
    }
    m->len -= hlen;
    m->data += hlen;
    *cp++ = deltaA >> 8;
    *cp++ = deltaA;
    memcpy(cp, new_seq, deltaS);
    return TYPE_COMPRESSED_TCP;
uncompressed:
    memcpy(&cs->cs_ip, ip, hlen);
    comp->last_xmit = ip->ip_p = cs->cs_id;
    return TYPE_UNCOMPRESSED_TCP;
}

#define DECODEL(f) { \
    if (*cp == 0) { \
        (f) = ntohl(ntohl(f) + ((cp[1] << 8) | cp[2])); \
        cp += 3; \
    } else { \
        (f) = ntohl(ntohl(f) + *cp); cp++; \
    } \
}
#define DECODES(f) { \
    if (*cp == 0) { \
        (f) = ntohs(ntohs(f) + ((cp[1] << 8) | cp[2])); \
        cp += 3; \
    } else { \
        (f) = ntohs(ntohs(f) + (unsigned long)*cp++); \
    } \
}
#define DECODEU(f) { \
    if (*cp == 0) { \
        (f) = ntohs((cp[1] << 8) | cp[2]); \
        cp += 3; \
    } else { \
        (f) = ntohs((unsigned long)*cp++); \
    } \
}

void *memmove(void *, const void *, unsigned long);

NGbuf *ngPppVJUncompressTcp(NGbuf *m, struct slcompress *comp, unsigned short type)
{
    unsigned char *cp;
    unsigned char *buf;
    int hlen, len, half;
    unsigned int changes;
    struct tcphdr *th;
    struct cstate *cs;
    struct ip *ip;
    PPPCtx *pp;
    pp = m->ifp;
    buf = m->data;
    half = comp->nslots / 2;
    len = m->len;
    switch (type) {
    case TYPE_IP:
        return m;
    case TYPE_UNCOMPRESSED_TCP:
        ip = (struct ip *)buf;
        if (ip->ip_p >= half)
            goto bad;
        comp->last_recv = ip->ip_p;
        cs = &comp->tstate[comp->last_recv + half];
        comp->flags &= ~SLF_TOSS;
        comp->mtu = pp->mtu;
        ip->ip_p = 6;
        hlen = ip->ip_hl;
        hlen += ((struct tcphdr *)&((int *)ip)[hlen])->th_off;
        hlen <<= 2;
        memcpy(&cs->cs_ip, ip, hlen);
        cs->cs_ip.ip_sum = 0;
        cs->cs_hlen = hlen;
        return m;
    case TYPE_COMPRESSED_TCP:
        break;
    default:
        goto bad;
    }
    cp = buf;
    changes = *cp++;
    if (changes & NEW_C) {
        if (*cp >= half)
            goto bad;
        comp->flags &= ~SLF_TOSS;
        comp->mtu = pp->mtu;
        comp->last_recv = *cp++;
    } else {
        if (comp->flags & SLF_TOSS)
            return 0;
        if (comp->mtu != pp->mtu) {
            comp->mtu = pp->mtu;
            goto bad;
        }
    }
    if (0) {
        memcpy(buf, &cs->cs_ip, cs->cs_hlen);
    }
    cs = &comp->tstate[half + comp->last_recv];
    hlen = cs->cs_ip.ip_hl << 2;
    th = (struct tcphdr *)&((unsigned char *)&cs->cs_ip)[hlen];
    th->th_sum = ntohs((*cp << 8) | cp[1]);
    cp += 2;
    if (changes & TCP_PUSH_BIT)
        th->th_flags |= TH_PUSH;
    else
        th->th_flags &= ~TH_PUSH;
    switch (changes & SPECIALS_MASK) {
    case SPECIAL_I: {
            unsigned int i = ntohs(cs->cs_ip.ip_len) - cs->cs_hlen;
            th->th_ack = ntohl(ntohl(th->th_ack) + i);
            th->th_seq = ntohl(ntohl(th->th_seq) + i);
            break;
        }
    case SPECIAL_D:
        th->th_seq = ntohl(ntohl(th->th_seq) + ntohs(cs->cs_ip.ip_len) - cs->cs_hlen);
        break;
    default:
        if (changes & NEW_U) {
            DECODEU(th->th_urp)
        } else
        th->th_flags &= ~TH_URG;
        if (changes & NEW_W)
            DECODES(th->th_win)
            if (changes & NEW_A)
                DECODEL(th->th_ack)
                if (changes & NEW_S)
                    DECODEL(th->th_seq)
                    break;
    }
    if (changes & NEW_I) {
        DECODES(cs->cs_ip.ip_id)
    } else
    cs->cs_ip.ip_id = ntohs(ntohs(cs->cs_ip.ip_id) + 1);
    len -= cp - buf;
    if (len < 0)
        goto bad;
    memmove(buf + cs->cs_hlen, cp, len);
    len += cs->cs_hlen;
    cs->cs_ip.ip_len = ntohs(len);
    memcpy(buf, &cs->cs_ip, cs->cs_hlen);
    {
        unsigned short *q = (unsigned short *)buf;
        for (changes = 0; hlen > 0; hlen -= 2)
            changes += *q++;
        changes = (changes & 0xffff) + (changes >> 16);
        changes = (changes & 0xffff) + (changes >> 16);
        ((struct ip *)buf)->ip_sum = ~changes;
    }
    m->data = buf;
    m->len = len;
    return m;
bad:
    comp->flags |= SLF_TOSS;
    return 0;
}
