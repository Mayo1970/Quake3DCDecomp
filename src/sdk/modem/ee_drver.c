/* modem.lib ee_drver.obj: the settings EEPROM: profiles, dial numbers, country and encryption key. */

/* EEPROM byte offsets. AT_PROFILES starts 4 profiles. AT_DIRECTORY starts DIAL_SLOTS + 1 16-bit
   offsets, low byte first: where each dial number starts, then where the last one ends. */
#define AT_SIGNATURE 0
#define AT_PROFILE_NO 4
#define AT_KEY 5
#define AT_COUNTRY 11
#define AT_DIRECTORY 12
#define AT_PROFILES 34
#define AT_NUMBERS 194
#define NUMBERS_END 491
#define PROFILE_BYTES 40
#define DIAL_SLOTS 10

extern unsigned char Sregisters[80];
extern unsigned char BMRregisters[33];
extern unsigned char S3_THEN;
extern unsigned char Z_COMMAND;
extern unsigned char ENCRYPT_KEY[6];
extern unsigned char dial_buf[35];
extern unsigned char log_buf[45];
extern unsigned char log_size;
extern unsigned char logon_to_use;

void _eeprom_read_data__FUsT1PUc(unsigned short at, unsigned short len, unsigned char *out);
void _eeprom_write_data__FUcUs(unsigned char value, unsigned short at);
int _eeprom_save_complete__Fv(void);
unsigned char _targetGetCountryCode__Fv(void);
void _country_InitCountry__FUc(unsigned char code);
char _country_CheckCountry__FUc(unsigned char code);
void _country_CheckAllSregDefaults__FPUc(unsigned char *regs);
void _country_CheckAllSregLimits__FPUc(unsigned char *regs);
void _send_message__FPc(const char *text);
void _send_cr_lf__Fv(void);
void _message_byte_to_dte__FUc(unsigned char c);

#define PROFILE_REGS_END 255

/* the S registers that a profile keeps */
static const unsigned char profileRegs[PROFILE_BYTES] = {
    0,  6,  7,  8,  9,  10, 11, 12, 14, 18, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
    31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 46, 47, 48, 49, 50, 52, 53, 54, 55, PROFILE_REGS_END
};
static const unsigned char defaultHeader[12] = { 0, 2, 2, 12, 0, 0, 0, 0, 0, 0, 0, 255 };
static const char dialLabel[16] = "Dial number : ";
static const char logonLabel[13] = "Autologon : ";

void _eedrvInitEeprom__FPUc(unsigned char *regs);
void _write_profile_to_eeprom__FUcPUc(unsigned char profile, unsigned char *regs);
void _read_profile_from_eeprom__FUcPUc(unsigned char profile, unsigned char *regs);
char _is_logon_code__FUc(unsigned char c);
static char StoreNumber(unsigned char slot, unsigned char **text, unsigned char mode);
static void LoadSettings(unsigned char *regs);

void _eedrvTestEeprom__FPUc(unsigned char *regs)
{
    unsigned char sig[4];

    _eeprom_read_data__FUsT1PUc(AT_SIGNATURE, 4, sig);
    if (sig[0] != defaultHeader[0] || sig[1] != defaultHeader[1] || sig[2] != defaultHeader[2]
        || sig[3] != defaultHeader[3])
        _eedrvInitEeprom__FPUc(regs);
    else
        LoadSettings(regs);
    _eeprom_read_data__FUsT1PUc(AT_COUNTRY, 1, regs + 56);
}

/* The signature goes last. If it was wrong on entry, an interrupted write leaves it wrong,
   and the next _eedrvTestEeprom initializes again. */
void _eedrvInitEeprom__FPUc(unsigned char *regs)
{
    unsigned char i;
    unsigned char low;
    unsigned short at;

    at = AT_PROFILE_NO;
    i = AT_PROFILE_NO;
    while (defaultHeader[i] != 0xff)
        _eeprom_write_data__FUcUs(defaultHeader[i++], at++);
    _eeprom_read_data__FUsT1PUc(AT_KEY, 6, ENCRYPT_KEY);
    _eeprom_write_data__FUcUs(_targetGetCountryCode__Fv(), AT_COUNTRY);
    _country_InitCountry__FUc(_targetGetCountryCode__Fv());
    _country_CheckAllSregDefaults__FPUc(regs);
    at = AT_DIRECTORY;
    for (i = 0; i <= DIAL_SLOTS; i++) {
        low = AT_NUMBERS;
        _eeprom_write_data__FUcUs(low, at++);
        _eeprom_write_data__FUcUs(AT_NUMBERS >> 8, at++);
    }
    i = 0;
    while (i < 4)
        _write_profile_to_eeprom__FUcPUc(i++, regs);
    at = AT_SIGNATURE;
    i = AT_SIGNATURE;
    while (at < AT_SIGNATURE + 4)
        _eeprom_write_data__FUcUs(defaultHeader[i++], at++);
    _eeprom_save_complete__Fv();
}

