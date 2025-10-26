Projet Sokoban

📋 Description
Sokoban est un jeu de puzzle dans lequel le joueur doit pousser des caisses vers des emplacements cibles. Cette implémentation en C offre une expérience de jeu complète avec génération aléatoire des niveaux.

🎯 Objectif du jeu
Déplacer la boîte (X) vers la cible (.)

Utiliser le personnage (O) pour pousser la boîte

Éviter de bloquer la boîte dans des positions impossibles

🎮 Contrôles
z : Déplacer vers le Haut

q : Déplacer vers la Gauche

s : Déplacer vers le Bas

d : Déplacer vers la Droite

🏗️ Architecture du projet
text
sokoban/
├── game.h          # Header avec structures et prototypes
├── main.c          # Point d'entrée et interface utilisateur
├── game.c          # Gestion principale du jeu
├── map.c           # Génération et affichage de la carte
├── position.c      # Gestion des positions et déplacements
├── move.c          # Logique des mouvements
├── Makefile        # Script de compilation
└── end.txt         # Fichier de sauvegarde (créé automatiquement)
📁 Structure des fichiers
game.h
Définit les structures de données et les prototypes de fonctions :

Position : coordonnées x,y

Game : état complet du jeu

main.c
Interface utilisateur et boucle principale du jeu.

game.c
Initialisation, vérification victoire/défaite, sauvegarde.

map.c
Génération aléatoire de la carte et placement des éléments.

position.c
Gestion des positions et mises à jour de l'affichage.

move.c
Logique de déplacement et vérification des mouvements valides.

🎲 Fonctionnalités
✅ Carte 10x10 avec murs et obstacles

✅ Génération aléatoire du joueur, de la boîte et de la cible

✅ Détection de victoire quand la boîte atteint la cible

✅ Détection de défaite si la boîte est bloquée

✅ Sauvegarde automatique dans end.txt à la fin de la partie

✅ Interface texte simple et intuitive

⚙️ Règles du jeu
Le joueur ne peut pousser que une boîte à la fois

Impossible de tirer une boîte

La boîte ne peut pas être placée initialement dans un coin

La partie est gagnée quand la boîte arrive sur la cible

La partie est perdue si la boîte est bloquée contre des murs

🎨 Éléments du jeu
# : Mur

O : Joueur

X : Boîte

. : Cible/emplacement

💾 Sauvegarde
À la fin de chaque partie, l'état final est sauvegardé dans end.txt avec :

Le nombre de mouvements

La grille finale

Le résultat (Victoire/Défaite)
