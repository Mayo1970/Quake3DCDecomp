/* Hitachi SH C runtime (sh4nlfzn) float formatter under the print engine: %e, %f and %g text.
 * Zero runs still to be inserted in the text are left in sp. */

#define VA_ARG(ap, type) (*((ap) = ((unsigned long)((ap) + 4) & 3) ? (ap) + 8 : (ap) + 4, \
    (type *)(((unsigned long)((ap) - 4) & 3) ? (ap) - 8 : (ap) - 4)))

/* The print engine's directive; see fn_8c0c61f4. */
struct fn_spec {
    char flags;
    char padc;
    short s02;
    int width;
    int prec;
    int size;
    char *s1;
    char *s2;
    char *s3;
    int z1;
    int z2;
    int z3;
    int pad;
};

typedef unsigned long size_t;
size_t strlen(const char *s);
int fn_8c0ded44(double value, int digits, unsigned char *integer, int *scale, signed char *sign);
void fn_8c0dec14(const unsigned char *value, char *digits, int n);

static void fn_8c0d9de6(char *digits, int position);

void fn_8c0d96e8(char **ap, char *text, int conv, struct fn_spec *sp)
{
    double value;
    int scale;
    signed char sign;
    unsigned char magnitude[8];
    char digits[32];
    char *begin;
    char *lead;
    char *low;
    char *high;
    char *sign_end;
    char *end;
    char swap;
    char sign_flags;
    int status;
    int length;
    int count;
    int position;
    int exponent;
    int source;
    int skip;
    int i;
    int j;

    value = VA_ARG(*ap, float);
    if (0) { /* inferred: register choice */
        value = value * value;
    }
    if (sp->prec == -1) {
        sp->prec = 6;
    }
    begin = text;
    digits[0] = '0';
    if (value != 0.0) {
        status = fn_8c0ded44(value, 17, magnitude, &scale, &sign);
        if (status != 0) {
            *text = '\0';
            if (sp->prec > sp->width) {
                sp->pad = sp->prec;
            } else {
                sp->pad = sp->width;
            }
            switch (status) {
            case 1:
                sp->padc = '+';
                break;
            case -1:
                sp->padc = '-';
                break;
            default:
                sp->padc = '*';
                break;
            }
            return;
        }
        fn_8c0dec14(magnitude, digits + 1, 17);
    } else {
        sign = 1;
        digits[1] = '\0';
    }
    for (i = 1; digits[i] == '0'; i++) {
    }
    if (i > 1) {
        length = strlen(digits + i);
        scale += i - 1;
        for (j = 1; j <= length; j++, i++) {
            digits[j] = digits[i];
        }
        digits[j] = '\0';
    }
    length = strlen(lead = digits + 1);
    for (i = 0, high = lead + length - 1, low = lead; i < length / 2; i++) {
        swap = *low;
        *low = *high;
        *high = swap;
        high--;
        low++;
    }
    if (length == 0) {
        *lead = '0';
        length = 1;
        scale = 0;
    }
    if (conv == 'g' || conv == 'G') {
        sp->flags |= 32;
        exponent = scale + length - 1;
        if (exponent < -4 || exponent > sp->prec) {
            conv -= 'g' - 'e';
        } else {
            conv = 'f';
        }
    }
    if (sign == 1) {
        sign_flags = sp->flags & (8 | 16);
        switch (sign_flags) {
        case 8:
            *text++ = '+';
            break;
        case 16:
            *text++ = ' ';
            break;
        }
    } else {
        *text++ = '-';
    }
    sign_end = begin + 1;
    if (conv == 'f') {
        if (scale >= 0) {
            for (i = 0, low = lead; i < length; i++) {
                *text++ = *low++;
            }
            sp->s2 = text;
            sp->z2 = scale;
            count = 0;
            if ((!(sp->flags & 32) && sp->prec > 0) ||
                (sp->flags & 4)) {
                *text++ = '.';
                count++;
            }
            if (!(sp->flags & 32) ||
                ((sp->flags & 32) != 0 &&
                 (sp->flags & 4))) {
                sp->s3 = text;
                sp->z3 = sp->prec;
                count += sp->prec;
            }
            count += scale;
            count += length;
            if ((*begin == '+' || *begin == '-' || *begin == ' ') &&
                sp->width > count && sp->padc == '0') {
                sp->s1 = sign_end;
                sp->z1 = sp->width - count;
                sp->pad = 0;
            } else if (sp->width > count) {
                sp->pad = sp->width - count;
            } else {
                sp->pad = 0;
            }
        } else {
            scale += length;
            position = scale + sp->prec;
            if (position < length && position >= 0) {
                fn_8c0d9de6(digits, position + 1);
            }
            if (scale > 0) {
                if (digits[0] == '0') {
                    source = 1;
                    skip = 1;
                } else {
                    length++;
                    source = 0;
                    skip = 0;
                    scale++;
                }
                count = 0;
                while (scale > 0) {
                    *text++ = digits[source];
                    source++;
                    scale--;
                    count++;
                }
                *text++ = '.';
                count++;
                while (source - skip < length && sp->prec > 0) {
                    *text++ = digits[source++];
                    sp->prec--;
                    count++;
                }
                if (!(sp->flags & 32) ||
                    ((sp->flags & 32) != 0 &&
                     (sp->flags & 4))) {
                    count += sp->prec;
                    sp->s2 = text;
                    sp->z2 = sp->prec;
                } else if (text[-1] == '0') {
                    while (text[-1] == '0') {
                        text--;
                        count--;
                    }
                }
                if (!(sp->flags & 4) && text[-1] == '.' &&
                    (sp->z2 == 0 || (sp->flags & 32))) {
                    count = count - sp->z2 - 1;
                    text--;
                    sp->z2 = 0;
                    sp->s2 = begin;
                }
                if ((*begin == '+' || *begin == '-' || *begin == ' ') &&
                    sp->width > count && sp->padc == '0') {
                    sp->s1 = sign_end;
                    sp->z1 = sp->width - count;
                    sp->pad = 0;
                } else if (sp->width > count) {
                    sp->pad = sp->width - count;
                } else {
                    sp->pad = 0;
                }
                if (sp->s2 == begin) {
                    sp->s2 = sp->s1;
                }
            } else {
                if (digits[0] == '0') {
                    source = 1;
                    skip = 1;
                } else {
                    source = 0;
                    skip = 0;
                    scale++;
                    length++;
                }
                if (scale > 0) {
                    source = 1;
                    *text++ = digits[0];
                } else {
                    *text++ = '0';
                }
                count = 1;
                *text++ = '.';
                count++;
                if (scale < 0) {
                    sp->s2 = text;
                    if (sp->prec > -scale) {
                        sp->z2 = -scale;
                        count -= scale;
                    } else {
                        sp->z2 = sp->prec;
                        count += sp->prec;
                    }
                    sp->prec += scale;
                }
                while (source - skip < length && sp->prec > 0) {
                    *text++ = digits[source];
                    count++;
                    source++;
                    sp->prec--;
                }
                if (!(sp->flags & 32) ||
                    ((sp->flags & 32) != 0 &&
                     (sp->flags & 4))) {
                    if (sp->prec > 0) {
                        sp->s3 = text;
                        sp->z3 = sp->prec;
                        count += sp->prec;
                    }
                } else if (text[-1] == '0') {
                    while (text[-1] == '0') {
                        text--;
                        count--;
                    }
                }
                if (!(sp->flags & 4) && text[-1] == '.' &&
                    ((sp->z2 == 0 && sp->z3 == 0) ||
                     (sp->flags & 32))) {
                    count =
                        count - sp->z2 - sp->z3 - 1;
                    sp->z3 = 0;
                    sp->z2 = 0;
                    text--;
                    sp->s2 = begin;
                    sp->s3 = 0;
                }
                if ((*begin == '+' || *begin == '-' || *begin == ' ') &&
                    sp->width > count && sp->padc == '0') {
                    sp->s1 = sign_end;
                    sp->z1 = sp->width - count;
                    sp->pad = 0;
                } else if (sp->width > count) {
                    sp->pad = sp->width - count;
                } else {
                    sp->pad = 0;
                }
                if (sp->s2 == begin) {
                    sp->s2 = sp->s1;
                }
            }
        }
    } else {
        if (sp->prec + 1 < length) {
            fn_8c0d9de6(digits, sp->prec + 2);
        }
        if (digits[0] == '0') {
            skip = 1;
        } else {
            skip = 0;
            scale--;
            length++;
        }
        scale += length - skip;
        *text++ = digits[skip];
        count = 1;
        *text++ = '.';
        count++;
        source = skip + 1;
        while (source <= length && sp->prec > 0) {
            *text++ = digits[source];
            count++;
            source++;
            sp->prec--;
        }
        if (!(sp->flags & 32) || ((sp->flags & 32) != 0 &&
                                  (sp->flags & 4))) {
            sp->s2 = text;
            sp->z2 = sp->prec;
            count += sp->prec;
        } else if (text[-1] == '0') {
            while (text[-1] == '0') {
                text--;
                count--;
            }
        }
        if (!(sp->flags & 4) && text[-1] == '.' &&
            (sp->z2 == 0 || (sp->flags & 32))) {
            count = count - sp->z2 - 1;
            text--;
            sp->s2 = begin;
            sp->z2 = 0;
        }
        if (conv == 'e') {
            *text++ = 'e';
        } else {
            *text++ = 'E';
        }
        count++;
        if (scale >= 0) {
            *text++ = '+';
        } else {
            *text++ = '-';
            scale = -scale;
        }
        count++;
        if (scale >= 100) {
            text += 2;
            count += 3;
        } else {
            *text++ = '0';
            *text = '0';
            count += 2;
        }
        end = text + 1;
        while (scale > 0) {
            *text-- = (char)((scale % 10) + '0');
            scale = scale / 10;
        }
        text = end;
        if ((*begin == '+' || *begin == '-' || *begin == ' ') &&
            sp->width > count && sp->padc == '0') {
            sp->s1 = sign_end;
            sp->z1 = sp->width - count;
            sp->pad = 0;
        } else if (sp->width > count) {
            sp->pad = sp->width - count;
        } else {
            sp->pad = 0;
        }
        if (sp->s2 == begin) {
            sp->s2 = sp->s1;
        }
    }
    *text = '\0';
}

/* Round half up into digits[position - 1], judging by digits[position]; a carry can reach the spare '0' at
   digits[0]. */
static void fn_8c0d9de6(char *digits, int position)
{
    if (digits[position] > '4') {
        digits[position] = '0';
        position--;
        digits[position]++;
        for (; position > 0; position--) {
            if (digits[position] > '9') {
                digits[position] -= 10;
                *(digits + position - 1) += 1;
            }
        }
        if (digits[1] > '9') {
            digits[1] -= 10;
            digits[0]++;
        }
    }
}
