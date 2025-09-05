#include <stdio.h>
#include <gtk/gtk.h>

// we need a program that makes addition, multiplication, division and subtextaction

double addition(double num_one, double num_two)
{
	double result;

	result = num_one + num_two;
	return (result);
}

double substraction(double num_one, double num_two)
{
	double result;

	result = num_one - num_two;
	return (result);
}

double multiplication(double num_one, double num_two)
{
	double result;

	result = num_one * num_two;
	return (result);
}

double division(double num_one, double num_two)
{
	double result;

	result = num_one / num_two;
	return (result);
}

char *calculate_result(GtkEntry *entry)
{
	int 		i;
	double 		num_one;
	double 		num_two;
	double		result;
	char		*result_str;
	const char 	*text;
	char		sign;

	i = 0;
	text = gtk_entry_get_text(entry);
	num_one = atof(text);
	while ((*text >= '0' && *text <= '9') || (*text == '.' || *text == 'e' || *text == 'E'))
		text++;
	while (*text == ' ')
		text++;
	if (*text == '+' || *text == '-' || *text == '*' || *text == '/')
	{
		sign = *text;
		text++;
	}
	while (*text == ' ')
		text++;
	while (*text == '(')
		text++;
	while (!((*text >= '0' && *text <= '9') || (*text == '.' || *text == 'e' || *text == 'E' || *text == '-')))
		text++;
	num_two = atof(text);
	while (*text == ')')
		text++;
	if (sign == '+')
		result = addition(num_one, num_two);
	else if (sign == '-')
		result = substraction(num_one, num_two);
	else if (sign == '*')
		result = multiplication(num_one, num_two);
	else if (sign == '/' && num_two == 0.0)
	{
		result_str = g_strdup_printf("Error");
		return (result_str);
	}
	else if (sign == '/')
		result = division(num_one, num_two);
	result_str = g_strdup_printf("%f", result);
	return (result_str);
}
