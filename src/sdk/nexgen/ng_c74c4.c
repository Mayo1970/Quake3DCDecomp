typedef struct {
    void *(*alloc)(int size);
    void (*free)(void *p);
} NGmemfns;

typedef struct {
    int id;
    void *buf;
} NGbufdesc;

extern void *(*signupAlloc)(int size);
extern void (*signupFree)(void *p);
extern void *signupReply;
extern void *signupErrorText;
extern void *signupSerialRecvBuf;
extern void *signupSerialSendBuf;
extern void *signupSocketTable;
extern void *signupTcpTable;
extern void *signupSysCfgWork;
extern NGbufdesc signupStackConfig[];
extern int signupStackMem;
extern int signupError;
extern void *signupIface;
const char signupIfaceName[] = "pppModem";
extern int ngInit(NGbufdesc *tab);
extern void *ngIfGetPtr(char *name);

int Signup_Init(NGmemfns *mf)
{
    NGbufdesc *d;
    int err;

    signupAlloc = mf->alloc;
    signupFree = mf->free;
    signupReply = signupAlloc(0x800);
    signupErrorText = signupAlloc(0x100);
    signupSerialRecvBuf = signupAlloc(0x800);
    signupSerialSendBuf = signupAlloc(0x800);
    signupSocketTable = signupAlloc(0x4a0);
    signupTcpTable = signupAlloc(0x6a0);
    signupSysCfgWork = signupAlloc(0x4000);
    d = signupStackConfig;
    if (d->id != 0xffff) {
        do {
            switch (d->id) {
            case 0xfe06:
                d->buf = signupSocketTable;
                break;
            case 0x421:
                d->buf = signupTcpTable;
                break;
            case 16:
                d->buf = signupSerialRecvBuf;
                break;
            case 18:
                d->buf = signupSerialSendBuf;
                break;
            }
            d++;
        } while (d->id != 0xffff);
    }
    signupStackMem = 0;
    err = signupError = ngInit(signupStackConfig);
    if (err)
        return err;
    signupIface = ngIfGetPtr((char *)signupIfaceName);
    if (!signupIface)
        return -10010;
    return 0;
}
