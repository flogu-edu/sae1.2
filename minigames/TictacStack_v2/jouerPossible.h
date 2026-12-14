#include <iostream>
#include <string>

#include "structpos.h"
#include "estDansCase.h"

#ifndef JOUERPOSSIBLE_H
#define JOUERPOSSIBLE_H

// Un pion de taille taillePion peut être posé sur la case pos si et seulement si :
//  - il reste au joueur au moins un pion de cette taille (stock)
//  - la case ne contient pas déjà un pion de cette taille (croix ou cercle)
// Toutes les autres tailles sont autorisées sur n'importe quelle case.

bool jouerPossible(position pos, int taillePion, std::string tabX[][100], std::string tabO[][100], int stock[]){

    bool resteDesPions = (stock[taillePion] > 0) ;

    bool tailleLibre = !estDansCase(tabX[pos.ligne][pos.colonne], taillePion)
                    && !estDansCase(tabO[pos.ligne][pos.colonne], taillePion) ;

    return (resteDesPions && tailleLibre) ;
}

#endif //JOUERPOSSIBLE_H
