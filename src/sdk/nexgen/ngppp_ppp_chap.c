/* NexGen PPP CHAP: challenge, response, checks and timers. */
typedef struct NGbuf NGbuf;
typedef struct NGppp NGppp;

struct NGbuf {
    NGbuf *prev;
    NGbuf *next;
    NGbuf *chain;
    NGppp *unit;
    int flags;
    unsigned char *data;
    int len;
};

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct {
    int code;
    unsigned char *name;
    int namelen;
    char *secret;
    int secretlen;
} NGchapauth;

struct NGppp {
    int pad0[21];
    void (*output)(NGppp *u, NGbuf *m, int a);
    int pad88[19];
    int state;
    int flags;
    int pad172[13];
    int timeout;
    int pad228;
    int resptime;
    int chapflags;
    char *name;
    char *secret;
    int pad248;
    int chaltimer;
    int chaltries;
    int rechaltime;
    int resptimer;
    int resptries;
    unsigned char digest[16];
    int pad288;
    unsigned char id;
    unsigned char chal_len;
    unsigned char pad294[2];
    unsigned char challenge[16];
    unsigned long seed;
    int pad316[3];
    int hisopts;
    int pad332[5];
    int myopts;
    int pad356[20];
    int (*auth)(NGppp *u, NGchapauth *ai);
};

typedef struct {
    unsigned char code;
    unsigned char id;
    unsigned short len;
    unsigned char vlen;
} NGchaphdr;

typedef struct {
    unsigned char code;
    unsigned char id;
    unsigned short len;
    unsigned char msg[4];
} NGcphdr;

typedef struct {
    int st[22];
} NGmd5;

extern NGbufq ngBuf_freeq;
extern int ngBufDataOffset;
char *nexgenChapWelcomeMsg = "Welcome!";
char *nexgenChapFailMsg = "Sorry auth. failed!";
extern int ngOSIntrCtl(int level);
extern unsigned long ngRandom(unsigned long *seed);
extern unsigned short ngBSwap16(unsigned short x);
extern void ngMD5Init(NGmd5 *ctx);
extern void ngMD5Update(NGmd5 *ctx, void *p, unsigned int n);
extern void ngMD5Final(unsigned char *digest, NGmd5 *ctx);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memset(void *p, int c, unsigned long n);
extern int memcmp(const void *a, const void *b, unsigned long n);
extern unsigned long strlen(const char *s);

#define NG_BUFALLOC(m) { \
    int s; \
    s = ngOSIntrCtl(0x1001); \
    m = ngBuf_freeq.head; \
    if (m) { \
        ngBuf_freeq.head = m->next; \
        if (ngBuf_freeq.head) \
            ngBuf_freeq.head->prev = 0; \
        else \
            ngBuf_freeq.tail = 0; \
        m->prev = 0; \
        m->next = 0; \
        ngBuf_freeq.count--; \
    } \
    ngOSIntrCtl(s); \
    if (m) { \
        m->flags = 0; \
        m->unit = 0; \
        m->chain = 0; \
    } \
}

#define NG_BUFFREE(m) { \
    int s; \
    s = ngOSIntrCtl(0x1001); \
    m->next = 0; \
    m->prev = ngBuf_freeq.tail; \
    if (ngBuf_freeq.tail) { \
        ngBuf_freeq.tail->next = m; \
        ngBuf_freeq.tail = m; \
    } else { \
        ngBuf_freeq.head = m; \
        ngBuf_freeq.tail = m; \
    } \
    ngBuf_freeq.count++; \
    ngOSIntrCtl(s); \
}

void ngChapClose(NGppp *u);
void ngChapUp(NGppp *u, int bits);
void NG_ChapSendChallenge(NGppp *u);
void NG_ChapNewChallenge(NGppp *u);
void NG_ChapSendResponse(NGppp *u, NGbuf *m);
void NG_ChapRecvChallenge(NGbuf *m);
void NG_ChapRecvResponse(NGbuf *m);
void NG_ChapOutput(NGbuf *m);

void ngChapInit(NGppp *u)
{
    if ((u->hisopts & 8) && u->auth) {
        NG_ChapNewChallenge(u);
        NG_ChapSendChallenge(u);
    }
    u->chapflags |= 1;
}

void ngChapClose(NGppp *u)
{
    u->resptries = 0;
    u->chaltries = 0;
    u->resptimer = 0;
    u->chaltimer = 0;
    u->chapflags = 0;
    u->flags |= 8;
}

void ngChapUp(NGppp *u, int bits)
{
    int a;
    int b;
    b = 0; a = 0; u->chapflags |= bits;if (u->hisopts & 8) { if (u->chapflags & 4) a = 1; } else { a = 1; }
    if (u->myopts & 8) { if (u->chapflags & 2) b = 1; } else { b = 1; }
        if (b && a && u->state != 4) u->flags |= 4;
}

void ngChapInput(NGbuf *m)
{
    NGppp *u;
    unsigned char *p;

    u = m->unit;
    p = m->data;
    if (!(u->chapflags & 1)) {
        NG_BUFFREE(m)
        return;
    } {
        switch (*p) {
        case 1:
            NG_ChapRecvChallenge(m);
            break;
        case 2:
            NG_ChapRecvResponse(m);
            break;
        case 4:
            ngChapClose(u);
            NG_BUFFREE(m)
            break;
        case 3:
            u->resptimer = 0;
            NG_BUFFREE(m)
            ngChapUp(u, 2);
            break;
        }
    }
}

