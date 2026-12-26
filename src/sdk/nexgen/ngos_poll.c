typedef struct NGent {
    struct NGent *next;
    int a;
    int b;
} NGent;

NGent *ngPoll_list = 0;

int ngPollAdd(NGent *e, int a, int b)
{
    e->a = a;
    e->b = b;
    e->next = ngPoll_list;
    ngPoll_list = e;
    return 0;
}
