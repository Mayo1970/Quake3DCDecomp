/* modem.lib sysmain.obj (C++ in the SDK); the mangled names let the C build give the same object. */
extern void _scm_main_init__Fv(void);
extern void _scm_main_core__Fv(void);

void _sysmainOpen__Fv(void)
{
    _scm_main_init__Fv();
}

void _sysmainClose__Fv(void)
{
}

void _sysmainCall__Fv(void)
{
    _scm_main_core__Fv();
}
