#include <iostream>
#include <string>

#include "structGrille.h"

#ifndef INITTABCROIX_H
#define INITTABCROIX_H

void initTabPosCroix(grille taille, std::string tab[][100]){
    int taillePionMax = (taille.tailleCase + 1) / 2 ;
    for(int i = 1 ; i <= taille.tailleGrille ; i++){
        for(int j = 1 ; j <= taille.tailleGrille ; j++){
            tab[i][j] = std::string(taillePionMax + 1, '0') ; // aucun pion dans la case
        }
    }
}

#endif //INITTABCROIX_H
