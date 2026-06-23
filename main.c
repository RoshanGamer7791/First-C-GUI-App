// Created by Roshan on 23/06/2026.

#include <gtk/gtk.h>

typedef struct {
    GtkWidget *label;
} AppWidgets;

static void on_button_clicked(GtkButton *button, gpointer user_data) {
    AppWidgets *widgets = (AppWidgets *)user_data;
    char* greeting = g_strdup_printf("Hello, World!");
    gtk_label_set_text(GTK_LABEL(widgets->label), greeting);
    g_free(greeting);
}

static void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "First GTK app");
    gtk_window_set_default_size(GTK_WINDOW(window), 960, 480);

    AppWidgets *ui = g_new(AppWidgets, 1);

    ui->label = gtk_label_new("Click Button below");

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_margin_start(box, 15);
    gtk_widget_set_margin_end(box, 15);
    gtk_widget_set_margin_top(box, 15);
    gtk_widget_set_margin_bottom(box, 15);

    GtkWidget *btn = gtk_button_new_with_label("Press Me!");

    gtk_box_append(GTK_BOX(box), ui->label);
    gtk_box_append(GTK_BOX(box), btn);

    g_signal_connect(btn, "clicked", G_CALLBACK(on_button_clicked), ui);
    g_signal_connect_swapped(window, "destroy", G_CALLBACK(g_free), ui);

    gtk_window_set_child(GTK_WINDOW(window), box);
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("com.roshan.firstgtkapp", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}