"""Adapt a matching C unit to GCC without changing src/. Each rule stops when a unit lacks the text it expects."""
import re

import mathrules

CODE = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/', re.S)
VA = re.compile(r'#define (VA_START|va_start)\(ap, last\)(?:[^\n]*\\\n)*[^\n]*')
FIELD = re.compile(r'\s*(?:(?:BF_EXT|__extension__)\s+)?((?:volatile )?unsigned (char|short|int)|NIBBLE)\s*'
                   r'((?:\w*\s*:\s*\d+\s*,?\s*)+);\s*')
WIDTH = {'char': 8, 'short': 16, 'int': 32}
# A hardware register that the source reads or writes without volatile. GCC would merge such accesses.
REGISTER = re.compile(r'\*\s*\(\s*((?:unsigned )?(?:Uint(?:8|16|32)|KMDWORD|long|short|char|int)) \*\)'
                      r'(?=\s*\(?\s*0x(?:a0|a1|ff|f[0-9])[0-9a-fA-F]{6})')

# Exact replacements, after the comments are gone: (old, new), found once, or (old, new, count).
EDITS = {
    # Reads its variadic argument by address, without the macro.
    'src/sdk/nexgen/ngip_sb_fcntl.c': [
        ('*(int *)((char *)&cmd + 4) & 4', '({ __builtin_va_list ap; __builtin_va_start(ap, cmd); '
                                           '__builtin_va_arg(ap, int); }) & 4')],
    # In the original, longjmp gives i and fiber their values from the setjmp call, so the loop starts again.
    'src/sdk/shinobi/rfiber.c': [
        ('setjmp(server->scheduler);', 'setjmp(server->scheduler); i = 0; fiber = server->fibers;')],
    # No return statement: the original returns the result of the last call.
    'src/sdk/kamui/kmFlowControl.c': [
        ('''if (t == 0) {
        kmySetupTA(q->handle);
    } else {
        kmyContinueTA(q->handle);
    }
}''', '''if (t == 0) {
        return kmySetupTA(q->handle);
    } else {
        return kmyContinueTA(q->handle);
    }
}''')],
    # The original leaves the last result in R0, or the state if it is none of the four.
    'src/dc/dc_lan.c': [
        # ETD_Finish returns nothing. In the original, R0 has the 0 of its last call, syG2Write.
        ('int ETD_Finish(void);', 'void ETD_Finish(void);'),
        ('} else if (ETD_Finish()) {', '} else if (ETD_Finish(), 0) {'),
        ('''    int ret;

    switch (lanLinkStage) {''', '''    int ret = lanLinkStage;

    switch (lanLinkStage) {'''),
        ('''        lanLinkStage = 1;
        return 4;
    }
}''', '''        lanLinkStage = 1;
        return 4;
    }
    return ret;
}''')],
    # The original passes the entry too: it is still in R5 at the call.
    'src/ui/ui_select.c': [
        ('void PlayerSetup_SetLcdIcon(int slot);', 'void PlayerSetup_SetLcdIcon(int player, void *entry);'),
        ('        PlayerSetup_SetLcdIcon(n);', '        PlayerSetup_SetLcdIcon(n, m);')],
    # Here too, the original has the argument in R4: the client's record and the PPP interface.
    'src/ui/ui_pause.c': [
        ('void CG_ScoresDown_f(void);', 'void CG_ScoresDown_f(void *cg);'),
        ('        CG_ScoresDown_f();', '        CG_ScoresDown_f(ent);')],
    'src/sdk/nexgen/ng_c7604.c': [
        ('extern int ngIfOpen(void);', 'extern int ngIfOpen(void *netp);'),
        ('ngIfOpen()', 'ngIfOpen(signupIface)')],
    # GCC does not extend a short result to an int, as SHC does.
    'src/qcommon/net_chan.c': [('int ShortSwap(int l);', 'short ShortSwap(short l);')],
    # For another player the original leaves R0 unset, and the caller plays it as a sound; 0 is no sound.
    'src/ui/ui_botselect.c': [
        ('''        return UI2_DefaultKey(&botSelectMenu, player, key);
    }
}''', '''        return UI2_DefaultKey(&botSelectMenu, player, key);
    }
    return 0;
}''')],
    # The SH-4 needs eight instructions between a write to CCR and a branch to cached code.
    'src/sdk/shinobi/syCache.c': [
        ('CCR = form;\n    set_imask(mask);', 'CCR = form;\n    eight_nops();\n    set_imask(mask);'),
        ('CCR = (CCR & ~CCR_OCI) | CCR_OCI;\n', 'CCR = (CCR & ~CCR_OCI) | CCR_OCI;\n    eight_nops();\n', 2),
        ('CCR |= CCR_ICI;\n', 'CCR |= CCR_ICI;\n    eight_nops();\n'),
        ('CCR |= CCR_OCI;\n', 'CCR |= CCR_OCI;\n    eight_nops();\n')],
    # GCC removes an empty delay loop at -O2: the wait between two disc reads, and one of the modem.
    'src/sdk/shinobi/gdfshn.c': [
        ('for (spin = SPIN; spin != 0; spin--) {', 'for (spin = SPIN; spin != 0; spin--) { __asm__ __volatile__("");')],
    'src/sdk/modem/roc_k56.c': [
        ('for (n = 1000; n; n--) {', 'for (n = 1000; n; n--) { __asm__ __volatile__("");')],
    # Original bug: a retry sends the buffer of the last query again, but the stack owns and frees it after a send.
    # Two owners of a buffer break the free list, and the LAN adapter then writes a packet over other objects.
    'src/sdk/nexgen/ngutils_dns_aque_b4b68.c': [
        ('if (err < 0)\n            goto out;', 'if (err < 0) {\n            e->buf = 0; goto out; }'),
        ('if (err == -68 || ngOSClockGetTime() > e->time + e->so->timeout) {',
         'if (err == -68 || ngOSClockGetTime() > e->time + e->so->timeout) { e->buf = 0;'),
        ('if (err != -6) {', 'if (err != -6) { e->buf = 0;')],
    # The same bug in DHCP: the stack has freed the buffer when a send fails, and the caller frees it on an error.
    'src/sdk/nexgen/ngutils_dhcp.c': [
        ('err = ngProto_UDP.usrreq(0, 11, d->buf, 0, d->sock);\n    if (err < 0) {\n        return err;\n    }\n',
         'ngProto_UDP.usrreq(0, 11, d->buf, 0, d->sock);\n')],
    # The bus copies read or write device registers.
    'src/sdk/shinobi/syG2/sy_g2_read.c': [
        (f'Uint{n} *s{n};', f'volatile Uint{n} *s{n};') for n in (8, 16, 32)],
    'src/sdk/shinobi/syG2/sy_g2_write.c': [
        (f'Uint{n} *d{n};', f'volatile Uint{n} *d{n};') for n in (8, 16, 32)],
    # The end-of-render interrupt clears this flag, and qglReadPixels waits for it.
    'src/dc/dc_gl.c': [('extern int dc_renderBusy;', 'extern volatile int dc_renderBusy;')],
    'src/dc/dc_logo.c': [('extern int dc_renderBusy;', 'extern volatile int dc_renderBusy;')],
    'src/dc/dc_strip.c': [('extern int dc_renderBusy;', 'extern volatile int dc_renderBusy;')],
    # The original comes back from an exception to the same instruction, for ever. port/crash.c shows it.
    'src/sdk/shinobi/syIntCtrl.c': [
        ('extern Uint32 syIntExpISRTop, syIntExpISRBottom;', 'extern Uint32 port_crash_vector, port_crash_vector_last;'),
        ('INSTALL(syIntExpISRTop, syIntExpISRBottom, 0x100)', 'INSTALL(port_crash_vector, port_crash_vector_last, 0x100)'),
        ('INSTALL(syIntExpISRTop, syIntExpISRBottom, 0x400)', 'INSTALL(port_crash_vector, port_crash_vector_last, 0x400)')],
    # The original drops the text of a fatal error and leaves the game.
    'src/dc/dc_main.c': [
        ('    DC_Printf("%s\\n", text);\n', '    { extern void port_fatal(const char *); port_fatal(text); }\n'),
        ('    DC_InitSystem();\n    Com_Init();',
         '    DC_InitSystem();\n    { extern void port_watch_start(void); port_watch_start(); }\n    Com_Init();')],
    'src/qcommon/common.c': [
        ('    com_errorEntered = 0;\n    longjmp(abortframe, code);',
         '    com_errorEntered = 0;\n    { extern void port_note_error(const char *); port_note_error(com_errorMessage); }\n'
         '    longjmp(abortframe, code);')],
}

