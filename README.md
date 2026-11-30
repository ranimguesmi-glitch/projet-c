# Gestion des ressources (C + GTK3)

Application en langage C avec une interface graphique GTK3 pour gérer les ressources d'un système de distribution (module « Gestion des ressources »).

### Gestion des ressources:
Ajouter une ressource (ID, nom, stock)
Supprimer une ressource par son ID
Afficher toutes les ressources dans un tableau (ID, Nom, Stock)
Contrôle de l'ID : impossible d'ajouter deux ressources avec le même ID
Messages d'erreur affichés dans la fenêtre
Sauvegarde automatique dans un fichier "ressources.txt" et rechargement au démarrage
liste chaînée : gestion dynamique des ressources, facilitant leur ajout, leur suppression et leur parcours.


### Gestion des bénéficiaires:
Ajout d'un bénéficiaire(ID,nom,localisation)
gestion de la livraison(Activer ou désactiver l'option de livraison)
Suppression d'un bénéficiaire par son id
Contrôle de l'ID : impossible d'ajouter deux ressources avec le même ID
Afficher les bénéficiaires dans un tableau graphique GTK trier par ID
Enregistrer les informations dans le fichier beneficiaires.txt et rechargement au démarrage
Arbre binaire de recherche (ABR) : organisation et recherche des bénéficiaires par ID


### Prérequis:                                                                     
Compilateur gcc
Bibliothèque GTK3

### Exécution:                             
Windows :                             
./ressources.exe
./beneficiaires.exe
