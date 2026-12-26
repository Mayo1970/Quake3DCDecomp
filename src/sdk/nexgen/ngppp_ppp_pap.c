/* NexGen PPP password authentication (PAP). */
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
    unsigned char code;
    unsigned char id;
    unsigned short len;
} NGcphdr;

typedef struct {
    int peer;
    char *name;
    int namelen;
    char *passwd;
    int passwdlen;
} NGauth;

struct NGppp {
    int pad0[21];
    int (*output)(NGppp *u, NGbuf *m, int a);
    int pad88[19];
    int phase;
    int flags;
    int pad172[13];
    unsigned char retries;
    char pad225[7];
    unsigned char timeout;
    char pad233[3];
    int authflags;
    char *name;
    char *passwd;
    unsigned char timer;
    unsigned char tries;
    unsigned char id;
    char pad251;
    int pad252[19];
    int gotopts;
    int pad332[5];
    int hisopts;
    int pad356[20];
    int (*checkauth)(NGppp *u, NGauth *a);
};

extern NGbufq ngBuf_freeq;
extern int ngBufDataOffset;
char *g_8c117ef4 = "Welcome!";
char *g_8c117ef8 = "Sorry auth. failed!";
extern int ngOSIntrCtl(int level);
extern unsigned short ngBSwap16(unsigned short x);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memset(void *dst, int c, unsigned long n);
extern unsigned long strlen(const char *s);
extern int memcmp(const void *a, const void *b, unsigned long n);

#define NG_BUFALLOC(m) { \
    int s_; \
    s_ = ngOSIntrCtl(0x1001); \
    (m) = ngBuf_freeq.head; \
    if (m) { \
        ngBuf_freeq.head = (m)->next; \
        if (ngBuf_freeq.head) { \
            ngBuf_freeq.head->prev = 0; \
        } else { \
            ngBuf_freeq.tail = 0; \
        } \
        (m)->prev = 0; \
        (m)->next = 0; \
        ngBuf_freeq.count--; \
    } \
    ngOSIntrCtl(s_); \
    if (m) { \
        (m)->flags = 0; \
        (m)->unit = 0; \
        (m)->chain = 0; \
    } \
}

#define NG_BUFPUT(m) { \
    int s_; \
    s_ = ngOSIntrCtl(0x1001); \
    (m)->next = 0; \
    (m)->prev = ngBuf_freeq.tail; \
    if (ngBuf_freeq.tail) { \
        ngBuf_freeq.tail->next = (m); \
        ngBuf_freeq.tail = (m); \
    } else { \
        ngBuf_freeq.head = (m); \
        ngBuf_freeq.tail = (m); \
    } \
    ngBuf_freeq.count++; \
    ngOSIntrCtl(s_); \
}

void fn_8c0d55f6(NGppp *u);
void fn_8c0d5610(NGppp *u, int flag);
void fn_8c0d56ec(NGppp *u);
void fn_8c0d57d2(NGppp *u);
void fn_8c0d5808(NGppp *u, NGbuf *m);
void fn_8c0d5966(NGppp *u, NGbuf *m);

void ngPapInit(NGppp *u)
{
    if (u->hisopts & 8) {
        fn_8c0d57d2(u);
        fn_8c0d56ec(u);
    }
    u->authflags |= 1;
}

void fn_8c0d55f6(NGppp *u)
{
    u->tries = 0;
    u->timer = 0;
    u->authflags = 0;
    u->flags |= 8;
}

void fn_8c0d5610(NGppp *u, int flag)
{
    int peer;
    int self;

    self = 0;
    peer = 0;
    u->authflags |= flag;
    if (u->gotopts & 8) {
        if (u->authflags & 4) {
            peer = 1;
        }
    } else {
        peer = 1;
    }
    if (!(u->hisopts & 8) || (u->authflags & 2)) {
        self = 1;
    }
    if (self && peer && u->phase != 4) {
        u->flags |= 4;
    }
}

void ngPapInput(NGppp *u, NGbuf *m)
{
    NGcphdr *hdr;

    hdr = (NGcphdr *)m->data;
    if (u->authflags & 1) {
        switch (hdr->code) {
        case 1:
            fn_8c0d5808(u, m);
            return;
        case 2:
            u->timer = 0;
            fn_8c0d5610(u, 2);
            break;
        case 3:
            fn_8c0d55f6(u);
            break;
        }
    }
    NG_BUFPUT(m)
}

void fn_8c0d56ec(NGppp *u)
{
    NGbuf *m;
    NGcphdr *hdr;
    unsigned char *cp;
    int len;
    int n;

    NG_BUFALLOC(m)
    if (!m) {
        return;
    }
    m->data = (unsigned char *)m + ngBufDataOffset;
    hdr = (NGcphdr *)m->data;
    len = 4;
    hdr->code = 1;
    cp = (unsigned char *)hdr + 4;
    hdr->id = u->id;
    n = strlen(u->name);
    len += n + 1;
    *cp++ = n;
    memcpy(cp, u->name, n);
    cp += n;
    n = strlen(u->passwd);
    len += n + 1;
    *cp++ = n;
    memcpy(cp, u->passwd, n);
    hdr->len = ngBSwap16(len);
    m->len = len;
    u->timer = u->timeout;
    fn_8c0d5966(u, m);
}

void fn_8c0d57d2(NGppp *u)
{
    u->id++;
    u->tries = u->retries;
}

void fn_8c0d5808(NGppp *u, NGbuf *m)
{
    NGauth auth;
    NGauth copy;
    NGcphdr *req;
    NGcphdr *hdr;
    unsigned char *cp;
    char *msg;
    int code;
    int len;
    int n;
    int err;

    req = (NGcphdr *)m->data;
    cp = (unsigned char *)req + 4;
    memset(&auth, 0, sizeof(auth));
    auth.peer = 0;
    auth.namelen = *cp++;
    auth.name = (char *)cp;
    cp += auth.namelen;
    auth.passwdlen = *cp++;
    auth.passwd = (char *)cp;
    cp[auth.passwdlen] = 0;
    memcpy(&copy, &auth, sizeof(auth));
    auth.name[auth.namelen] = 0;
    auth.passwd[auth.passwdlen] = 0;
    if (u->checkauth) {
        err = u->checkauth(u, &auth);
    } else {
        err = 0;
    }
    if (!err && auth.name && !memcmp(auth.name, copy.name, copy.namelen) &&
    auth.passwd && !memcmp(auth.passwd, copy.passwd, copy.passwdlen)) {
        msg = g_8c117ef4;
        fn_8c0d5610(u, 4);
        code = 2;
    } else {
        msg = g_8c117ef8;
        u->flags |= 8;
        code = 3;
    }
    len = 4;
    hdr = (NGcphdr *)m->data;
    hdr->id = req->id;
    cp = (unsigned char *)hdr + 4;
    hdr->code = code;
    n = strlen(msg);
    len += n + 1;
    *cp++ = n;
    memcpy(cp, msg, n);
    hdr->len = ngBSwap16(len);
    m->len = len;
    fn_8c0d5966(u, m);
}

void ngPapTimer(NGppp *u)
{
    if (u->timer) {
        u->timer--;
        if (!u->timer) {
            u->tries--;
            if (u->tries) {
                fn_8c0d56ec(u);
            } else {
                fn_8c0d55f6(u);
            }
        }
    }
}

void fn_8c0d5966(NGppp *u, NGbuf *m)
{
    m->flags |= 16;
    m->data -= 2;
    m->len += 2;
    *(unsigned short *)m->data = 0x23c0;
    u->output(u, m, 0);
}
