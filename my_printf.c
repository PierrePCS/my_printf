#include <limits.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

int put_char(char c)
{
    return (write(1, &c, 1) == 1) ? 1 : -1;
}

int put_str(const char *s)
{
    int len = 0;

    if (!s)
        s = "(null)";
    while (s[len])
        len++;
    if (len > 0 && write(1, s, len) != len)
        return -1;
    return len;
}

int put_base(unsigned long long n, unsigned int base, int neg)
{
    unsigned long long tmp = n;
    int len = neg + (n == 0);
    char *buf;
    int i;

    while (tmp > 0 && ++len)
        tmp /= base;
    buf = malloc((size_t)len);
    if (!buf)
        return -1;
    i = len - 1;
    if (n == 0)
        buf[i] = '0';
    while (n > 0) {
        buf[i--] = "0123456789abcdef"[n % base];
        n /= base;
    }
    if (neg)
        buf[0] = '-';
    i = (write(1, buf, len) == len) ? len : -1;
    free(buf);
    return i;
}

int handle_format(char c, va_list *ap)
{
    long long v;
    int n;

    switch (c) {
    case 'd':
    case 'i':
        v = va_arg(*ap, int);
        return (v < 0) ? put_base(-v, 10, 1) : put_base(v, 10, 0);
    case 'o':
        return put_base(va_arg(*ap, unsigned int), 8, 0);
    case 'u':
        return put_base(va_arg(*ap, unsigned int), 10, 0);
    case 'x':
        return put_base(va_arg(*ap, unsigned int), 16, 0);
    case 'c':
        return put_char((char)(unsigned char)va_arg(*ap, int));
    case 's':
        return put_str(va_arg(*ap, char *));
    case 'p':
        if (put_str("0x") < 0)
            return -1;
        n = put_base((uintptr_t)va_arg(*ap, void *), 16, 0);
        return (n < 0) ? -1 : n + 2;
    case '%':
        return put_char('%');
    default:
        return (put_char('%') < 0 || put_char(c) < 0) ? -1 : 2;
    }
}

int my_printf(char * restrict format, ...)
{
    va_list ap;
    int total = 0;
    int step;
    int i = 0;

    if (!format)
        return -1;
    va_start(ap, format);
    while (format[i]) {
        if (format[i] == '%' && format[i + 1])
            step = handle_format(format[++i], &ap);
        else
            step = put_char(format[i]);
        if (step < 0) {
            va_end(ap);
            return -1;
        }
        total += step;
        i++;
    }
    va_end(ap);
    return total;
}

int str_eq(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

long long parse_int(const char *s)
{
    long long res = 0;
    int sign = (*s == '-') ? -1 : 1;

    if (*s == '-')
        s++;
    while (*s >= '0' && *s <= '9')
        res = res * 10 + (*s++ - '0');
    return res * sign;
}

int read_line(char *buf, int size)
{
    int i = 0;
    char c = 0;
    ssize_t r = 0;

    while (i < size - 1 && (r = read(0, &c, 1)) > 0 && c != '\n') {
        if (c != '\r')
            buf[i++] = c;
    }
    buf[i] = '\0';
    return (r <= 0 && i == 0) ? -1 : i;
}

int main(void)
{
    char line[256];
    char *arg;
    int n;

    while ((n = read_line(line, sizeof(line))) >= 0 && !str_eq(line, "q")) {
        if (n >= 3 && line[0] == '%' && line[2] == ' ') {
            line[2] = '\0';
            arg = line + 3;
            if (line[1] == 'd' || line[1] == 'i' || line[1] == 'c')
                my_printf(line, (int)parse_int(arg));
            else if (line[1] == 'o' || line[1] == 'u' || line[1] == 'x')
                my_printf(line, (unsigned int)parse_int(arg));
            else if (line[1] == 's')
                my_printf(line, str_eq(arg, "NULL") ? NULL : arg);
            else if (line[1] == 'p')
                my_printf(line, str_eq(arg, "NULL") ? NULL : (void *)arg);
            else
                my_printf(line);
        } else {
            my_printf(line);
        }
        my_printf("\n");
    }
    return 0;
}
