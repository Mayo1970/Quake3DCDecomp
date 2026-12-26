typedef struct NGifnet {
    struct NGifnet *next;
    const char *name;
} NGifnet;
extern NGifnet *ngIfList;
#define strcmp _builtin_strcmp
int strcmp(const char *, const char *);
NGifnet *ngIfGetPtr(const char *name)
{
    NGifnet *netp;
    for (netp = ngIfList; netp; netp = netp->next) {
        if (netp->name && strcmp(name, netp->name) == 0) {
            break;
        }
    }
    return netp;
}
