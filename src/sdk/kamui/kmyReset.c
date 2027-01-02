/* Kamui2 kmyReset (0xcb050): pulses the soft-reset register bits for the TA, the renderer, or both and bit 2. */
#define SOFT_RESET_REG 8
#define RESET_TA 1
#define RESET_RENDERER 2
#define RESET_FATAL_ERROR 7

int kmiWriteRegister(unsigned long off, unsigned long val);

int kmyResetTA(void)
{
    kmiWriteRegister(SOFT_RESET_REG, RESET_TA);
    return kmiWriteRegister(SOFT_RESET_REG, 0);
}

int kmyResetRenderer(void)
{
    kmiWriteRegister(SOFT_RESET_REG, RESET_RENDERER);
    return kmiWriteRegister(SOFT_RESET_REG, 0);
}

int kmyResetFatalError(void)
{
    kmiWriteRegister(SOFT_RESET_REG, RESET_FATAL_ERROR);
    return kmiWriteRegister(SOFT_RESET_REG, 0);
}
