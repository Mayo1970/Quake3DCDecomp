typedef struct NGifnet {
    struct NGifnet *next;
    int pad[19];
    int (*if_close)(struct NGifnet *);
} NGifnet;
typedef struct NGdev {
    struct NGdev *next;
    int pad[17];
    int (*dev_close)(struct NGdev *);
} NGdev;
typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
} NGbuf;
typedef struct NGbufq {
    NGbuf *head;
    NGbuf *tail;
    int count;
    int max;
} NGbufq;

extern NGifnet *ngIfList;
extern NGdev *ngDevioData;
extern NGbufq ngBuf_freeq;
extern void *ngBuf_pool;
extern void (*ngBuf_free_f)(void *);
extern void (*ngBuf_free_buf_f)(NGbuf *);
void ngOSExit(int);

void ngExit(int code)
{
    NGifnet *netp;
    NGdev *devp;
    NGbuf *bufp;

    for (netp = ngIfList; netp; netp = netp->next) {
        netp->if_close(netp);
    }
    for (devp = ngDevioData; devp; devp = devp->next) {
        devp->dev_close(devp);
    }
    if (ngBuf_freeq.max && ngBuf_free_f) {
        ngBuf_free_f(ngBuf_pool);
    } else if (ngBuf_freeq.max && ngBuf_free_buf_f) {
        for (;;) {
            bufp = ngBuf_freeq.head;
            if (bufp) {
                ngBuf_freeq.head = bufp->next;
                if (ngBuf_freeq.head) {
                    ngBuf_freeq.head->prev = 0;
                } else {
                    ngBuf_freeq.tail = 0;
                }
                bufp->prev = 0;
                bufp->next = 0;
                ngBuf_freeq.count--;
            }
            if (!bufp) {
                break;
            }
            ngBuf_free_buf_f(bufp);
        }
    }
    ngOSExit(code);
}
