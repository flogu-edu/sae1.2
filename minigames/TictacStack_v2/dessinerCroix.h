#include <iostream>
#include <string>

#ifndef DESSINERCROIX_H
#define DESSINERCROIX_H

// Dessine une croix de taille taillePion, centrée en (posfinalX, posfinalY), dans le tableau d'affichage.
void dessinerCroix(std::string partie[][100], int posfinalX, int posfinalY, int taillePion){

    int posdecalX = posfinalX;
    int posdecalY = posfinalY;

    // Le centre
    partie[posfinalY][posfinalX] = 'X';

    // Diagonale vers le bas à droite
    for (int j = 0; j < (taillePion - 1); j++){
        posdecalX = posdecalX + 1 ;
        posdecalY = posdecalY + 1 ;
        partie[posdecalY][posdecalX] = 'X';
    }
    // On repart du centre : diagonale vers le haut à gauche
    posdecalX = posfinalX ;
    posdecalY = posfinalY ;
    for (int j = 0; j < (taillePion - 1); j++){
        posdecalX = posdecalX - 1 ;
        posdecalY = posdecalY - 1 ;
        partie[posdecalY][posdecalX] = 'X';
    }

    // Diagonale vers le bas à gauche
    posdecalX = posfinalX ;
    posdecalY = posfinalY ;

    for (int j = 0; j < (taillePion - 1); j++){
        posdecalX = posdecalX + 1 ;
        posdecalY = posdecalY - 1 ;
        partie[posdecalY][posdecalX] = 'X';
    }
    // Diagonale vers le haut à droite
    posdecalX = posfinalX ;
    posdecalY = posfinalY ;
    for (int j = 0; j < (taillePion - 1); j++){
        posdecalX = posdecalX - 1 ;
        posdecalY = posdecalY + 1 ;
        partie[posdecalY][posdecalX] = 'X';
    }
}

#endif //DESSINERCROIX_H
