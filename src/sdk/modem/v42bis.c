/* modem.lib v42bis.obj: V.42bis data compression, one dictionary each way, with an optional scrambler. */
struct EcdcStatistics {
    unsigned long ratio;
    unsigned short sent, received, resent, rejectsSent, timeouts, rejectsReceived;
    unsigned long linkEnd;
};

extern unsigned short DC2_mask;
extern unsigned short rr_word_temp;
extern unsigned char BMRregisters[33];
extern unsigned char OISregisters[29];
extern unsigned short tm_cnt_temp_temp;
extern unsigned short n_of_bytes_out;
extern unsigned short rr_cnt_shadow;
extern unsigned short RR_CNT;
extern unsigned short p0;
extern unsigned char *RxBreakPointer[4];
extern unsigned char *RR_READ;
extern unsigned char *decomp_out_pntr_bak;
extern unsigned short tm_cnt_shadow;
extern unsigned short tm_lnt;
extern unsigned short tm_cnt_temp;
extern unsigned short tx_max_packet_size;
extern signed char flush_fl;
extern unsigned char *comp_in_pntr;
extern unsigned short comp_in_cntr_bak;
extern signed char get_v42bis_out;
extern unsigned short TM_CNT;
extern unsigned char *comp_in_pntr_bak;
extern unsigned short comp_in_cntr;
extern unsigned char byte_to_encode;
extern unsigned short n_byte_in;
extern signed char flushing_coder_data;
extern signed char end_of_string;
extern signed char c_transparent;
extern unsigned short cw_ready;
extern unsigned short CC3;
extern unsigned short nptr;
extern unsigned short N6;
extern unsigned short current_string_length;
extern unsigned short last_node_created;
extern unsigned short n_codeword_out;
extern unsigned short CC2;
extern unsigned short stat_delay;
extern signed char update_cdic;
extern unsigned char c_esc_char;
extern unsigned short n_of_bytes_in;
extern unsigned short last_nb_out;
extern unsigned char encryption;
extern unsigned short *c_dependant;
extern unsigned char *c_symbol;
extern unsigned short *c_rbrother;
extern unsigned short N7;
extern unsigned short CC1;
extern unsigned short *c_parent;
extern unsigned short N2_moins1;
extern unsigned short N5;
extern unsigned short rr_cnt_temp;
extern unsigned short decomp_out_cntr;
extern unsigned short decomp_out_max;
extern signed char d_transparent;
extern unsigned char *RR_TOPP;
extern unsigned char RR_BUFFER[4096];
extern signed char d_escape_mode;
extern unsigned char d_esc_char;
extern unsigned char d_bit_ptr;
extern signed char d_check_tree;
extern signed char entering_decoder_tr_mode;
extern unsigned short *d_dependant;
extern unsigned short d_nptr;
extern unsigned short d_current_string_length;
extern unsigned char *d_symbol;
extern unsigned short *d_rbrother;
extern unsigned char d_symbol_to_add;
extern unsigned short d_last_node_created;
extern unsigned short DC2;
extern unsigned char list[256];
extern unsigned short DC1;
extern struct EcdcStatistics StatisticInfo;
extern unsigned short *d_parent;
extern unsigned short n_list;
extern unsigned char remote_is_mma;
extern unsigned short tm_byte_temp;
extern unsigned char c_bit_ptr;
extern unsigned char *TM_WRITE;
extern unsigned char *TM_TOPP;
extern unsigned char *TM_BUFFER;
extern short CC2_moins_8;
extern short CC2_moins_16;
extern unsigned short rr_input_buf;
extern unsigned short N2;
extern unsigned short N1;
extern signed char go_compressed;
extern signed char go_transparent;
extern unsigned short DC3;
extern unsigned char k;
extern long scram_q;
extern long descram_q;
extern signed char encryp_cnt;
extern signed char decryp_cnt;
extern unsigned char encrypt_cumul_key;
extern unsigned char decrypt_cumul_key;
extern unsigned char key_string[8];

