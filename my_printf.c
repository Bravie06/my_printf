#include <unistd.h>
#include <stdarg.h>
#include <limits.h>

static int put_str(const char *str) {
    if (str == NULL)
        return write(1, "(null)", 6);

    int len = 0;
    while (str[len] != '\0')
        len++;
    return write(1, str, len);
}

static int put_char(char c) {
    return write(1, &c, 1);
}

static int print_unsigned_long(unsigned long n, int base, int uppercase) {
    char buffer[64];
    int i = 63;

    if (n == 0)
        return put_char('0');

    buffer[i] = '\0';
    while (n > 0) {
        i--;
        int rem = n % base;
        if (rem < 10)
            buffer[i] = rem + '0';
        else
            buffer[i] = rem + (uppercase ? 'A' : 'a') - 10;
        n /= base;
    }
    return put_str(&buffer[i]);
}

int my_printf(char *restrict format, ...) {
    va_list args;
    va_start(args, format);
    int total_chars = 0;

    while (*format) {
        if (*format == '%') {
            format++;
            switch (*format) {
                case 'c': {
                    char c = (char)va_arg(args, int);
                    total_chars += put_char(c);
                    break;
                }
                case 's': {
                    char *s = va_arg(args, char *);
                    total_chars += put_str(s);
                    break;
                }
                case 'd': {
                    int n = va_arg(args, int);
                    if (n < 0) {
                        total_chars += put_char('-');
                        if (n == INT_MIN)
                            total_chars += print_unsigned_long((unsigned long)INT_MAX + 1, 10, 0);
                        else
                            total_chars += print_unsigned_long(-n, 10, 0);
                    } else {
                        total_chars += print_unsigned_long(n, 10, 0);
                    }
                    break;
                }
                case 'u': {
                    unsigned int u = va_arg(args, unsigned int);
                    total_chars += print_unsigned_long(u, 10, 0);
                    break;
                }
                case 'o': {
                    unsigned int o = va_arg(args, unsigned int);
                    total_chars += print_unsigned_long(o, 8, 0);
                    break;
                }
                case 'x': {
                    unsigned int x = va_arg(args, unsigned int);
                    total_chars += print_unsigned_long(x, 16, 1);
                    break;
                }
                case 'p': {
                    void *p = va_arg(args, void *);
                    total_chars += put_str("0x");
                    total_chars += print_unsigned_long((unsigned long)p, 16, 0);
                    break;
                }
                case '%': {
                    total_chars += put_char('%');
                    break;
                }
                default:
                    total_chars += put_char('%');
                    total_chars += put_char(*format);
                    break;
            }
        } else {
            total_chars += put_char(*format);
        }
        format++;
    }

    va_end(args);
    return total_chars;
}
