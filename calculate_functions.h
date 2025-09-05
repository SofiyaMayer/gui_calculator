#ifndef CALCULATE_FUNCTIONS_H
# define CALCULATE_FUNCTIONS_H

#include <stdlib.h>
#include <gtk/gtk.h>
#include <math.h>
double addition(double num_one, double num_two);
double substraction(double num_one, double num_two);
double multiplication(double num_one, double num_two);
double division(double num_one, double num_two);
char *calculate_result(GtkEntry *entry);

#endif