char _vxd_dte_tx_brk__FUsUc(unsigned short, unsigned char);
unsigned short _get_EC_brk_length__Fv(void);
unsigned short _vxd_dte_set_tx_data__FPPUc(unsigned char **);
void _v42bis_decoder__Fv(void);
void _v42bis_coder__Fv(void);
char _vxd_dte_get_rx_data__FPPUcPUs(unsigned char **, unsigned short *);
void _flush_v42bis_coder__Fv(void);
void _v42_empty_rx__Fv(void);
void _vxd_dte_rx_data_done__Fv(void);
void _search_dictionary__Fv(void);
void _check_codeword_size__FUs(unsigned short);
void _write_codeword_to_tm__FUs(unsigned short);
void _check_mode__Fv(void);
void _add_node_coder__Fv(void);
void _output_transparent_word__Fv(void);
void _write_to_tm__FUc(unsigned char);
void _coder_octet_alignment__Fv(void);
void _init_coder__Fv(void);
void _vxd_dte_tx_data_done__FUs(unsigned short);
void _decoder_transparent_mode__Fv(void);
void _decoder_compressed_mode__Fv(void);
unsigned char _decrypt__FUc(unsigned char);
void _write_to_dte__FUc(unsigned char);
void _decoder_search_dictionary_tm__Fv(void);
void _init_decoder__Fv(void);
void _add_node_decoder__Fv(void);
char _read_rrbyte_to_codeword__Fv(void);
void _data_codeword_rx_cm__Fv(void);
void _cmd_resp_to_host__FUc(unsigned char);
char _check_decoder_tree__Fv(void);
unsigned char _encrypt__FUc(unsigned char);
void _init_encrypt__Fv(void);
unsigned char _descrambler__FUc(unsigned char);
unsigned char _scrambler__FUc(unsigned char);

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define OIS(n) (*(unsigned char *)(OISregisters + (n)))

/* codewords below the alphabet, and the bytes that follow an escape in transparent mode */
#define CW_TRANSPARENT 0
#define CW_FLUSH 1
#define CW_STEPUP 2
#define ESC_COMPRESS 0
#define ESC_LITERAL 1
#define ESC_RESET 2

#define NODES 1024
#define ESC_STEP 51

/* both dictionaries: two symbol tables, then parent, child and sibling links for each */
unsigned char common_buffer[14 * NODES];

static char CoderLeft(unsigned short at, unsigned short *left);
static char DecoderLeft(unsigned short at, unsigned short *left);

#define COUNT_OUT() \
    tm_cnt_temp_temp++; \
    n_of_bytes_out++

void _v42bis__Fc(char tx)
{
    rr_cnt_shadow = RR_CNT;
    if (tx == 0) {
        if (p0 & 2) {
            /* a break goes to the terminal at its place in the data */
            if ((BMR(23) & 0x01) != 0 && RxBreakPointer[0] == RR_READ)
                _vxd_dte_tx_brk__FUsUc(_get_EC_brk_length__Fv(), 1);
            else if (_vxd_dte_set_tx_data__FPPUc(&decomp_out_pntr_bak) >= 128)
                _v42bis_decoder__Fv();
        }
    } else {
        if (p0 & 1) {
            if (tm_cnt_shadow < tm_lnt - 300) {
                tm_cnt_temp_temp = tm_cnt_shadow - tm_cnt_temp;
                if (tm_cnt_temp_temp < tx_max_packet_size) {
                    _v42bis_coder__Fv();
                    /* flush when the terminal pauses or a break waits; when OIS(1) & 0x06 is 0x04,
                       the break flushes only after the input already taken is coded */
                    if (flush_fl != 0
                        && (_vxd_dte_get_rx_data__FPPUcPUs(&comp_in_pntr, &tm_cnt_temp_temp) == 0
                            || ((BMR(25) & 0x08) != 0 && ((OIS(1) & 0x06) != 0x04 || comp_in_cntr_bak == 0)))) {
                        flush_fl = 0;
                        _flush_v42bis_coder__Fv();
                    }
                }
            }
        }
    }
    get_v42bis_out = 0;
    TM_CNT = tm_cnt_shadow;
}

