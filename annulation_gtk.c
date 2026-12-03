#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define F_RES "ressources.txt"
#define F_BEN "beneficiaires.txt"
#define F_DEM "demandes.txt"
#define F_OPS "operations.txt"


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


int beneficiaire_nom(int id, char nom[]){
    FILE *f = fopen(F_BEN, "r");
    if(f == NULL) return 0;
    int i;
    char n[50], ligne[500];
    while(fgets(ligne, sizeof(ligne), f)){
        if(sscanf(ligne, "%d|%49[^|\n]", &i, n) == 2 && i == id){
            strcpy(nom, n);
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}


typedef struct Operation{
    int id_ben;               
    int id_res;                
    int qte;                  
    struct Operation *next;    
}Operation;

Operation *liste = NULL;      


void liberer_liste(void){
    while(liste){
        Operation *p = liste;
        liste = liste->next;
        free(p);
    }
}

void ajouter_fin(int id_ben, int id_res, int qte){
    Operation *o = malloc(sizeof(Operation));
    o->id_ben = id_ben;
    o->id_res = id_res;
    o->qte = qte;
    o->next = NULL;
    if(liste == NULL){
        liste = o;
    }
    else{
        Operation *p = liste;
        while(p->next) p = p->next;
        p->next = o;
    }
}


void charger_liste(void){
    liberer_liste();
    FILE *f = fopen(F_OPS, "r");
    if(f == NULL) return;
    int b, r, q;
    while(fscanf(f, "%d|%d|%d\n", &b, &r, &q) == 3){
        ajouter_fin(b, r, q);
    }
    fclose(f);
}


void sauvegarder_liste(void){
    FILE *f = fopen(F_OPS, "w");
    if(f == NULL) return;
    for(Operation *o = liste; o; o = o->next){
        fprintf(f, "%d|%d|%d\n", o->id_ben, o->id_res, o->qte);
    }
    fclose(f);
}


int supprimer_position(int pos, Operation *out){
    Operation *prec = NULL;
    Operation *cur = liste;
    int i = 0;
    while(cur != NULL && i < pos){     
        prec = cur;
        cur = cur->next;
        i++;
    }
    if(cur == NULL){
        return 0;
    }
    *out = *cur;
    if(prec == NULL){
        liste = cur->next;            
    }
    else{
        prec->next = cur->next;        
    }
    free(cur);
    return 1;
}



typedef struct Dem{
    char ben[50];
    char res[50];
    int qte;
    int etat;                  // 1 = confirme, 0 = refuse, 2 = annule
}Dem;


void marquer_demande_annulee(const char *nomb, const char *nomr, int q){
    FILE *f = fopen(F_DEM, "r");
    if(f == NULL) return;

    Dem *t = NULL;
    int n = 0, cap = 0;
    char b[50], r[50];
    int qq, e;
    while(fscanf(f, "%49[^|]|%49[^|]|%d|%d\n", b, r, &qq, &e) == 4){
        if(n == cap){
            cap = (cap == 0) ? 16 : cap * 2;
            Dem *tmp = realloc(t, cap * sizeof(Dem));
            if(tmp == NULL){
                free(t);
                fclose(f);
                return;
            }
            t = tmp;
        }
        strcpy(t[n].ben, b);
        strcpy(t[n].res, r);
        t[n].qte = qq;
        t[n].etat = e;
        n++;
    }
    fclose(f);

    for(int i = n - 1; i >= 0; i--){           // on cherche en partant de la fin
        if(t[i].etat == 1 && t[i].qte == q &&
           strcmp(t[i].ben, nomb) == 0 && strcmp(t[i].res, nomr) == 0){
            t[i].etat = 2;
            break;
        }
    }

    f = fopen(F_DEM, "w");
    if(f){
        for(int i = 0; i < n; i++){
            fprintf(f, "%s|%s|%d|%d\n", t[i].ben, t[i].res, t[i].qte, t[i].etat);
        }
        fclose(f);
    }
    free(t);
}


GtkWidget *win, *label, *grille, *combo;

void afficher(void){
    charger_liste();
    charger_res();
    gtk_container_foreach(GTK_CONTAINER(grille), (GtkCallback)gtk_widget_destroy, NULL);
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(combo));

    char *titres[] = {"N", "Beneficiaire", "Ressource", "Quantite"};
    for(int i = 0; i < 4; i++){
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(titres[i]), i, 0, 1, 1);
    }
    int ligne = 1;
    for(Operation *o = liste; o; o = o->next){
        char nomb[50] = "(supprime)";
        beneficiaire_nom(o->id_ben, nomb);     
        Ressource *r = res_trouver(o->id_res);
        const char *nomr = r ? r->nom : "(supprimee)";

        char num[20], q[20], choix[200];
        sprintf(num, "%d", ligne);
        sprintf(q, "%d", o->qte);
        snprintf(choix, sizeof(choix), "%d - %s - %s - quantite %d", ligne, nomb, nomr, o->qte);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), choix);

        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(num),  0, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(nomb), 1, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(nomr), 2, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(q),    3, ligne, 1, 1);
        ligne++;
    }
    gtk_widget_show_all(grille);
}

