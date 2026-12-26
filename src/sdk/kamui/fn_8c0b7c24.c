/* Kamui2 init object (0xa7c24): five callbacks and the device setup that fills the global at 0x8c527644. */
typedef struct {
    unsigned long mode;
    const char *copyright;
    const char *version;
    char pad0c[0x7d4 - 0x0c];
    char x7d4[0x7f8 - 0x7d4];
    unsigned long x7f8;
    char pad7fc[0x940 - 0x7fc];
    unsigned long x940;
    unsigned long x944;
    unsigned long x948;
    unsigned long x94c;
    unsigned long x950;
    char pad954[0x95c - 0x954];
    char x95c[0x964 - 0x95c];
    char x964[0x970 - 0x964];
    unsigned long x970;
} KmGlobal;

typedef struct {
    unsigned long a0;
    unsigned long a4;
} KmArg;

extern KmGlobal g_8c527644;
extern unsigned long g_8c527fb0;

int fn_8c0cb03c(void);
int fn_8c0c9458(void);
void fn_8c0ca19c(int n, void (*f)(KmArg *), void *arg);
int fn_8c0ca1c4(int n);
void fn_8c0ca014(void (*f)(KmArg *));
int fn_8c0cb154(unsigned long mode);
int fn_8c0caefc(void);
int fn_8c0c96ee(void);
void fn_8c0c7e80(int n, int (*f)(void), void *arg);
int fn_8c0c9328(void);
int kmyEnableInterrupt(void);
int fn_8c0cb45a(void *p);

int fn_8c0b7c24(void)
{
    fn_8c0ca1c4(2);
    return 1;
}

int fn_8c0b7c32(void)
{
    fn_8c0ca1c4(4);
    return 1;
}

void fn_8c0b7c40(KmArg *a)
{
    (void)a;
}

void fn_8c0b7c44(KmArg *a)
{
    a->a4 = 1;
}

void fn_8c0b7c4a(KmArg *a)
{
    a->a4 = g_8c527fb0;
}

int fn_8c0b7c52(unsigned long mode)
{
    KmGlobal *g = &g_8c527644;

    g->mode = mode & 0xffff0000;
    g->copyright = "KAMUI2 Copyright (C) NEC Corporation 1999 \nkamui2 Ver 16,5,4,1 Build:Sep 26 2000 22:14:19\n";
    g->version = "16,5,4,1";
    if (g->mode == 0x10000) {
        g->x7f8 = 0x1000000;
    } else {
        g->x7f8 = 0x800000;
    }
    fn_8c0cb03c();
    fn_8c0c9458();
    fn_8c0ca19c(8, fn_8c0b7c40, g->x95c);
    fn_8c0ca19c(11, fn_8c0b7c44, g->x964);
    fn_8c0ca014(fn_8c0b7c4a);
    fn_8c0cb154(mode);
    fn_8c0caefc();
    g->x950 = 15;
    g->x94c = 40;
    g->x948 = 0;
    g->x944 = 0;
    fn_8c0c96ee();
    fn_8c0c7e80(30, fn_8c0b7c24, 0);
    fn_8c0c7e80(26, fn_8c0b7c32, 0);
    fn_8c0c9328();
    kmyEnableInterrupt();
    fn_8c0cb45a(g->x7d4);
    g->x940 = 0;
    g->x970 = 0;
    return 0;
}
