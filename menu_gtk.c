#include <gtk/gtk.h>
#include <stdio.h>


void lancer(char *programme){
    char cmd[100];
#ifdef _WIN32
    sprintf(cmd, "%s.exe", programme);   
#else
    sprintf(cmd, "./%s", programme);      
#endif
    g_spawn_command_line_async(cmd, NULL);
}


void on_lancer(GtkWidget *w, gpointer d){
    lancer((char *)d);
}


void bouton(GtkWidget *box, char *texte, char *programme){
    GtkWidget *b = gtk_button_new_with_label(texte);
    g_signal_connect(b, "clicked", G_CALLBACK(on_lancer), programme);
    gtk_container_add(GTK_CONTAINER(box), b);
}

int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "Menu principal - Proprietaire");
    gtk_window_set_default_size(GTK_WINDOW(win), 350, 400);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 20);
    gtk_container_add(GTK_CONTAINER(win), box);

    gtk_container_add(GTK_CONTAINER(box), gtk_label_new("GESTION DE LA DISTRIBUTION DES RESSOURCES"));
    bouton(box, "Ressources",          "ressources");
    bouton(box, "Beneficiaires",       "beneficiaires");
    bouton(box, "Depots et livreurs",  "depots_livreurs");
    bouton(box, "Demandes",            "demandes");
    bouton(box, "Annulation",          "annulation");
    bouton(box, "Distribution",        "distribution");
    bouton(box, "Statistiques",        "stats");

    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}