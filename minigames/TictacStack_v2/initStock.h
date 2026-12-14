#include <iostream>
#include <string>

#include "structGrille.h"

#ifndef INITSTOCK_H
#define INITSTOCK_H

// stock[t] = nombre de pions de taille t qu'il reste au joueur (t va de 1 à la plus grande taille possible)
void initStock(grille taille, int nbPions, int stock[]){
    int taillePionMax = (taille.tailleCase + 1) / 2 ;
    for(int i = 1 ; i <= taillePionMax ; i++){
        stock[i] = nbPions ;
    }
}

#endif //INITSTOCK_H