void _v42bis_coder__Fv(void)
{
    unsigned char esc;

    if (!comp_in_cntr_bak) {
        if (BMR(25) & 0x08)
            return;
        _vxd_dte_get_rx_data__FPPUcPUs(&comp_in_pntr_bak, &comp_in_cntr);
        comp_in_cntr_bak = comp_in_cntr;
        if (comp_in_cntr_bak == 0)
            return;
    }
    while (tm_cnt_temp_temp < tx_max_packet_size) {
        if (get_v42bis_out) {
            get_v42bis_out = 0;
            _v42_empty_rx__Fv();
        }
        if (comp_in_cntr_bak == 0) {
            if (comp_in_cntr != 0)
                _vxd_dte_rx_data_done__Fv();
            if (BMR(25) & 0x08)
                return;
            _vxd_dte_get_rx_data__FPPUcPUs(&comp_in_pntr_bak, &comp_in_cntr);
            comp_in_cntr_bak = comp_in_cntr;
            if (comp_in_cntr_bak == 0)
                return;
        }
        byte_to_encode = *comp_in_pntr_bak++;
        comp_in_cntr_bak--;
        n_byte_in++;
        flush_fl = 1;
        _search_dictionary__Fv();
        if (!flushing_coder_data) {
            if (end_of_string && c_transparent == 0) {
                if (cw_ready >= CC3)
                    _check_codeword_size__FUs(cw_ready);
                _write_codeword_to_tm__FUs(cw_ready);
            }
        } else {
            flushing_coder_data = 0;
            if (end_of_string == 0) {
                nptr = N6 + byte_to_encode;
                current_string_length = 1;
                last_node_created = 0;
            }
        }
        if (end_of_string) {
            end_of_string = 0;
            n_codeword_out += CC2;
            if (n_byte_in > stat_delay)
                _check_mode__Fv();
            if (update_cdic) {
                _add_node_coder__Fv();
                nptr = N6 + byte_to_encode;
                current_string_length = 1;
            }
        }
        if (c_transparent)
            _output_transparent_word__Fv();
        esc = c_esc_char;
        if (byte_to_encode == esc)
            c_esc_char = esc + ESC_STEP;
    }
    if (comp_in_cntr_bak == 0) {
        _vxd_dte_rx_data_done__Fv();
        comp_in_cntr = 0;
    }
}

void _output_transparent_word__Fv(void)
{
    _write_to_tm__FUc(byte_to_encode);
    if (byte_to_encode == c_esc_char)
        _write_to_tm__FUc(ESC_LITERAL);
}

void _flush_v42bis_coder__Fv(void)
{
    if (!c_transparent) {
        _check_codeword_size__FUs(nptr);
        _write_codeword_to_tm__FUs(nptr);
        _write_codeword_to_tm__FUs(CW_FLUSH);
        _coder_octet_alignment__Fv();
        flushing_coder_data = 1;
    }
}

void _reset_v42bis_coder__Fv(void)
{
    if (!c_transparent) {
        if (flush_fl) {
            flush_fl = 0;
            _flush_v42bis_coder__Fv();
        }
        _write_codeword_to_tm__FUs(CW_TRANSPARENT);
        _coder_octet_alignment__Fv();
    }
    _write_to_tm__FUc(c_esc_char);
    _write_to_tm__FUc(ESC_RESET);
    _init_coder__Fv();
}

