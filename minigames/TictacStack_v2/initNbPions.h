#include <iostream>
#include <string>
#include <limits>

#ifndef INITNBPIONS_H
#define INITNBPIONS_H

// Demande combien de pions de chaque taille possède chaque joueur.
// Le même nombre est utilisé pour les deux joueurs et pour toutes les tailles de pion.
int initNbPions(){
    int nbPions = 0;
    bool nbPionsInvalide = false;
    do{
        std::cout<<"Nombre de pions de chaque taille ?"<<std::endl;
        std::cin>>nbPions;
        nbPionsInvalide = (nbPions <= 0);
        if (std::cin.fail()) {
            std::cin.clear();
        }   
        if(nbPionsInvalide){
            std::cout<<"Impossible !"<<std::endl;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }while(nbPionsInvalide); 
    return nbPions ;
}

#endif //INITNBPIONS_H
