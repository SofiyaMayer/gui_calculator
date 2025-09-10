#include "calculate_functions.h"

// function tells in which order should proceed the operation
int precedence(char sign)
{
	if (sign == '+' || sign == '-')
		return (1);
	else if (sign == '*' || sign == '/' || sign == '%')
		return (2);
	else if (sign == '^')
		return (3);
	return (0);
}

// initializes top index in stack
void init(Stack *stack)
{
	stack->top_index = -1;
}

// checks if stack's top index is currently empty
int isEmpty(Stack *stack)
{
	return (stack->top_index == -1);
}

// returns current top_index in stack
char peek(Stack *stack)
{
	return (stack->data[stack->top_index]);
}

// pushes digit to the top of the stack
void push(Stack *stack, char digit)
{
	stack->top_index++;
	stack->data[stack->top_index] = digit;
}

// deletes a value from top of the stack and returns it
char pop(Stack *stack)
{
	char value;

	value = stack->data[stack->top_index];
	stack->top_index--;
	return (value);
}

// Transforms infix input expression to postfix format
void shuntingYard(char *infix, char *postfix)
{
	int 	i;
	int 	output_index;
	char	token;
	Stack 	stack;

	i = 0;
	output_index = 0;
	
	init (&stack);
	while (infix[i] != '\0')
	{
		token = infix[i];

		// Multi-digit number
		if (token >= '0' && token <= '9') {
			while (infix[i] >= '0' && infix[i] <= '9') {
				postfix[output_index++] = infix[i++];
			}
			postfix[output_index++] = ' ';
			i--; // needed because outer loop increments i
		}	
		else if (token == '+' || token == '-' || token == '*'
				|| token == '/' || token == '%')
		{
			while(!isEmpty(&stack) && precedence(peek(&stack)) >= precedence(token))
			{
				postfix[output_index] = pop(&stack);
				output_index++;
			}
			push(&stack, token);
		}
		i++;
	}

	// Pop remaining operators
	while (!isEmpty(&stack))
	{
		postfix[output_index++] = pop(&stack);
	}
	postfix[output_index] = '\0';
}

