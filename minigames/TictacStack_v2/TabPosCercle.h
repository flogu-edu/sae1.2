#include <iostream>
#include <string>

#include "structpos.h"

#ifndef TABCERCLE_H
#define TABCERCLE_H

void TabPosCercle(std::string tab[][100],position position, int taillePion){
    tab[position.ligne][position.colonne][taillePion] = '1';
}

#endif //TABCERCLE_H
