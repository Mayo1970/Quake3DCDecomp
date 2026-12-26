/* Kamui2 kmyReset (0xcb050): pulses the soft-reset register bits for the TA, the renderer, or both and bit 2. */
#define SOFT_RESET_REG 8
#define RESET_TA 1
#define RESET_RENDERER 2
#define RESET_FATAL_ERROR 7

int fn_8c0d9e50(unsigned long off, unsigned long val);

int kmyResetTA(void)
{
    fn_8c0d9e50(SOFT_RESET_REG, RESET_TA);
    return fn_8c0d9e50(SOFT_RESET_REG, 0);
}

int kmyResetRenderer(void)
{
    fn_8c0d9e50(SOFT_RESET_REG, RESET_RENDERER);
    return fn_8c0d9e50(SOFT_RESET_REG, 0);
}

int kmyResetFatalError(void)
{
    fn_8c0d9e50(SOFT_RESET_REG, RESET_FATAL_ERROR);
    return fn_8c0d9e50(SOFT_RESET_REG, 0);
}
