#include <iostream>
#include <string>

#ifndef DESSINERCERCLE_H
#define DESSINERCERCLE_H

// Dessine un cercle de taille taillePion, centré en (posfinalX, posfinalY), dans le tableau d'affichage.
void dessinerCercle(std::string partie[][100], int posfinalX, int posfinalY, int taillePion){

    int posdecalX = posfinalX;
    int posdecalY = posfinalY;
    int x = taillePion - 1 ;   // distance entre le centre et un côté du carré

    if (taillePion == 1){
        // Cercle de taille 1 : un seul caractère
        partie[posfinalY][posfinalX] = 'O';
    }
    else {
        // Côté "bas" du carré
        for (int j = 0 - x; j <= x; j++){
            posdecalX = posfinalX + j ;
            posdecalY = posfinalY + x ;
            partie[posdecalY][posdecalX] = 'O';
        }
        // Côté "haut"
        for (int j = 0 - x; j <= x; j++){
            posdecalX = posfinalX + j ;
            posdecalY = posfinalY - x ;
            partie[posdecalY][posdecalX] = 'O';
        }
        // Côté "gauche"
        for (int j = 0 - x; j <= x; j++){
            posdecalX = posfinalX - x ;
            posdecalY = posfinalY + j ;
            partie[posdecalY][posdecalX] = 'O';
        }
        // Côté "droit"
        for (int j = 0 - x; j <= x; j++){
            posdecalX = posfinalX + x ;
            posdecalY = posfinalY + j ;
            partie[posdecalY][posdecalX] = 'O';
        }
    }
}

#endif //DESSINERCERCLE_H
