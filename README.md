# Jeu de la vie en POO C++

Projet POO CESI : le jeu de la vie de Conway en C++ Standard, avec un mode console et un mode graphique SFML.

Auteurs : Adam Zemitti et Othmane Tolba Malik

## Fonctionnalités

- Lecture d'une grille depuis un fichier texte
- Mode console : écrit chaque itération dans un fichier
- Mode graphique : affichage en temps réel, vitesse réglable, pause
- Arrêt automatique quand la grille est stable
- Extensions : grille torique et cellules obstacles
- Tests unitaires

## Prérequis

Ubuntu ou WSL Ubuntu avec un compilateur C++ Standard, CMake et SFML :

```bash
sudo apt update
sudo apt install build-essential cmake git libsfml-dev
```

## Compiler

```bash
git clone https://github.com/AdamZE101/Jeu-de-la-vie.git
cd Jeu-de-la-vie
cmake -S . -B build
cmake --build build
```

## Lancer

```bash
build/jeu exemples/planeur.txt console 20
build/jeu exemples/planeur.txt graphique
build/jeu exemples/planeur.txt graphique --torique
build/tests
```

En mode console, les résultats sont écrits dans le dossier `exemples/planeur_out`.

Touches du mode graphique :

- Flèche haut : plus rapide
- Flèche bas : plus lent
- Espace : pause
- Échap : quitter

## Format du fichier d'entrée

La première ligne donne le nombre de lignes et de colonnes, puis vient la matrice :

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

- 0 : cellule morte
- 1 : cellule vivante
- 2 : obstacle mort
- 3 : obstacle vivant

## Organisation

- `include` : déclarations des classes
- `src` : implémentations et programme principal
- `tests` : tests unitaires
- `exemples` : fichiers d'entrée