void on_annuler(GtkWidget *w, gpointer d){
    int pos = gtk_combo_box_get_active(GTK_COMBO_BOX(combo));
    if(pos < 0){
        gtk_label_set_text(GTK_LABEL(label), "Choisissez d'abord la demande a annuler");
        return;
    }

    charger_liste();                         
    Operation o;
    if(supprimer_position(pos, &o) == 0){
        gtk_label_set_text(GTK_LABEL(label), "Cette demande n'existe plus");
        afficher();
        return;
    }

    char nomb[50] = "";
    int ben_ok = beneficiaire_nom(o.id_ben, nomb);

    charger_res();                             
    Ressource *r = res_trouver(o.id_res);
    if(r != NULL){
        r->stock += o.qte;                    
        sauvegarder_res();
        if(ben_ok){
            marquer_demande_annulee(nomb, r->nom, o.qte);
        }
        gtk_label_set_text(GTK_LABEL(label), "Demande annulee : stock remis");
    }
    else{
        gtk_label_set_text(GTK_LABEL(label), "Demande annulee, mais la ressource n'existe plus : stock non remis");
    }
    sauvegarder_liste();                     
    afficher();
}

void on_actualiser(GtkWidget *w, gpointer d){
    gtk_label_set_text(GTK_LABEL(label), "Liste actualisee");
    afficher();
}

int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);

    win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "Annulation d'une demande");
    gtk_window_set_default_size(GTK_WINDOW(win), 500, 400);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(box), 10);
    gtk_container_add(GTK_CONTAINER(win), box);

    GtkWidget *info = gtk_label_new("Demandes confirmees pas encore distribuees :");
    GtkWidget *info2 = gtk_label_new("Choisissez la demande du beneficiaire a annuler :");
    combo = gtk_combo_box_text_new();
    GtkWidget *b1 = gtk_button_new_with_label("Annuler la demande choisie");
    GtkWidget *b2 = gtk_button_new_with_label("Actualiser");
    g_signal_connect(b1, "clicked", G_CALLBACK(on_annuler), NULL);
    g_signal_connect(b2, "clicked", G_CALLBACK(on_actualiser), NULL);

    grille = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(grille), 30);
    label = gtk_label_new("");

    gtk_container_add(GTK_CONTAINER(box), info);
    gtk_container_add(GTK_CONTAINER(box), grille);
    gtk_container_add(GTK_CONTAINER(box), info2);
    gtk_container_add(GTK_CONTAINER(box), combo);
    gtk_container_add(GTK_CONTAINER(box), b1);
    gtk_container_add(GTK_CONTAINER(box), b2);
    gtk_container_add(GTK_CONTAINER(box), label);

    afficher();
    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}