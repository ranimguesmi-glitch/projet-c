#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define F_RES "ressources.txt"
#define F_BEN "beneficiaires.txt"
#define F_DEM "demandes.txt"

/* =====================================================
   RESSOURCES (fichier ressources.txt)
   ===================================================== */

typedef struct Ressource{
    int id;
    char nom[50];
    int stock;
    struct Ressource *next;
}Ressource;

Ressource *tete_res = NULL;

void liberer_res(void){
    while(tete_res){
        Ressource *p = tete_res;
        tete_res = tete_res->next;
        free(p);
    }
}

/// recharge TOUJOURS la liste depuis le fichier (pour avoir le stock actuel)
void charger_res(void){
    liberer_res();
    FILE *f = fopen(F_RES, "r");
    if(f == NULL) return;
    int id, stock;
    char nom[50];
    Ressource *dernier = NULL;
    while(fscanf(f, "%d|%49[^|]|%d\n", &id, nom, &stock) == 3){
        Ressource *r = malloc(sizeof(Ressource));
        r->id = id;
        strcpy(r->nom, nom);
        r->stock = stock;
        r->next = NULL;
        if(dernier == NULL) tete_res = r;
        else dernier->next = r;
        dernier = r;
    }
    fclose(f);
}

void sauvegarder_res(void){
    FILE *f = fopen(F_RES, "w");
    if(f == NULL) return;
    for(Ressource *r = tete_res; r; r = r->next){
        fprintf(f, "%d|%s|%d\n", r->id, r->nom, r->stock);
    }
    fclose(f);
}

Ressource *res_trouver(int id){
    for(Ressource *r = tete_res; r; r = r->next){
        if(r->id == id) return r;
    }
    return NULL;
}

/* =====================================================
   BENEFICIAIRES (fichier beneficiaires.txt)
   ===================================================== */

/// retourne 1 si le beneficiaire existe (et copie son nom), sinon 0
int benef_nom(int id, char nom[]){
    FILE *f = fopen(F_BEN, "r");
    if(f == NULL) return 0;
    int i;
    char n[50];
    while(fscanf(f, "%d|%49[^\n]\n", &i, n) == 2){
        if(i == id){
            strcpy(nom, n);
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

/* =====================================================
   DEMANDES TRAITEES (fichier demandes.txt)
   ===================================================== */

typedef struct Traite{
    char benef[50];
    char res[50];
    int qte;
    int etat;              // 1 = confirme, 0 = refuse (stock insuffisant)
    struct Traite *next;
}Traite;

Traite *dem_tete = NULL, *dem_queue = NULL;

void dem_ajouter(const char *benef, const char *res, int qte, int etat){
    Traite *t = malloc(sizeof(Traite));
    strncpy(t->benef, benef, 49); t->benef[49] = '\0';
    strncpy(t->res,   res,   49); t->res[49]   = '\0';
    t->qte = qte;
    t->etat = etat;
    t->next = NULL;
    if(dem_queue == NULL) dem_tete = t;
    else dem_queue->next = t;
    dem_queue = t;
}

void dem_sauvegarder(void){
    FILE *f = fopen(F_DEM, "w");
    if(f == NULL) return;
    for(Traite *t = dem_tete; t; t = t->next){
        fprintf(f, "%s|%s|%d|%d\n", t->benef, t->res, t->qte, t->etat);
    }
    fclose(f);
}

void dem_charger(void){
    FILE *f = fopen(F_DEM, "r");
    if(f == NULL) return;
    char b[50], r[50];
    int q, e;
    while(fscanf(f, "%49[^|]|%49[^|]|%d|%d\n", b, r, &q, &e) == 4){
        dem_ajouter(b, r, q, e);
    }
    fclose(f);
}

/* =====================================================
   INTERFACE GTK
   ===================================================== */

GtkWidget *e_ben, *e_res, *e_qte, *label, *grille;

void afficher(void){
    gtk_container_foreach(GTK_CONTAINER(grille), (GtkCallback)gtk_widget_destroy, NULL);
    char *titres[] = {"Beneficiaire", "Commande", "Etat"};
    for(int i = 0; i < 3; i++){
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(titres[i]), i, 0, 1, 1);
    }
    int ligne = 1;
    char cmd[120];

    for(Traite *t = dem_tete; t; t = t->next){
        sprintf(cmd, "%d x %s", t->qte, t->res);
        const char *etat = (t->etat == 1) ? "Confirme" : "Refuse : stock insuffisant";
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(t->benef), 0, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(cmd),      1, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(etat),     2, ligne, 1, 1);
        ligne++;
    }
    gtk_widget_show_all(grille);
}

/// ajoute la demande ET la traite directement
void on_ajouter(GtkWidget *w, gpointer d){
    int b = atoi(gtk_entry_get_text(GTK_ENTRY(e_ben)));
    int r = atoi(gtk_entry_get_text(GTK_ENTRY(e_res)));
    int q = atoi(gtk_entry_get_text(GTK_ENTRY(e_qte)));
    char nomb[50];

    if(b <= 0 || r <= 0 || q <= 0){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : donnees invalides");
        return;
    }
    if(benef_nom(b, nomb) == 0){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : beneficiaire introuvable");
        return;
    }
    charger_res();                          // stock ACTUEL lu dans le fichier
    Ressource *res = res_trouver(r);
    if(res == NULL){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : ressource introuvable");
        return;
    }

    if(res->stock < q){                     // DEPASSEMENT DE STOCK : on refuse
        dem_ajouter(nomb, res->nom, q, 0);
        gtk_label_set_text(GTK_LABEL(label), "Refuse : stock insuffisant");
    }
    else{
        res->stock -= q;                    // on retire la quantite du stock
        sauvegarder_res();
        dem_ajouter(nomb, res->nom, q, 1);
        gtk_label_set_text(GTK_LABEL(label), "Confirme");
    }
    dem_sauvegarder();

    gtk_entry_set_text(GTK_ENTRY(e_ben), "");
    gtk_entry_set_text(GTK_ENTRY(e_res), "");
    gtk_entry_set_text(GTK_ENTRY(e_qte), "");
    afficher();
}

int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);
    dem_charger();

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "Gestion des demandes");
    gtk_window_set_default_size(GTK_WINDOW(win), 450, 350);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(win), box);

    e_ben = gtk_entry_new();  gtk_entry_set_placeholder_text(GTK_ENTRY(e_ben), "ID beneficiaire");
    e_res = gtk_entry_new();  gtk_entry_set_placeholder_text(GTK_ENTRY(e_res), "ID ressource");
    e_qte = gtk_entry_new();  gtk_entry_set_placeholder_text(GTK_ENTRY(e_qte), "Quantite");

    GtkWidget *b1 = gtk_button_new_with_label("Ajouter");
    g_signal_connect(b1, "clicked", G_CALLBACK(on_ajouter), NULL);

    grille = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(grille), 30);
    label = gtk_label_new("");

    gtk_container_add(GTK_CONTAINER(box), e_ben);
    gtk_container_add(GTK_CONTAINER(box), e_res);
    gtk_container_add(GTK_CONTAINER(box), e_qte);
    gtk_container_add(GTK_CONTAINER(box), b1);
    gtk_container_add(GTK_CONTAINER(box), grille);
    gtk_container_add(GTK_CONTAINER(box), label);

    afficher();
    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}