/* compare bits in with the bits their codewords take, sent or not, and pick transparent or compressed mode */
void _check_mode__Fv(void)
{
    n_of_bytes_in += n_byte_in;
    if (n_of_bytes_in >= 1024) {
        last_nb_out = n_of_bytes_out;
        n_of_bytes_in = 0;
        n_of_bytes_out = 0;
    }
    if (encryption) {
        /* when encrypting, pick compressed mode whatever the counts */
        if (c_transparent) {
            c_transparent = 0;
            stat_delay = 256;
            _write_to_tm__FUc(c_esc_char);
            _write_to_tm__FUc(ESC_COMPRESS);
            n_byte_in = 0;
            n_codeword_out = 0;
        }
        return;
    }
    if (c_transparent) {
        if (n_byte_in * 8 > n_codeword_out + 16) {
            c_transparent = 0;
            stat_delay = 256;
            _write_to_tm__FUc(c_esc_char);
            _write_to_tm__FUc(ESC_COMPRESS);
        }
    } else {
        if (n_byte_in * 8 >= n_codeword_out - 16) {
            /* stay compressed: the counted output is at most 16 bits over the input */
        } else {
            stat_delay = 64;
            c_transparent = 1;
            _write_codeword_to_tm__FUs(CW_TRANSPARENT);
            _coder_octet_alignment__Fv();
        }
    }
    n_byte_in = 0;
    n_codeword_out = 0;
}

void _search_dictionary__Fv(void)
{
    unsigned short from;
    register unsigned int at;
    register unsigned char *sym;
    register unsigned short *next;
    register unsigned int c;

    update_cdic = 0;
    at = c_dependant[from = nptr];
    if (at == 0) {
        if (current_string_length == 0) {
            nptr = N6 + byte_to_encode;
            current_string_length = 1;
            return;
        }
        goto miss;
    } else {
        sym = c_symbol;
        next = c_rbrother;
        c = byte_to_encode;
        while (sym[at] != c) {
            at = next[at];
            if (at == 0)
                goto miss;
        }
    }
    if (at == 0) {
    miss:
        cw_ready = from;
        end_of_string = 1;
        update_cdic = 1;
        return;
    }
    if (at == last_node_created) {
        /* in compressed mode, the peer adds this node only on the next codeword */
        cw_ready = from;
        nptr = N6 + byte_to_encode;
        current_string_length = 1;
        end_of_string = 1;
        last_node_created = 0;
        n_codeword_out += CC2;
    } else {
        current_string_length++;
        nptr = at;
    }
}

/* add the string plus byte_to_encode as node CC1, then unlink the next leaf and keep it in CC1
   for the next add; a string already N7 bytes long gets no node */
void _add_node_coder__Fv(void)
{
    register unsigned int at;
    unsigned short left;
    register unsigned short *kids;
    register unsigned int top;
    unsigned int bottom;

    if (current_string_length < N7) {
        at = CC1;
        kids = c_dependant;
        c_rbrother[at] = kids[nptr];
        kids[nptr] = at;
        c_symbol[at] = byte_to_encode;
        c_parent[at] = nptr;
        kids[at] = 0;
        last_node_created = at;
        top = N2_moins1;
        bottom = N5;
        at++;
        if (at > top)
            at = bottom;
        while (kids[at]) {
            at++;
            if (at > top)
                at = bottom;
        }
        CC1 = at;
        if (CoderLeft(CC1, &left))
            c_rbrother[left] = c_rbrother[CC1];
        else
            c_dependant[c_parent[CC1]] = c_rbrother[CC1];
    } else {
        last_node_created = 0;
    }
}

/* return 1 with *left set to the sibling before the node; return 0 with *left unchanged when there is none */
#define FIND_LEFT(name, parents, kids, brothers) \
static char name(unsigned short at, unsigned short *left) \
{ \
    register unsigned short node; \
    register unsigned short *next; \
    next = brothers; \
    node = at; \
    at = kids[parents[node]]; \
    while (at != 0) { \
        if (node == next[at]) { \
            *left = at; \
            return 1; \
        } \
        at = next[at]; \
    } \
    return 0; \
}

FIND_LEFT(CoderLeft, c_parent, c_dependant, c_rbrother)

