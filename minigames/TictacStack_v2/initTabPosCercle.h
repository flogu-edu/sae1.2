#include <iostream>
#include <string>

#include "structGrille.h"

#ifndef INITTABCERCLE_H
#define INITTABCERCLE_H

void initTabPosCercle(grille taille, std::string tab[][100]){
    int taillePionMax = (taille.tailleCase + 1) / 2 ;
    for(int i = 1 ; i <= taille.tailleGrille ; i++){
        for(int j = 1 ; j <= taille.tailleGrille ; j++){
            tab[i][j] = std::string(taillePionMax + 1, '0') ; // aucun pion dans la case
        }
    }
}

#endif //INITTABCERCLE_H
