
#include <iostream>
#include <string>
#include "2afficherGrille.h"
#include "TabPosCroix.h"
#include "TabPosCercle.h"
#include "estDansCase.h"
#include "dessinerCroix.h"
#include "dessinerCercle.h"
#include "structGrille.h"
#include "structpos.h"
 
#ifndef JOUERPION_H
#define JOUERPION_H
 
// Pose un pion (croix / cercle) sur le plateau.

//  - pos       : case choisie (colonne / ligne)
//  - taille    : taille de la grille et taille d'une case
//  - taillePion: taille du pion (1 = Croix nv 1)
//  - joueur    : "croix" / "cercle" (valeur de debutPartie)
//  - partie    : tableau d'AFFICHAGE (X, O, -, |, +, *)
//  - tabX      : tableau LOGIQUE des croix (mémorise les coups pour la victoire)
//  - tabO      : tableau LOGIQUE des cercles
void jouerPion(position pos, grille taille, int taillePion, std::string joueur, std::string partie[][100], std::string tabX[][100], std::string tabO[][100]){
 
    int posfinalX ;
    int posfinalY ;
    int pas = taille.tailleCase + 1 ;   // distance entre le début de deux cases (séparateur compris)
    int taillePionMax = (taille.tailleCase + 1) / 2 ;
 
    // 1) Vérifications
 
    // La case choisie doit être dans la grille
    if (pos.colonne < 1 || pos.colonne > taille.tailleGrille || pos.ligne < 1 || pos.ligne > taille.tailleGrille){
        std::cout << "Case invalide" << std::endl;
        return;
    }
    // Le pion doit tenir dans la case
    if (taillePion < 1 || 2 * taillePion - 1 > taille.tailleCase){
        std::cout << "Taille de pion invalide" << std::endl;
        return;
    }
 
    // 2) Calcul du centre de la case dans le tableau d'affichage
 
    if (taille.tailleCase % 2 == 1) {
        // Case de taille impaire : le centre est exactement au milieu
        posfinalX = (pos.colonne - 1) * pas + taille.tailleCase / 2;
        posfinalY = (pos.ligne - 1) * pas + taille.tailleCase / 2;
    }
    else {
        // Case de taille paire : pas de milieu exact, on prend le caractère juste avant
        posfinalX = (pos.colonne - 1) * pas + (taille.tailleCase - 1) / 2;
        posfinalY = (pos.ligne - 1) * pas + (taille.tailleCase - 1) / 2;
    }
 
    // 3) Mise à jour du tableau logique du joueur
 
    if (joueur == "croix"){
        TabPosCroix(tabX, pos, taillePion);
    }
    else {
        TabPosCercle(tabO, pos, taillePion);
    }
 
    // 4) Dessin de la case
    // Comme on peut poser n'importe quelle taille dans n'importe quel ordre, on redessine
    // tous les pions de la case du plus petit au plus grand : le plus grand reste toujours visible par dessus.
 
    for (int t = 1 ; t <= taillePionMax ; t++){
        if (estDansCase(tabX[pos.ligne][pos.colonne], t)){
            dessinerCroix(partie, posfinalX, posfinalY, t);
        }
        if (estDansCase(tabO[pos.ligne][pos.colonne], t)){
            dessinerCercle(partie, posfinalX, posfinalY, t);
        }
    }
 
    // 5) Affichage du plateau après le coup
    afficherGrille(taille, partie);
}
 
#endif //JOUERPION_H
 
