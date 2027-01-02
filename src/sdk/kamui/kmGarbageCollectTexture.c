/* Kamui2 (0xa8838): calls kmyGarbageCollection; the result local stops the tail call. */
int kmyGarbageCollection(void);

int kmGarbageCollectTexture(void)
{
    int r;

    r = kmyGarbageCollection();
    return r;
}
