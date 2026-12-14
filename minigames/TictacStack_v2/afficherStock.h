#include <iostream>
#include <string>

#include "structGrille.h"

#ifndef AFFICHERSTOCK_H
#define AFFICHERSTOCK_H

void afficherStock(grille taille, std::string joueur, int stock[]){
    int taillePionMax = (taille.tailleCase + 1) / 2 ;
    std::cout<<"Pions restants ("<<joueur<<") :"<<std::endl;
    for(int i = 1 ; i <= taillePionMax ; i++){
        std::cout<<"  taille "<<i<<" : "<<stock[i]<<std::endl;
    }
}

#endif //AFFICHERSTOCK_H
