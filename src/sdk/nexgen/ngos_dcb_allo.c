typedef struct NGdevcb {
    struct NGdevcb *prev;
    struct NGdevcb *next;
    int pad;
    int unused;
    int dcb_flags;
    int dcb_sleep;
    int dcb_vmin;
    int dcb_vtimeo;
    int dcb_upcall_func;
    int dcb_upcall_data;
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
    cb->dcb_flags = 0;
    cb->dcb_sleep = 0;
    cb->dcb_vmin = 1;
    cb->dcb_vtimeo = 0;
    cb->dcb_upcall_func = 0;
    cb->dcb_upcall_data = 0;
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
