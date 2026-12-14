#include <iostream>
#include <string>

#include "structGrille.h"
#include "estDansCase.h"

#ifndef PEUTJOUER_H
#define PEUTJOUER_H

// Vrai s'il existe au moins un coup possible pour le joueur (une taille qu'il lui reste, et une case où cette taille est libre).
// Sert à éviter de bloquer la partie quand un joueur ne peut plus rien poser.
bool peutJouer(grille taille, int stock[], std::string tabX[][100], std::string tabO[][100]){
    int taillePionMax = (taille.tailleCase + 1) / 2 ;

    for(int t = 1 ; t <= taillePionMax ; t++){
        if (stock[t] > 0){
            for(int i = 1 ; i <= taille.tailleGrille ; i++){
                for(int j = 1 ; j <= taille.tailleGrille ; j++){
                    if (!estDansCase(tabX[i][j], t) && !estDansCase(tabO[i][j], t)){
                        return true ;
                    }
                }
            }
        }
    }
    return false ;
}

#endif //PEUTJOUER_H