# Static names that another unit uses. port/q3.ld gives some of them a second name.
PUBLIC = {
    'src/cgame/cg_players.c': ['CG_RegisterClientModelname', 'CG_ScanForExistingClientInfo'],
    'src/dc/dc_init.c': ['s_vblankCount'],
    'src/dc/dc_vmu.c': ['DC_VmuChecksum'],
    'src/game/g_bot.c': ['g_botInfos', 'g_arenaInfos'],
    'src/qcommon/q_math.c': ['next'],
    'src/sdk/audio64/acint.c': ['gAmCallbackHandler'],
    'src/sdk/audio64/acsystem.c': ['gAcSystemFlag'],
    'src/sdk/nexgen/ngppp_ppp_ona.c': ['ngOnaSend'],
    'src/ui/ui_confirm.c': ['confirmMenu'],
    'src/ui/ui_fade.c': ['fadeMenu'],
    'src/ui/ui_keyboard.c': ['keyboardMenu'],
    'src/ui/ui_playersetup.c': ['PlayerSetup_SetLcdIcon', 'playerFxColors'],
    'src/ui/ui_title.c': ['titleMenu'],
}
# Hitachi's float printing takes a double apart as 64 bits, so it is built with a 64-bit double.
DOUBLE64 = {'src/sdk/runtime/' + n + '.c' for n in
            ('_xtostr', '_xti', '_log10', '_unpack', '_duchek')}
