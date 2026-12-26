typedef struct NGdevcb {
    struct NGdevcb *prev;
    struct NGdevcb *next;
    int pad;
    int unused;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
} NGdevcb;

typedef struct NGdevcbq {
    NGdevcb *head;
    NGdevcb *tail;
    int count;
} NGdevcbq;

typedef struct NGdevtab {
    void *list;
    NGdevcbq freeq;
} NGdevtab;

extern NGdevtab ngDevioData;

NGdevcb *ngDevcbAlloc(void)
{
    NGdevcb *cb;

    cb = ngDevioData.freeq.head;
    if (cb) {
        ngDevioData.freeq.head = cb->next;
        if (ngDevioData.freeq.head) {
            ngDevioData.freeq.head->prev = 0;
        } else {
            ngDevioData.freeq.tail = 0;
        }
        cb->prev = 0;
        cb->next = 0;
        ngDevioData.freeq.count--;
    }
    if (!cb) {
        return 0;
    }
    cb->f16 = 0;
    cb->f20 = 0;
    cb->f24 = 1;
    cb->f28 = 0;
    cb->f32 = 0;
    cb->f36 = 0;
    return cb;
}

void ngDevcbFree(NGdevcb *cb)
{
    NGdevtab *q;

    q = &ngDevioData;
    cb->next = 0;
    cb->prev = q->freeq.tail;
    if (q->freeq.tail) {
        q->freeq.tail->next = cb;
        q->freeq.tail = cb;
    } else {
        q->freeq.head = cb;
        q->freeq.tail = cb;
    }
    q->freeq.count++;
}
