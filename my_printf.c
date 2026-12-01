#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

static int print_char(char c)
{
    return write(1, &c, 1) == 1;
}

static int print_string(const char *str)
{
    int count = 0;

    if (str == NULL)
        str = "(null)";
    while (*str != '\0') {
        count += print_char(*str);
        str++;
    }
    return count;
}

static int print_number(unsigned long long n, unsigned int base)
{
    int count = 0;

    if (n >= base)
        count += print_number(n / base, base);
    count += print_char("0123456789abcdef"[n % base]);
    return count;
}

static int print_signed(int value)
{
    long long n = value;
    int count = 0;

    if (n < 0) {
        count += print_char('-');
        n = -n;
    }
    count += print_number(n, 10);
    return count;
}

static int handle_specifier(char c, va_list *args)
{
    switch (c) {
    case 'd':
    case 'i':
        return print_signed(va_arg(*args, int));
    case 'o':
        return print_number(va_arg(*args, unsigned int), 8);
    case 'u':
        return print_number(va_arg(*args, unsigned int), 10);
    case 'x':
        return print_number(va_arg(*args, unsigned int), 16);
    case 'c':
        return print_char(va_arg(*args, int));
    case 's':
        return print_string(va_arg(*args, char *));
    case 'p':
        return print_string("0x")
             + print_number((uintptr_t)va_arg(*args, void *), 16);
    case '%':
        return print_char('%');
    default:
        return print_char('%') + print_char(c);
    }
}

int my_printf(char * restrict format, ...)
{
    va_list args;
    int count = 0;
    int i = 0;

    if (format == NULL)
        return -1;
    va_start(args, format);
    while (format[i] != '\0') {
        if (format[i] == '%' && format[i + 1] != '\0') {
            i++;
            count += handle_specifier(format[i], &args);
        } else {
            count += print_char(format[i]);
        }
        i++;
    }
    va_end(args);
    return count;
}