# The host stand-ins of these units do nothing; cache.h has the real operations.
STAND_INS = {
    'src/sdk/shinobi/syCache.c': ['#include "cache.h"', '''void syCacheMOVCAL(void *address, Uint32 data)
{
    port_movcal(address, data);
}'''],
    'src/sdk/shinobi/syIntCtrl.c': ['''#include "cache.h"
void syIntEnableInt(Uint32 level)
{
    _builtin_set_cr((_builtin_get_cr() & 0xefffff0f) | (level << 4));
}'''],
    'src/server/sv_bot.c': [''],
}


def strip_comments(text):
    """Blank the comments, but keep each line break, so line numbers stay the same."""
    def blank(match):
        found = match.group()
        return ' ' + '\n' * found.count('\n') if found.startswith('/*') else found
    return CODE.sub(blank, text)


def reverse_fields(text, path):
    """SHC puts the first bit-field in the highest bit, GCC in the lowest: reverse each storage unit."""
    lines, out, run, count = text.split('\n'), [], [], 0

    def flush():
        nonlocal run, count
        fields = [f for line in run for f in line]
        i = 0
        while i < len(fields):
            kind, group, used = fields[i][0], [], 0
            width = WIDTH['char' if kind == 'NIBBLE' else kind.split()[-1]]
            while i < len(fields) and fields[i][0] == kind and used + fields[i][2] <= width:
                group.append(fields[i])
                used += fields[i][2]
                i += 1
            if not group:
                raise ValueError(f'{path}: a bit-field is wider than its type')
            if used < width:
                group.append((kind, '', width - used))
            out[-1] += ' ' + ' '.join(f'{k} {n} : {w};' for k, n, w in reversed(group))
            count += 1
        run = []

    for line in lines:
        match = FIELD.fullmatch(line)
        if match:
            run.append([(match[1], n, int(w)) for n, w in re.findall(r'(\w*)\s*:\s*(\d+)', match[3])])
            out.append('')
            continue
        if run and line.strip():
            flush()
        out.append(line)
    if run:
        flush()
    return '\n'.join(out), count


def host_blocks(text):
    """Each #ifdef __GNUC__ block that holds more than diagnostic pragmas, as (start, end)."""
    found, depth, start = [], 0, None
    for match in re.finditer(r'^[ \t]*#[ \t]*(if\w*|endif)\b[^\n]*', text, re.M):
        if match[1] == 'endif':
            depth -= 1
            if start is not None and depth == start[1]:
                body = text[start[0]:match.end()].split('\n')[1:-1]
                if any(b.strip() and 'pragma GCC' not in b for b in body):
                    found.append((start[0], match.end()))
                start = None
        else:
            if '__GNUC__' in match.group() and start is None:
                start = (match.start(), depth)
            depth += 1
    return found


def adapt(path, text):
    text = strip_comments(text)
    if path in STAND_INS:
        blocks, new = host_blocks(text), STAND_INS[path]
        if len(blocks) != len(new):
            raise ValueError(f'{path}: {len(blocks)} host blocks, expected {len(new)}')
        for (start, end), code in reversed(list(zip(blocks, new))):
            line = text.count('\n', 0, end) + 2
            text = text[:start] + code + f'\n#line {line}' + text[end:]
    if 'inline_asm' in text:
        raise ValueError(f'{path}: inline assembly is left')
    if re.search(r'\(char \*\)&\(?last', text):
        text, count = VA.subn(lambda m: f'#define {m[1]}(ap, last) PORT_VA_START(ap, last)'
                                        + '\n' * m.group().count('\n'), text)
        if count != 1:
            raise ValueError(f'{path}: {count} variadic macros, expected 1')
    for old, new, *count in EDITS.get(path, ()):
        if text.count(old) != (count or [1])[0]:
            raise ValueError(f'{path}: {text.count(old)} matches for {old[:40]!r}, expected {(count or [1])[0]}')
        text = text.replace(old, new)
    for name in PUBLIC.get(path, ()):
        text, count = re.subn(rf'(?m)^static (?=[^;={{}}(]*\b{name}\b)', '', text)
        if not count:
            raise ValueError(f'{path}: no static {name}')
    if path in DOUBLE64:
        text = re.sub(r'\bdouble\b', 'long double', text)
        text = re.sub(r'(?<![\w.])(\d+\.\d+)(?![\w.])', r'\1L', text)
    text = mathrules.apply(path, text)
    text = REGISTER.sub(r'*(volatile \1 *)', text)
    text, _ = reverse_fields(text, path)
    return f'#line 1 "{path}"\n' + text
