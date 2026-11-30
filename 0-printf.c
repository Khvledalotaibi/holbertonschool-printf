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
 * _printf - prints text using c, s, and percent conversions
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
	int count;
	int written;

	if (format == NULL)
		return (-1);

	count = 0;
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
			if (written == -1)
			{
				va_end(args);
				return (-1);
			}
			count += written;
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
		}
		else if (format[i] == '%')
		{
			written = put_char('%');
			if (written == -1)
			{
				va_end(args);
				return (-1);
			}
			count += written;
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
			if (written == -1)
			{
				va_end(args);
				return (-1);
			}
			count += written;
		}
	}

	va_end(args);
	return (count);
}
