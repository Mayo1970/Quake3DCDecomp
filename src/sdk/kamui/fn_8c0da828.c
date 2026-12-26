/* Kamui2 kmdk (0xca828, 208 bytes, size): the KAMUI-Darkness device list and its version strings.
   The dead blocks set SHC's register choice. */
typedef unsigned long KMDWORD;

typedef struct KmdkNode KmdkNode;
typedef int (*KmdkCallback)(KmdkNode *n);

struct KmdkNode {
    void *owner;
    KmdkNode *next;
    KMDWORD id;
    KmdkCallback attach;
    KMDWORD pad16;
    KmdkCallback update;
};

typedef struct {
    void *pad0;
    char *copyright;
    char *version;
} KmdkInfo;

typedef struct KmdkList KmdkList;

struct KmdkList {
    KmdkInfo *info;
    KmdkNode *head;
    int (*walk)(KmdkList *l);
    KMDWORD pad12;
    int (*update)(KmdkList *l);
    int (*add)(KmdkList *l, KmdkNode *n, KMDWORD id);
};

int fn_8c0da828(KmdkList *l)
{
    KmdkNode *p;

    p = l->head;
    while (p != 0) {
        if (0) { p += 1; }
        if (p->attach != 0) {
        }
        p = p->next;
    }
    return 0;
}

int fn_8c0da83a(KmdkList *l)
{
    KmdkNode *p;

    p = l->head;
    while (p != 0) {
        if (0) { p += 1; }
        if (p->update != 0) {
            p->update(p);
        }
        p = p->next;
    }
    return 0;
}

int fn_8c0da85c(KmdkList *l, KmdkNode *n, KMDWORD id)
{
    KmdkNode *p;
    int found;

    p = l->head;
    found = 0;
    while (p != 0) {
        if (p == n && p != 0 && p->id == id) {
            found = 1;
        }
        p = p->next;
    }
    return found;
}

int fn_8c0da87e(KmdkList *l, KmdkNode *n, KMDWORD id)
{
    int ret;
    KmdkNode *next;

    if (fn_8c0da85c(l, n, id) == 0) {
        n->owner = l;
        next = l->head;
        l->head = n;
        n->next = next;
        n->id = id;
        if (n->attach != 0) {
            n->attach(n);
        }
        ret = 0;
    } else {
        ret = 0xeeee;
    }
    return ret;
}

int fn_8c0da8c0(KmdkList *l, KmdkInfo *info)
{
    l->info = info;
    if (0) { l->walk = fn_8c0da828; }
    l->walk = fn_8c0da828;
    l->update = fn_8c0da83a;
    l->head = 0;
    l->add = fn_8c0da87e;
    info->copyright = "KAMUI-Darkness Copyright (C) NEC Corporation 1999 \nkmdk Ver 1,5,1,1 Build:Sep 26 2000 22:04:39\n";
    info->version = "1,5,1,1";
    return 0;
}