void _v42bis_decoder__Fv(void)
{
    rr_cnt_temp = rr_cnt_shadow;
    while ((!(BMR(23) & 0x01) || RxBreakPointer[0] != RR_READ) && rr_cnt_shadow != 0) {
        if (get_v42bis_out) {
            get_v42bis_out = 0;
            _v42_empty_rx__Fv();
        }
        if (decomp_out_cntr > decomp_out_max) {
            _vxd_dte_tx_data_done__FUs(decomp_out_cntr);
            decomp_out_cntr = 0;
            if (rr_cnt_temp - rr_cnt_shadow > tx_max_packet_size)
                return;
            if (_vxd_dte_set_tx_data__FPPUc(&decomp_out_pntr_bak) < 128)
                return;
        }
        if (d_transparent)
            _decoder_transparent_mode__Fv();
        else
            _decoder_compressed_mode__Fv();
    }
    if (decomp_out_cntr) {
        _vxd_dte_tx_data_done__FUs(decomp_out_cntr);
        decomp_out_cntr = 0;
    }
}

void _decoder_transparent_mode__Fv(void)
{
    if (encryption != 0)
        cw_ready = _decrypt__FUc(*RR_READ++);
    else
        cw_ready = *RR_READ++;
    RR_CNT--;
    rr_cnt_shadow--;
    if (RR_READ > RR_TOPP)
        RR_READ = RR_BUFFER;
    if (!d_escape_mode) {
        if (cw_ready == d_esc_char)
            d_escape_mode = 1;
        else
            goto plain;
    } else {
        d_escape_mode = 0;
        if (cw_ready == ESC_COMPRESS) {
            d_bit_ptr = 0;
            rr_word_temp = 0;
            d_check_tree = 1;
            d_transparent = 0;
        } else if (cw_ready == ESC_LITERAL) {
            cw_ready = d_esc_char;
            _write_to_dte__FUc(d_esc_char);
            _decoder_search_dictionary_tm__Fv();
            entering_decoder_tr_mode = 0;
            d_esc_char += ESC_STEP;
        } else if (cw_ready == ESC_RESET) {
            _init_decoder__Fv();
        }
    }
    return;
plain:
    _write_to_dte__FUc(cw_ready);
    _decoder_search_dictionary_tm__Fv();
    entering_decoder_tr_mode = 0;
}

/* follow the peer's coder through transparent data, so both dictionaries stay equal */
void _decoder_search_dictionary_tm__Fv(void)
{
    unsigned short at;

    if (d_dependant[d_nptr] == 0) {
        if (d_current_string_length == 0) {
            d_nptr = cw_ready + N6;
            d_current_string_length = 1;
            return;
        }
        goto add;
    }
    at = d_dependant[d_nptr];
    while (d_symbol[at] != cw_ready) {
        at = d_rbrother[at];
        if (at == 0) {
        add:
            d_symbol_to_add = cw_ready;
            _add_node_decoder__Fv();
            d_current_string_length = 1;
            d_nptr = cw_ready + N6;
            return;
        }
    }
    if (at == d_last_node_created || entering_decoder_tr_mode) {
        d_nptr = cw_ready + N6;
        d_current_string_length = 1;
        d_last_node_created = 0;
    } else {
        d_current_string_length++;
        d_nptr = at;
    }
}

void _decoder_compressed_mode__Fv(void)
{
    if (!_read_rrbyte_to_codeword__Fv())
        return;
    if (cw_ready > CW_STEPUP) {
        _data_codeword_rx_cm__Fv();
    } else if (cw_ready == CW_TRANSPARENT) {
        d_bit_ptr = 0;
        rr_word_temp = 0;
        d_transparent = 1;
        entering_decoder_tr_mode = 1;
    } else if (cw_ready == CW_FLUSH) {
        d_bit_ptr = 0;
        rr_word_temp = 0;
        d_check_tree = 1;
    } else if (cw_ready == CW_STEPUP) {
        DC2++;
        if (DC2 == 9)
            DC2_mask = 0x1ff;
        else if (DC2 == 10)
            DC2_mask = 0x3ff;
        else if (DC2 == 11)
            DC2_mask = 0x7ff;
        else if (DC2 == 12)
            DC2_mask = 0xfff;
        else if (DC2 == 13)
            DC2_mask = 0x1fff;
        else if (DC2 == 14)
            DC2_mask = 0x3fff;
    }
}

