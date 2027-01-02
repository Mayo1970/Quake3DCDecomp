/* Audio64 system-chain wrappers (0xbe14c, 20 bytes): tail calls to syChainAddHandler and syChainDeleteHandler. */
typedef long Sint32;
typedef unsigned long Uint32;
typedef void *SYCHAIN;

extern SYCHAIN syChainAddHandler(Sint32 id, void (*func)(void *), Uint32 prio, void *arg);
extern void syChainDeleteHandler(SYCHAIN chain);

SYCHAIN a64ChainAddHandler(Sint32 id, void (*func)(void *), Uint32 prio, void *arg)
{
    return syChainAddHandler(id, func, prio, arg);
}

void a64ChainDeleteHandler(SYCHAIN chain)
{
    syChainDeleteHandler(chain);
}
