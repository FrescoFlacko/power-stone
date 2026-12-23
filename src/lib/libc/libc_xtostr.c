/* @unit 0c0eda64-0c0ee1cc @fill 00 -fpu=mixed -nosize */
/* C runtime output conversion: the double formatter under %e, %f and %g, and its
   digit rounding. The structure follows the Sonic Adventure decompilation's
   _xtostr.c, checked against this ROM. */
typedef unsigned int u32;

/* FormatSpec flags */
enum {
    LEFT = 2,
    ALTERNATE = 4,
    PLUS = 8,
    SPACE = 16,
    GENERAL = 32 /* %g or %G, set here */
};

/* why xti gives no digits */
enum { MINUS_INFINITY = -1, FINITE, PLUS_INFINITY };

/* a directive and the zeros and padding its text needs */
typedef struct {
    char flags;
    char pad;
    short unused2;
    int width;
    int precision;
    int length;
    char *prefix_end;
    char *text;
    char *suffix;
    int prefix_zeros;
    int zeros;
    int suffix_zeros;
    int spaces;
} FormatSpec;

#define va_arg(ap, type)                                                       \
    ((ap) = (int)((ap) + sizeof(type)) % 4U                                    \
                ? (ap) + (((sizeof(type) / 4U) + 1U) * 4U)                     \
                : (ap) + sizeof(type),                                         \
     *(type *)((int)((ap) - sizeof(type)) % 4U                                 \
                   ? (ap) - (((sizeof(type) / 4U) + 1U) * 4U)                  \
                   : (ap) - sizeof(type)))

extern u32 strlen(const char *text);
extern int _xti(long double value, int digits, unsigned char *integer, int *scale, signed char *sign);
extern void its(const unsigned char *value, char *digits, int n);
void _xtostr_round_digits(char *digits, int position);