/* the string comes out of the tree last byte first: collect it in list, then send it reversed */
void _data_codeword_rx_cm__Fv(void)
{
    unsigned short at;
    unsigned long p;

    p = (unsigned long)list;
    at = cw_ready;
    *(unsigned char *)p++ = d_symbol[at];
    if (at == DC1) {
        rr_cnt_shadow = 0;
        _cmd_resp_to_host__FUc(19);
        StatisticInfo.linkEnd = 5;
    } else {
        while (at >= N5) {
            /* inferred: this dead branch and the if (0) below reproduce the disc's register choice */
            if (0)
                p = (unsigned long)&N5;
            at = d_parent[at];
            *(unsigned char *)p++ = d_symbol[at];
        }
        n_list = (unsigned char)(p - (unsigned long)list);
        p--;
        d_symbol_to_add = *(unsigned char *)p;
        decomp_out_cntr += n_list;
        while (p >= (unsigned long)list) {
            if (*(unsigned char *)p == d_esc_char)
                d_esc_char = d_esc_char + ESC_STEP;
            *decomp_out_pntr_bak++ = *(unsigned char *)p--;
            if (0) {
                if (n_list) {
                }
            }
        }
        if (_check_decoder_tree__Fv()) {
            if (d_nptr)
                _add_node_decoder__Fv();
        }
        d_current_string_length = n_list;
        d_nptr = cw_ready;
    }
}

/* 0 when d_nptr's string plus d_symbol_to_add is found in the tree, else 1. With remote_is_mma set and
   d_check_tree clear, only the last created node is compared. */
char _check_decoder_tree__Fv(void)
{
    register unsigned short at;
    register unsigned short c;
    register unsigned char *sym;
    register unsigned short *next;

    if (!d_check_tree && remote_is_mma) {
        if (d_nptr == d_parent[d_last_node_created]) {
            if (d_symbol_to_add == d_symbol[d_last_node_created]) {
                d_last_node_created = 0;
                return 0;
            }
        }
    } else {
        d_check_tree = 0;
        at = d_dependant[d_nptr];
        c = d_symbol_to_add;
        next = d_rbrother;
        sym = d_symbol;
        while (at) {
            if (sym[at] == c) {
                d_last_node_created = 0;
                return 0;
            }
            at = next[at];
        }
    }
    return 1;
}

void _add_node_decoder__Fv(void)
{
    unsigned int at;
    unsigned short left;
    unsigned short *kids;

    if (d_current_string_length < N7) {
        kids = d_dependant, at = DC1;
        d_rbrother[at] = kids[d_nptr];
        kids[d_nptr] = at;
        d_symbol[at] = d_symbol_to_add;
        d_parent[at] = d_nptr;
        kids[at] = 0;
        d_last_node_created = at;
        at++;
        if (at > N2_moins1)
            at = N5;
        while (kids[at]) {
            at++;
            if (at > N2_moins1)
                at = N5;
        }
        DC1 = at;
        if (DecoderLeft(DC1, &left))
            d_rbrother[left] = d_rbrother[DC1];
        else
            d_dependant[d_parent[DC1]] = d_rbrother[DC1];
    } else {
        d_last_node_created = 0;
    }
}

FIND_LEFT(DecoderLeft, d_parent, d_dependant, d_rbrother)

#define PUT(p, v) \
    if (encryption) \
        *(*p)++ = _encrypt__FUc(v); \
    else \
        *(*p)++ = v

