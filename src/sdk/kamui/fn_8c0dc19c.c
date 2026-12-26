/* Kamui2 (0xcc19c): waits until the device is idle, then resets the renderer and the TA. */
int fn_8c0cb770(void);
int kmyResetRenderer(void);
int kmyResetTA(void);

int fn_8c0dc19c(void)
{
    while (fn_8c0cb770()) {
    }
    kmyResetRenderer();
    kmyResetTA();
    return 0;
}
