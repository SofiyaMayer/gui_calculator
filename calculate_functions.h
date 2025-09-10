#ifndef CALCULATE_FUNCTIONS_H
#define CALCULATE_FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <gtk/gtk.h>

// --- Stack for operators (characters) ---
typedef struct stack
{
    char data[100];
    int top_index;
} Stack;

// --- Stack for numbers (doubles) ---
typedef struct
{
    double data[100];
    int top_index;
} NumStack;

// --- Functions for operator stack (Stack) ---
int precedence(char sign);            // Return precedence of operator
void init(Stack *stack);              // Initialize operator stack
int isEmpty(Stack *stack);            // Check if operator stack is empty
char peek(Stack *stack);              // Return top element without removing
void push(Stack *stack, char digit);  // Push operator to stack
char pop(Stack *stack);               // Pop operator from stack
void shuntingYard(char *infix, char *postfix); // Convert infix to postfix

// --- Functions for number stack (NumStack) ---
void initNum(NumStack *stack);              // Initialize number stack
void pushNum(NumStack *stack, double num);  // Push number to stack
double popNum(NumStack *stack);             // Pop number from stack
double calculate(const char *postfix);              // Evaluate postfix expression

#endif