/* append CC2 bits; whole bytes go to the transmit ring and the rest stays in tm_byte_temp */
void _write_codeword_to_tm__FUs(unsigned short code)
{
    unsigned short *cnt;
    unsigned char **wr;
    register unsigned short w;

    w = tm_byte_temp;
    w = w | (code << c_bit_ptr), wr = &TM_WRITE;
    PUT(wr, w);
    cnt = &tm_cnt_shadow;
    (*cnt)++;
    COUNT_OUT();
    if (*wr > TM_TOPP)
        *wr = TM_BUFFER;
    w = code >> (8 - c_bit_ptr);
    c_bit_ptr += CC2_moins_8;
    if (c_bit_ptr >= 8) {
        PUT(wr, w);
        (*cnt)++;
        COUNT_OUT();
        if (*wr > TM_TOPP)
            *wr = TM_BUFFER;
        w = w >> 8;
        c_bit_ptr -= 8;
    }
    tm_byte_temp = w;
}

void _check_codeword_size__FUs(unsigned short code)
{
    while (code >= CC3) {
        _write_codeword_to_tm__FUs(CW_STEPUP);
        CC2++;
        CC2_moins_8++;
        CC2_moins_16++;
        CC3 += CC3;
    }
}

void _write_to_tm__FUc(unsigned char c)
{
    if (encryption)
        *TM_WRITE++ = _encrypt__FUc(c);
    else
        *TM_WRITE++ = c;
    tm_cnt_shadow++;
    COUNT_OUT();
    if (TM_WRITE > TM_TOPP)
        TM_WRITE = TM_BUFFER;
}

void _coder_octet_alignment__Fv(void)
{
    if (c_bit_ptr != 0) {
        c_bit_ptr = 0;
        _write_to_tm__FUc(tm_byte_temp);
    }
}

char _read_rrbyte_to_codeword__Fv(void)
{
    while (rr_cnt_shadow > 0) {
        if (encryption)
            rr_input_buf = _decrypt__FUc(*RR_READ++);
        else
            rr_input_buf = *RR_READ++;
        if (RR_READ > RR_TOPP)
            RR_READ = RR_BUFFER;
        rr_cnt_shadow--;
        RR_CNT--;
        rr_word_temp = (rr_input_buf << d_bit_ptr) | rr_word_temp;
        d_bit_ptr += 8;
        if (d_bit_ptr >= DC2) {
            cw_ready = rr_word_temp & DC2_mask;
            d_bit_ptr -= DC2;
            rr_word_temp = rr_input_buf >> (8 - d_bit_ptr);
            return 1;
        }
    }
    return 0;
}

void _write_to_dte__FUc(unsigned char c)
{
    *decomp_out_pntr_bak++ = c;
    decomp_out_cntr++;
}

/* start with the negotiated P1 (nodes) and P2 (longest string); P0 (dirs) is ignored */
void _raz__FUsT1T1(unsigned short dirs, unsigned short nodes, unsigned short longest)
{
    short cap;

    (void)dirs;
    N2 = nodes;
    N2_moins1 = nodes - 1;
    cap = 512;
    N1 = 9;
    for (; N2 > cap; cap *= 2)
        N1++;
    N5 = 259;
    N6 = 3;
    N7 = longest;
    decomp_out_max = 126 - longest;
    _init_coder__Fv();
    _init_decoder__Fv();
    if (encryption)
        _init_encrypt__Fv();
}

