# Gestion des ressources (C + GTK3)

Application en langage C avec une interface graphique GTK3 pour gérer les ressources d'un système de distribution (module « Gestion des ressources »).

### Fonctionnalités:
Ajouter une ressource (ID, nom, stock)
Supprimer une ressource par son ID
Afficher toutes les ressources dans un tableau (ID, Nom, Stock)
Contrôle de l'ID : impossible d'ajouter deux ressources avec le même ID
Messages d'erreur affichés dans la fenêtre
Sauvegarde automatique dans un fichier et rechargement au démarrage

### Prérequis:                                                                     
Compilateur gcc
Bibliothèque GTK3

Sous Windows, installer MSYS2 puis, dans le terminal MSYS2 MinGW :                            
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-gtk3 mingw-w64-x86_64-pkg-config

### Compilation:                        
Windows (MSYS2 MinGW) :                                   
gcc ressources_gtk.c -o ressources `pkg-config --cflags --libs gtk+-3.0` -mconsole

### Exécution:                             
Windows :                             
./ressources.exe
