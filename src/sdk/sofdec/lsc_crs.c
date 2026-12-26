/* CRI LSC: critical section over the interrupt mask; the caller keeps the old mask. */
typedef long Sint32;

void LSC_LockCrs(Sint32 *mask)
{
    *mask = _builtin_get_imask();
    _builtin_set_imask(15);
}

void LSC_UnlockCrs(Sint32 *mask)
{
    _builtin_set_imask(*mask);
}