void _init_coder__Fv(void)
{
    short i;

    CC1 = N5;
    CC2 = 9;
    CC2_moins_8 = 1;
    CC2_moins_16 = -7;
    CC3 = 512;
    current_string_length = 0;
    c_bit_ptr = 0;
    nptr = 0;
    cw_ready = 0;
    tm_byte_temp = 0;
    last_node_created = 0;
    n_byte_in = 0;
    last_nb_out = 1024;
    n_of_bytes_in = 0;
    n_of_bytes_out = 0;
    n_codeword_out = 0;
    c_esc_char = 0;
    c_transparent = 1;
    end_of_string = 0;
    go_compressed = 0;
    go_transparent = 0;
    flush_fl = 0;
    flushing_coder_data = 0;
    if (encryption)
        stat_delay = 0;
    else
        stat_delay = 64;
    comp_in_cntr = 0;
    comp_in_cntr_bak = 0;
    c_symbol = common_buffer;
    d_symbol = c_symbol + NODES;
    c_parent = (unsigned short *)(c_symbol + 2 * NODES);
    c_dependant = (unsigned short *)(c_symbol + 4 * NODES);
    c_rbrother = (unsigned short *)(c_symbol + 6 * NODES);
    d_parent = (unsigned short *)(c_symbol + 8 * NODES);
    d_dependant = (unsigned short *)(c_symbol + 10 * NODES);
    d_rbrother = (unsigned short *)(c_symbol + 12 * NODES);
    for (i = 0; i <= N2_moins1; i++) {
        c_symbol[i] = 0;
        c_parent[i] = 0;
        c_dependant[i] = 0;
        c_rbrother[i] = 0;
    }
    for (i = N6; i < N5; i++)
        c_symbol[i] = i - N6;
}

void _init_decoder__Fv(void)
{
    short i;

    DC1 = N5;
    DC2 = 9;
    DC3 = 512;
    DC2_mask = 511;
    d_current_string_length = 0;
    d_nptr = 0;
    d_bit_ptr = 0;
    d_last_node_created = 0;
    rr_word_temp = 0;
    d_esc_char = 0;
    d_escape_mode = 0;
    d_transparent = 1;
    entering_decoder_tr_mode = 0;
    d_check_tree = 1;
    rr_input_buf = 0;
    decomp_out_cntr = 0;
    for (i = 0; i <= N2_moins1; i++) {
        d_symbol[i] = 0;
        d_parent[i] = 0;
        d_dependant[i] = 0;
        d_rbrother[i] = 0;
    }
    for (i = N6; i < N5; i++)
        d_symbol[i] = i - N6;
}

/* reset both ciphers, then feed 20 bytes, cycling through key_string, to the scramblers and
   cumulative keys */
void _init_encrypt__Fv(void)
{
    signed char i;
    signed char k;

    scram_q = 0;
    descram_q = 0;
    encryp_cnt = 3;
    decryp_cnt = 3;
    encrypt_cumul_key = 0;
    decrypt_cumul_key = 0;
    k = 0;
    for (i = 1; i <= 20; i++) {
        /* SDK bug: the test sees k before the increment, so key_string[8], one past the key, is read */
        if (k++ >= 8)
            k = 0;
        _descrambler__FUc(_scrambler__FUc(key_string[k]));
        encrypt_cumul_key += key_string[k];
        decrypt_cumul_key += key_string[k];
    }
}

unsigned char _encrypt__FUc(unsigned char c)
{
    if (++encryp_cnt >= 8)
        encryp_cnt = 0;
    encrypt_cumul_key += key_string[encryp_cnt];
    c = _scrambler__FUc(c) ^ encrypt_cumul_key;
    return c;
}

unsigned char _decrypt__FUc(unsigned char c)
{
    if (++decryp_cnt >= 8)
        decryp_cnt = 0;
    decrypt_cumul_key += key_string[decryp_cnt];
    c ^= decrypt_cumul_key;
    return _descrambler__FUc(c);
}

unsigned char _scrambler__FUc(unsigned char c)
{
    unsigned short a = scram_q >> 6;
    unsigned int b;

    b = a >> 3;
    c ^= b ^ a;
    scram_q = ((unsigned long)scram_q << 8) | c;
    return c;
}

unsigned char _descrambler__FUc(unsigned char c)
{
    unsigned short a = descram_q >> 6;
    unsigned int b;

    b = a >> 3;
    descram_q = ((unsigned long)descram_q << 8) | c;
    return a ^ b ^ c;
}