void _xtostr(char **arguments, char *text, int conversion,
             FormatSpec *parts)
{
    long double value;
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

    value = va_arg(*arguments, float);
    if (0) {
        value = value * value;
    }
    if (parts->precision == -1) {
        parts->precision = 6;
    }
    begin = text;
    digits[0] = '0';
    if (value != 0.0) {
        status = _xti(value, 17, magnitude, &scale, &sign);
        if (status != 0) {
            *text = '\0';
            if (parts->precision > parts->width) {
                parts->spaces = parts->precision;
            } else {
                parts->spaces = parts->width;
            }
            switch (status) {
            case 1:
                parts->pad = '+';
                break;
            case -1:
                parts->pad = '-';
                break;
            default:
                parts->pad = '*';
                break;
            }
            return;
        }
        its(magnitude, digits + 1, 17);
    } else {
        sign = 1;
        digits[1] = '\0';
    }
    /* _its writes the digits least significant first, so these are the low
     * zeros */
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
    if (conversion == 'g' || conversion == 'G') {
        parts->flags |= GENERAL;
        exponent = scale + length - 1;
        if (exponent < -4 || exponent > parts->precision) {
            conversion -= 2;
        } else {
            conversion = 'f';
        }
    }
    if (sign == 1) {
        sign_flags = parts->flags & (PLUS | SPACE);
        switch (sign_flags) {
        case PLUS:
            *text++ = '+';
            break;
        case SPACE:
            *text++ = ' ';
            break;
        }
    } else {
        *text++ = '-';
    }
    /* count measures the text against the width, leaving out a sign or
     * space, which ends at sign_end */
    sign_end = begin + 1;
    if (conversion == 'f') {
        if (scale >= 0) {
            for (i = 0, low = lead; i < length; i++) {
                *text++ = *low++;
            }
            parts->text = text;
            parts->zeros = scale;
            count = 0;
            if ((!(parts->flags & GENERAL) && parts->precision > 0) ||
                (parts->flags & ALTERNATE)) {
                *text++ = '.';
                count++;
            }
            if (!(parts->flags & GENERAL) ||
                ((parts->flags & GENERAL) != 0 &&
                 (parts->flags & ALTERNATE))) {
                parts->suffix = text;
                parts->suffix_zeros = parts->precision;
                count += parts->precision;
            }
            count += scale;
            count += length;
            if ((*begin == '+' || *begin == '-' || *begin == ' ') &&
                parts->width > count && parts->pad == '0') {
                parts->prefix_end = sign_end;
                parts->prefix_zeros = parts->width - count;
                parts->spaces = 0;
            } else if (parts->width > count) {
                parts->spaces = parts->width - count;
            } else {
                parts->spaces = 0;
            }
        } else {
            scale += length;
            position = scale + parts->precision;
            if (position < length && position >= 0) {
                _xtostr_round_digits(digits, position + 1);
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
                while (source - skip < length && parts->precision > 0) {
                    *text++ = digits[source++];
                    parts->precision--;
                    count++;
                }
                if (!(parts->flags & GENERAL) ||
                    ((parts->flags & GENERAL) != 0 &&
                     (parts->flags & ALTERNATE))) {
                    count += parts->precision;
                    parts->text = text;
                    parts->zeros = parts->precision;
                } else if (text[-1] == '0') {
                    while (text[-1] == '0') {
                        text--;
                        count--;
                    }
                }
                if (!(parts->flags & ALTERNATE) && text[-1] == '.' &&
                    (parts->zeros == 0 || (parts->flags & GENERAL))) {
                    count = count - parts->zeros - 1;
                    text--;
                    parts->zeros = 0;
                    parts->text = begin;
                }
                if ((*begin == '+' || *begin == '-' || *begin == ' ') &&
                    parts->width > count && parts->pad == '0') {
                    parts->prefix_end = sign_end;
                    parts->prefix_zeros = parts->width - count;
                    parts->spaces = 0;
                } else if (parts->width > count) {
                    parts->spaces = parts->width - count;
                } else {
                    parts->spaces = 0;
                }
                if (parts->text == begin) {
                    parts->text = parts->prefix_end;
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
                    parts->text = text;
                    if (parts->precision > -scale) {
                        parts->zeros = -scale;
                        count -= scale;
                    } else {
                        parts->zeros = parts->precision;
                        count += parts->precision;
                    }
                    parts->precision += scale;
                }
                while (source - skip < length && parts->precision > 0) {
                    *text++ = digits[source];
                    count++;
                    source++;
                    parts->precision--;
                }
                if (!(parts->flags & GENERAL) ||
                    ((parts->flags & GENERAL) != 0 &&
                     (parts->flags & ALTERNATE))) {
                    if (parts->precision > 0) {
                        parts->suffix = text;
                        parts->suffix_zeros = parts->precision;
                        count += parts->precision;
                    }
                } else if (text[-1] == '0') {
                    while (text[-1] == '0') {
                        text--;
                        count--;
                    }
                }
                if (!(parts->flags & ALTERNATE) && text[-1] == '.' &&
                    ((parts->zeros == 0 && parts->suffix_zeros == 0) ||
                     (parts->flags & GENERAL))) {
                    count =
                        count - parts->zeros - parts->suffix_zeros - 1;
                    parts->suffix_zeros = 0;
                    parts->zeros = 0;
                    text--;
                    parts->text = begin;
                    parts->suffix = 0;
                }
                if ((*begin == '+' || *begin == '-' || *begin == ' ') &&
                    parts->width > count && parts->pad == '0') {
                    parts->prefix_end = sign_end;
                    parts->prefix_zeros = parts->width - count;
                    parts->spaces = 0;
                } else if (parts->width > count) {
                    parts->spaces = parts->width - count;
                } else {
                    parts->spaces = 0;
                }
                if (parts->text == begin) {
                    parts->text = parts->prefix_end;
                }
            }
        }
    } else {
        if (parts->precision + 1 < length) {
            _xtostr_round_digits(digits, parts->precision + 2);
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
        source = skip;
        count = 1;
        if (0) {
            count = skip;
        }
        source++;
        count++;
        *text++ = '.';
        while (source <= length && parts->precision > 0) {
            *text++ = digits[source];
            count++;
            source++;
            parts->precision--;
        }
        if (!(parts->flags & GENERAL) || ((parts->flags & GENERAL) != 0 &&
                                          (parts->flags & ALTERNATE))) {
            parts->text = text;
            parts->zeros = parts->precision;
            count += parts->precision;
        } else if (text[-1] == '0') {
            while (text[-1] == '0') {
                text--;
                count--;
            }
        }
        if (!(parts->flags & ALTERNATE) && text[-1] == '.' &&
            (parts->zeros == 0 || (parts->flags & GENERAL))) {
            count = count - parts->zeros - 1;
            text--;
            parts->text = begin;
            parts->zeros = 0;
        }
        if (conversion == 'e') {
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
        /* text is at the exponent's last place */
        end = text + 1;
        while (scale > 0) {
            *text-- = (scale % 10) + '0';
            scale = scale / 10;
        }
        text = end;
        if ((*begin == '+' || *begin == '-' || *begin == ' ') &&
            parts->width > count && parts->pad == '0') {
            parts->prefix_end = sign_end;
            parts->prefix_zeros = parts->width - count;
            parts->spaces = 0;
        } else if (parts->width > count) {
            parts->spaces = parts->width - count;
        } else {
            parts->spaces = 0;
        }
        if (parts->text == begin) {
            parts->text = parts->prefix_end;
        }
    }
    *text = '\0';
}

/* round half up at digits[position], the first digit dropped, carrying as far
 * as digits[0] */
void _xtostr_round_digits(char *digits, int position)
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