void _write_profile_to_eeprom__FUcPUc(unsigned char profile, unsigned char *regs)
{
    int skip = profile * PROFILE_BYTES;
    unsigned short at = skip + AT_PROFILES;
    unsigned char i;

    i = 0;
    while (profileRegs[i] != PROFILE_REGS_END)
        _eeprom_write_data__FUcUs(regs[profileRegs[i++]], at++);
    _eeprom_save_complete__Fv();
}

static void LoadSettings(unsigned char *regs)
{
    unsigned char profile;
    unsigned char country;

    _eeprom_read_data__FUsT1PUc(AT_KEY, 6, ENCRYPT_KEY);
    _eeprom_read_data__FUsT1PUc(AT_PROFILE_NO, 1, &profile);
    if (*(volatile unsigned char *)(BMRregisters + 4) & 0x20)
        profile = Z_COMMAND;
    _eeprom_read_data__FUsT1PUc(AT_COUNTRY, 1, &country);
    if (!_country_CheckCountry__FUc(country))
        country = 0;
    _country_InitCountry__FUc(country);
    _read_profile_from_eeprom__FUcPUc(profile, regs);
    _country_CheckAllSregLimits__FPUc(regs);
}

void _read_profile_from_eeprom__FUcPUc(unsigned char profile, unsigned char *regs)
{
    unsigned char saved[PROFILE_BYTES];
    unsigned char *p;
    unsigned char i;
    unsigned short at = (profile * PROFILE_BYTES) + AT_PROFILES;

    _eeprom_read_data__FUsT1PUc(at, PROFILE_BYTES, saved);
    i = 0;
    p = saved;
    while (profileRegs[i] != PROFILE_REGS_END)
        regs[profileRegs[i++]] = *p++;
}

/* writes only S49 of the power-up profile; it hangs if the list has no S49 */
void _set_dumb_bit__Fv(void)
{
    unsigned char profile;
    unsigned short at;
    unsigned char i;

    _eeprom_read_data__FUsT1PUc(AT_PROFILE_NO, 1, &profile);
    at = profile * PROFILE_BYTES;
    i = 0;
    while (profileRegs[i] != 49) {
        i++;
        if (profileRegs[i] == PROFILE_REGS_END) {
            for (;;) {
            }
        }
    }
    _eeprom_write_data__FUcUs(Sregisters[49], at + i + AT_PROFILES);
    _eeprom_save_complete__Fv();
}

char _store_dial_string__FUcPPUcT1(unsigned char slot, unsigned char **text, unsigned char mode)
{
    char ok = StoreNumber(slot, text, mode);

    if (ok == 1)
        _eeprom_save_complete__Fv();
    return ok;
}

char _eedrvPrepareToStoreString__FUcPPUcT1(unsigned char slot, unsigned char **text, unsigned char mode)
{
    char ok = StoreNumber(slot, text, mode);

    return ok;
}

/* the numbers are packed: the ones after this slot move, and their directory entries change */
static char StoreNumber(unsigned char slot, unsigned char **text, unsigned char mode)
{
    unsigned char *in = *text;
    unsigned char *out;
    unsigned char n;
    char quoted;
    unsigned short start;
    unsigned short end;
    unsigned short total;
    int i;
    unsigned short newTotal;
    unsigned char oldLen;
    char change;
    unsigned char sig;
    unsigned char tail[NUMBERS_END - AT_NUMBERS];
    unsigned char *rest;

    quoted = 0;
    out = dial_buf;
    n = 0;
    while ((!_is_logon_code__FUc(*in) || quoted) && *in != S3_THEN && (*in != ';' || mode > 1)) {
        if (*in != ' ' || quoted) {
            if (n >= 35) {
                return 0;
            } else {
                n++;
                *out++ = *in;
            }
        }
        in++;
    }
    log_size = 0;
    _eeprom_read_data__FUsT1PUc(((i = slot) << 1) + AT_DIRECTORY, 2, (unsigned char *)&start);
    _eeprom_read_data__FUsT1PUc(((i + 1) * 2) + AT_DIRECTORY, 2, (unsigned char *)&end);
    oldLen = end - start;
    _eeprom_read_data__FUsT1PUc(AT_DIRECTORY + (DIAL_SLOTS * 2), 2, (unsigned char *)&total);
    change = n + log_size - oldLen;
    newTotal = total + change;
    if (newTotal >= NUMBERS_END)
        return 0;
    _eeprom_read_data__FUsT1PUc(end, total - end, tail);
    /* The signature stays wrong until the numbers and directory agree again. If the update is
       interrupted, _eedrvTestEeprom finds it wrong and reinitializes the EEPROM. */
    _eeprom_read_data__FUsT1PUc(AT_SIGNATURE, 1, &sig);
    _eeprom_write_data__FUcUs(sig + 1, AT_SIGNATURE);
    out = dial_buf;
    while (n-- > 0)
        _eeprom_write_data__FUcUs(*out++, start++);
    out = log_buf;
    while (log_size-- > 0)
        _eeprom_write_data__FUcUs(*out++, start++);
    rest = tail;
    while (start < newTotal)
        _eeprom_write_data__FUcUs(*rest++, start++);
    for (n = slot + 1; n <= DIAL_SLOTS; n++) {
        unsigned char low;
        unsigned char high;

        _eeprom_read_data__FUsT1PUc((n * 2) + AT_DIRECTORY, 2, (unsigned char *)&start);
        start += change;
        low = start;
        high = (start & 0xff00) >> 8;
        _eeprom_write_data__FUcUs(low, (n * 2) + AT_DIRECTORY);
        _eeprom_write_data__FUcUs(high, (n * 2) + AT_DIRECTORY + 1);
    }
    _eeprom_write_data__FUcUs(sig, AT_SIGNATURE);
    *text = in;
    return 1;
}

