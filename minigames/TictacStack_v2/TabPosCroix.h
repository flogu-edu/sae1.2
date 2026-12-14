#include <iostream>
#include <string>

#include "structpos.h"

#ifndef TABCROIX_H
#define TABCROIX_H

void TabPosCroix(std::string tab[][100],position position, int taillePion){
    tab[position.ligne][position.colonne][taillePion] = '1';
}

#endif //TABCROIX_H
