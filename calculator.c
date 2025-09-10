#include "calculate_functions.h"

void initNum(NumStack *stack)
{
	stack->top_index = -1;
}

void pushNum(NumStack *stack, double number)
{
	stack->top_index++;
	stack->data[stack->top_index] = number;
}

double popNum(NumStack *stack)
{
	double result;
	
	result = stack->data[stack->top_index];
	stack->top_index--;
	return (result);
}

double calculate(const char *postfix)
{
	int 		i;
	double 		number;
	double		result;
	double 		a;
	double 		b;
	NumStack 	stack;
	
	i = 0;
	initNum(&stack);
	while (postfix[i] != '\0')
	{
		if (postfix[i] >= '0' && postfix[i] <= '9')
		{
			number = atof(&postfix[i]);
			pushNum(&stack, number);
			while (postfix[i] >= '0' && postfix[i] <= '9')
				i++;
		}
		else if (postfix[i] == '+' || postfix[i] == '-' || postfix[i] == '*' || postfix[i] == '/' || postfix[i] == '%')
		{
			b = popNum(&stack);
			a = popNum(&stack);

			switch(postfix[i])
			{
				case '+': pushNum(&stack, a + b); break;
				case '-': pushNum(&stack, a - b); break;
				case '*': pushNum(&stack, a * b); break;
				case '/': pushNum(&stack, a / b); break;
				case '%': pushNum(&stack, fmod(a,b)); break;
			}
		}
		i++;
	}
	result = popNum(&stack);
	return (result);
}
