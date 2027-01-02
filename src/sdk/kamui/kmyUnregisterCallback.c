/* Kamui2 kmyUnregisterCallback (0xcb6ec): puts the default callback back into one slot.
   The dead block is inferred; it gives the register order of the disc code. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD func;
    void *arg;
} KmyCallbackSlot;

typedef struct {
    KMDWORD pad0;
    KMDWORD deflt;
    KmyCallbackSlot slot[1];
} KmyCallbackTable;

extern KmyCallbackTable kmyCallbackExtension;

int kmyUnregisterCallback(int i)
{
    if (0.0f) {
        i = i;
    }
    kmyCallbackExtension.slot[i].func = kmyCallbackExtension.deflt;
    kmyCallbackExtension.slot[i].arg = 0;
    return 0;
}