char _read_dial_and_logon_strings__FUcPPUc(unsigned char slot, unsigned char **dst)
{
    unsigned short start;
    unsigned short end;
    int i;
    unsigned char c;
    unsigned char *logon;
    unsigned char *out;

    _eeprom_read_data__FUsT1PUc(((i = slot) << 1) + AT_DIRECTORY, 2, (unsigned char *)&start);
    _eeprom_read_data__FUsT1PUc(((i + 1) * 2) + AT_DIRECTORY, 2, (unsigned char *)&end);
    out = *dst;
    logon_to_use = slot;
    log_size = 0;
    _eeprom_read_data__FUsT1PUc(start, 1, &c);
    if (start == end)
        return 0;
    while (start < end) {
        _eeprom_read_data__FUsT1PUc(start++, 1, &c);
        BMRregisters[20] |= 0x20;
        /* Inferred disabled block: the disc loads log_buf and 1 before the loop and never uses them. As on the
           disc, logon is never set, so the store below uses an uninitialized pointer. */
        if (0) {
            logon = log_buf;
            *out++ = c;
            BMRregisters[20] = 1;
            out = logon;
        }
        *logon++ = c;
        log_size++;
    }
    *dst = out;
    return 1;
}

/* text in [brackets] is not shown */
void _send_dial_logon_str_to_dte__FUc(unsigned char slot)
{
    unsigned short start;
    unsigned short end;
    int i;
    unsigned char c;
    unsigned char hidden;

    _eeprom_read_data__FUsT1PUc(((i = slot) << 1) + AT_DIRECTORY, 2, (unsigned char *)&start);
    _eeprom_read_data__FUsT1PUc(((i + 1) * 2) + AT_DIRECTORY, 2, (unsigned char *)&end);
    _send_cr_lf__Fv();
    _send_message__FPc(dialLabel);
    hidden = 0;
    while (start < end) {
        _eeprom_read_data__FUsT1PUc(start++, 1, &c);
        if (_is_logon_code__FUc(c)) {
            _send_cr_lf__Fv();
        } else if (hidden == 1) {
            if (c == ']')
                hidden = 0;
        } else if (c == '[') {
            hidden = 1;
        } else {
            _message_byte_to_dte__FUc(c);
        }
    }
    _send_cr_lf__Fv();
    _send_message__FPc(logonLabel);
    _send_cr_lf__Fv();
}

char _is_logon_code__FUc(unsigned char c)
{
    switch (c) {
    case 'A' - '@':
    case 'C' - '@':
    case 'P' - '@':
    case 'R' - '@':
    case 'T' - '@':
    case 'X' - '@':
        return 1;
    }
    return 0;
}

void _eedrvSaveCountryCode__FUc(unsigned char country)
{
    _eeprom_write_data__FUcUs(country, AT_COUNTRY);
    _eeprom_save_complete__Fv();
}

void _eedrvSavePwrUpProfile__FUc(unsigned char profile)
{
    _eeprom_write_data__FUcUs(profile, AT_PROFILE_NO);
    _eeprom_save_complete__Fv();
}

void _eedrvSaveEncryptKey__FPUcUc(unsigned char *key, unsigned char len)
{
    unsigned char i;

    for (i = 0; i < len; i++)
        _eeprom_write_data__FUcUs(key[i], AT_KEY + i);
    _eeprom_save_complete__Fv();
}

void _eedrvClearEeprom__Fv(void)
{
    unsigned char at = AT_SIGNATURE;

    while (at < AT_SIGNATURE + 4)
        _eeprom_write_data__FUcUs(0xff, at++);
    _eeprom_save_complete__Fv();
}

unsigned short _GetLengthOfDialString__FUc(unsigned char slot)
{
    unsigned short start;
    unsigned short end;
    int i;

    _eeprom_read_data__FUsT1PUc(((i = slot) << 1) + AT_DIRECTORY, 2, (unsigned char *)&start);
    _eeprom_read_data__FUsT1PUc(((i + 1) * 2) + AT_DIRECTORY, 2, (unsigned char *)&end);
    return end - start;
}
