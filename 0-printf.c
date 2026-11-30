
cd ~/holbertonschool-printf

cat > 0-printf.c <<'EOF'
#include <limits.h>
#include <stdarg.h>
#include <unistd.h>
#include "main.h"

/**
 * put_char - writes one character to standard output
 * @c: character to write
 *
 * Return: 1 on success, or -1 on failure
 */
static int put_char(char c)
{
	if (write(STDOUT_FILENO, &c, 1) != 1)
		return (-1);
	return (1);
}

/**
 * print_number - writes a signed integer
 * @n: number to write
 *
 * Return: number of characters written, or -1 on failure
 */
static int print_number(int n)
{
	char digits[sizeof(unsigned int) * CHAR_BIT];
	unsigned int number;
	int count = 0;
	int index = 0;
	int written;

	if (n < 0)
	{
		written = put_char('-');
		if (written == -1)
			return (-1);
		count += written;
		number = (unsigned int)(-(n + 1));
		number++;
	}
	else
	{
		number = (unsigned int)n;
	}

	do {
		digits[index] = '0' + (number % 10);
		index++;
		number /= 10;
	} while (number > 0);

	while (index > 0)
	{
		index--;
		written = put_char(digits[index]);
		if (written == -1)
			return (-1);
		count += written;
	}

	return (count);
}

/**
 * _printf - prints text using c, s, percent, d, and i conversions
 * @format: format string
 *
 * Return: number of characters printed, or -1 on failure
 */
int _printf(const char *format, ...)
{
	va_list args;
	const char *str;
	char c;
	int i;
	int count = 0;
	int written;

	if (format == NULL)
		return (-1);

	va_start(args, format);

	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] != '%')
		{
			written = put_char(format[i]);
			if (written == -1)
			{
				va_end(args);
				return (-1);
			}
			count += written;
			continue;
		}

		i++;
		if (format[i] == '\0')
		{
			written = put_char('%');
			if (written == -1)
			{
				va_end(args);
				return (-1);
			}
			count += written;
			break;
		}

		if (format[i] == 'c')
		{
			c = (char)va_arg(args, int);
			written = put_char(c);
		}
		else if (format[i] == 's')
		{
			str = va_arg(args, char *);
			if (str == NULL)
				str = "(null)";

			while (*str != '\0')
			{
				written = put_char(*str);
				if (written == -1)
				{
					va_end(args);
					return (-1);
				}
				count += written;
				str++;
			}
			continue;
		}
		else if (format[i] == '%')
		{
			written = put_char('%');
		}
		else if (format[i] == 'd' || format[i] == 'i')
		{
			written = print_number(va_arg(args, int));
		}
		else
		{
			written = put_char('%');
			if (written == -1)
			{
				va_end(args);
				return (-1);
			}
			count += written;
			written = put_char(format[i]);
		}

		if (written == -1)
		{
			va_end(args);
			return (-1);
		}
		count += written;
	}

	va_end(args);
	return (count);
}
