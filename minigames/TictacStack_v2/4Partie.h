#include <iostream>
#include <string>

#include "structGrille.h"
#include "structpos.h"
#include "3debutPartie.h"
#include "2afficherGrille.h"
#include "jouerPossible.h"
#include "jouerPion.h"
#include "5victoireX.h"
#include "5victoireO.h"
#include "initTabPosCroix.h"
#include "initTabPosCercle.h"
#include "initNbPions.h"
#include "initStock.h"
#include "afficherStock.h"
#include "peutJouer.h"

#ifndef PARTIE_H
#define PARTIE_H

void Partie(grille & taille, std::string partie[][100],std::string tabX[][100], std::string tabO[][100]){
    int taillePion ;
    position posXY ;
    bool coupPossible ;
    bool blocage = false ; // vrai si le joueur qui doit jouer ne peut plus rien poser
    int stockX[100] ;
    int stockO[100] ;

    taille = initGrille(taille); //return un struct Grille (taille.tailleGrille et taille.tailleCase)
    int nbPions = initNbPions(); //return le nombre de pions de chaque taille pour chaque joueur
    initStock(taille, nbPions, stockX);
    initStock(taille, nbPions, stockO);
    
    std::string joueur = debutPartie(taille, partie); //return quel pion joue (Joueur)
    afficherGrille(taille,partie);
    
    initTabPosCroix(taille,tabX);
    initTabPosCercle(taille,tabO);

    while(!(victoireX(tabX, tabO, taille)) && !(victoireO(tabX, tabO, taille)) && !blocage){
        if(joueur == "croix"){
            if(!peutJouer(taille, stockX, tabX, tabO)){
                blocage = true ;
            }
            else{
                afficherStock(taille, joueur, stockX);
                do{
                    taillePion = initPion(taille.tailleCase); //return taillePion
                    posXY = initPos(taille.tailleGrille); //return un struct position (posXY.colonne / posXY.ligne)
                    coupPossible = jouerPossible(posXY, taillePion, tabX, tabO, stockX);
                    if(!coupPossible){
                        std::cout<<"Coup impossible !"<<std::endl;
                    }
                }while(!coupPossible); //faire tant que ce c'est pas possible de jouer 

                jouerPion(posXY, taille, taillePion, joueur , partie, tabX, tabO); // affiche la grille avec le pion placé
                stockX[taillePion]-- ;

                joueur = "cercle";
            }
        }
        else{
            if(!peutJouer(taille, stockO, tabX, tabO)){
                blocage = true ;
            }
            else{
                afficherStock(taille, joueur, stockO);
                do{
                    taillePion = initPion(taille.tailleCase); //return taillePion
                    posXY = initPos(taille.tailleGrille); //return un struct position (posXY.colonne / posXY.ligne)
                    coupPossible = jouerPossible(posXY, taillePion, tabX, tabO, stockO);
                    if(!coupPossible){
                        std::cout<<"Coup impossible !"<<std::endl;
                    }
                }while(!coupPossible); //faire tant que ce c'est pas possible de jouer 

                jouerPion(posXY, taille, taillePion, joueur , partie, tabX, tabO); // affiche la grille avec le pion placé
                stockO[taillePion]-- ;
                
                joueur = "croix";
            }
        }
    }
    if(victoireX(tabX, tabO, taille)){
        std::cout<<"les croix ont gagnees !"<<std::endl;
    }
    else if(victoireO(tabX, tabO, taille)){
        std::cout<<"les ronds ont gagnees !"<<std::endl;
    }
    else {
        std::cout<<"Match nul !"<<std::endl;
    }
}

#endif //PARTIE_H