#include <iostream>
#include <string>

#ifndef ESTDANSCASE_H
#define ESTDANSCASE_H

// Vrai si le joueur a déjà un pion de cette taille dans la case.
// Le contenu d'une case du tableau logique est une chaîne de 0 et de 1 :
// le caractère à l'indice t vaut '1' si un pion de taille t est dans la case (l'indice 0 n'est pas utilisé).
bool estDansCase(const std::string & contenu, int taille){
    return (taille >= 1 && taille < static_cast<int>(contenu.size()) && contenu[taille] == '1');
}

#endif //ESTDANSCASE_H
