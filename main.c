#include "calculate_functions.h"

void destroy(GtkWidget *widget, gpointer data)
{
	gtk_main_quit();
}

void on_button_clicked(GtkWidget *widget, gpointer data)
{
	GtkEntry 	*entry;
	const char 	*label;
	const char 	*infix;
	char		postfix[256];
	char		new_text[256];
	double		result;
	char		*result_str;

	entry = GTK_ENTRY(data);
	infix = gtk_entry_get_text(entry);
	label = gtk_button_get_label(GTK_BUTTON(widget));
	if (strcmp(label, "C") == 0)
	{
		gtk_entry_set_text(entry, "");
		return ;
	}
	else if (strcmp(label, "=") == 0)
	{
		shuntingYard((char *)infix, postfix);
		result = calculate(postfix);
		result_str = g_malloc(64 * sizeof(char));
		snprintf(result_str, 64, "%f", result);
		gtk_entry_set_text(GTK_ENTRY(entry), result_str);
		g_free(result_str);
		return ;
	}
	else if (strcmp(label, "sqrt") == 0)
	{
		double value = atof(infix);
		double sqrt_result = sqrt(value);
		result_str = g_strdup_printf("%f", sqrt_result);
		gtk_entry_set_text(entry, result_str);
		g_free(result_str);
		return ;
	}
	snprintf(new_text, sizeof(new_text), "%s%s", infix, label);
	gtk_entry_set_text(entry, new_text);
}

int main(int argc, char *argv[])
{
	GtkWidget 	*window;
	GtkWidget	*vertical_box;
	GtkWidget 	*entry;
	GtkWidget 	*buttons_grid;
	GtkWidget	*button;
	char		*labels[5][4] = 
	{
			{"C","(",")","="},
			{"7","8","9","/"},
			{"4","5","6","*"},
			{"1","2","3","-"},
			{"0",".","sqrt","+"}
	};

	gtk_init(&argc, &argv);
	// make a window with title calculator, size set to 300x400
	window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
	gtk_window_set_title(GTK_WINDOW(window), "Calculator");
	gtk_window_set_default_size(GTK_WINDOW(window), 300, 400);
	g_signal_connect (window, "destroy",
			G_CALLBACK (destroy),
			NULL);
	// make vertical box, that contains entry, buttons buttons_grid and result
	vertical_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
	gtk_container_add(GTK_CONTAINER(window), vertical_box);
	entry = gtk_entry_new();
	gtk_box_pack_start(GTK_BOX(vertical_box), entry, FALSE, FALSE, 5);
	buttons_grid = gtk_grid_new();
	gtk_grid_set_row_spacing(GTK_GRID(buttons_grid), 5);
	gtk_grid_set_column_spacing(GTK_GRID(buttons_grid), 5);
	// make buttons according to labels array
	for (int row = 0; row < 5; row++)
	{
		for (int col = 0; col < 4; col++)
		{
			button = gtk_button_new_with_label(labels[row][col]);
			gtk_grid_attach(GTK_GRID(buttons_grid), button, col, row, 1, 1);
			g_signal_connect(button, "clicked", G_CALLBACK(on_button_clicked), entry);
			gtk_widget_set_hexpand(button, TRUE);
			gtk_widget_set_vexpand(button, TRUE);
		}
	}
	gtk_box_pack_start(GTK_BOX(vertical_box), buttons_grid, TRUE, TRUE, 5);
	gtk_widget_show_all(window);
	gtk_main();
	return (0);
}