void NG_ChapSendChallenge(NGppp *u)
{
    NGbuf *m;
    unsigned char *p;
    unsigned char *q;
    int len;
    int nlen;

    NG_BUFALLOC(m)
    if (!m) {
        return;
    }
    len = 5;
    m->unit = u;
    m->data = (unsigned char *)m + ngBufDataOffset;
    p = m->data;
    p[0] = 1;
    p[1] = u->id;
    p[4] = u->chal_len;
    len += u->chal_len;
    memcpy(p + 5, u->challenge, u->chal_len);
    q = p + len;
    nlen = strlen(u->name);
    len += nlen;
    memcpy(q, u->name, nlen);
    *(unsigned short *)(p + 2) = ngBSwap16(len);
    m->len += len;
    u->chaltimer = u->resptime;
    NG_ChapOutput(m);
}

void NG_ChapNewChallenge(NGppp *u)
{
    int i;

    u->chal_len = ngRandom(&u->seed) % 20;
    u->id++;
    for (i = 0; i < u->chal_len; i++) {
        u->challenge[i] = ngRandom(&u->seed);
    }
    u->chaltries = u->timeout;
}

void NG_ChapSendResponse(NGppp *u, NGbuf *m)
{
    unsigned char *p;
    unsigned char *q;
    int len;

    if (!m) {
        NG_BUFALLOC(m)
        if (!m) {
            return;
        }
        m->data = (unsigned char *)m + ngBufDataOffset;
    }
    m->unit = u;
    p = m->data;
    p[0] = 2;
    p[4] = 16;
    memcpy(p + 5, u->digest, 16);
    q = p + 21;
    len = strlen(u->name);
    memcpy(q, u->name, len);
    len += 21;
    m->len = len;
    *(unsigned short *)(p + 2) = ngBSwap16(len);
    u->resptimer = u->resptime;
    NG_ChapOutput(m);
}

void NG_ChapRecvChallenge(NGbuf *m)
{
    NGppp *u;
    unsigned char *p;
    NGmd5 ctx;

    u = m->unit;
    p = m->data;
    ngMD5Init(&ctx);
    ngMD5Update(&ctx, p + 1, 1);
    ngMD5Update(&ctx, u->secret, strlen(u->secret));
    ngMD5Update(&ctx, p + 5, p[4]);
    ngMD5Final(u->digest, &ctx);
    u->resptries = u->timeout;
    u->resptimer = u->resptime;
    NG_ChapSendResponse(u, m);
}

void NG_ChapRecvResponse(NGbuf *m)
{
    NGppp *u;
    unsigned char *p;
    NGcphdr *q;
    int err;
    int len;
    NGmd5 ctx;
    unsigned char digest[16];
    NGchapauth ai;
    int s;

    u = m->unit;
    p = m->data;
    err = -1;
    if (p[1] != u->id) {
        NG_BUFFREE(m)
        return;
    }
    memset(&ai, 0, 20);
    ai.code = 1;
    ai.name = p + ((NGchaphdr *)p)->vlen + 5;
    ai.namelen = ngBSwap16(((NGchaphdr *)p)->len) - ((NGchaphdr *)p)->vlen - 5;
    if (u->auth) {
        err = u->auth(u, &ai);
    }
    if (!ai.name || !ai.secret || !ai.namelen || !ai.secretlen || err) {
        NG_BUFFREE(m)
        ngChapClose(u);
        return;
    }
    ngMD5Init(&ctx);
    ngMD5Update(&ctx, &u->id, 1);
    ngMD5Update(&ctx, ai.secret, ai.secretlen);
    ngMD5Update(&ctx, u->challenge, u->chal_len);
    ngMD5Final(digest, &ctx);
    q = (NGcphdr *)m->data;
    q->id = u->id;
    len = 4;
    if (memcmp(p + 5, digest, 16) == 0) {
        s = strlen(nexgenChapWelcomeMsg);
        q->code = 3;
        memcpy(q->msg, nexgenChapWelcomeMsg, s);
        u->chaltimer = u->rechaltime;
        NG_ChapNewChallenge(u);
        ngChapUp(u, 4);
    } else {
        s = strlen(nexgenChapFailMsg);
        q->code = 4;
        memcpy(q->msg, nexgenChapFailMsg, s);
        ngChapClose(u);
    }
    len += s;
    q->len = ngBSwap16(len);
    NG_ChapOutput(m);
}

void ngChapTimer(NGppp *u)
{
    if (u->chaltimer) {
        u->chaltimer--;
        if (u->chaltimer == 0) {
            u->chaltries--;
            if (u->chaltries) {
                NG_ChapSendChallenge(u);
            } else {
                ngChapClose(u);
            }
        }
    }
    if (u->resptimer) {
        u->resptimer--;
        if (u->resptimer == 0) {
            u->resptries--;
            if (u->resptries) {
                NG_ChapSendResponse(u, 0);
            } else {
                ngChapClose(u);
            }
        }
    }
}

void NG_ChapOutput(NGbuf *m)
{
    NGppp *u;

    u = m->unit;
    m->flags |= 16;
    m->data -= 2;
    m->len += 2;
    *(unsigned short *)m->data = 0x23c2;
    u->output(u, m, 0);
}
