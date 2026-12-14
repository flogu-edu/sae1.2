#include <iostream>
#include <string>

#ifndef TAILLEDANSCASE_H
#define TAILLEDANSCASE_H

// Renvoie la taille du plus grand pion du joueur mémorisé dans une case du tableau logique.
//  - une case sans pion vaut "0000..." : taille 0
//  - une case avec des pions de taille 1 et 3 vaut "0101" : on renvoie 3 (le plus grand indice qui vaut '1')
int tailleDansCase(const std::string & contenu){
    int tailleMax = 0 ;
    for (int i = 1 ; i < static_cast<int>(contenu.size()) ; i++){
        if (contenu[i] == '1'){
            tailleMax = i ;
        }
    }
    return tailleMax ;
}
#endif //TAILLEDANSCASE_H
