/* Kamui2 (0xcc19c): waits until the device is idle, then resets the renderer and the TA. */
int kmiQueryFinishAllPacket(void);
int kmyResetRenderer(void);
int kmyResetTA(void);

int kmResetRenderer(void)
{
    while (kmiQueryFinishAllPacket()) {
    }
    kmyResetRenderer();
    kmyResetTA();
    return 0;
}
