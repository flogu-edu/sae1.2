#include <iostream>
#include <string>
#include <limits>
#include <cctype>

#include "tictacstack_v2.h"

struct grille{
        int tailleGrille;
        int tailleCase ;
};

struct position{
        int colonne ;
        int ligne ;
};

void creerGrille(grille taille, std::string tab[][100]){
    int Morpion = (taille.tailleGrille * taille.tailleCase) + (taille.tailleGrille - 1);
    int x = taille.tailleCase + 1 ;

    for (int i = 0; i < Morpion; i++){
        for (int j = 0; j < Morpion; j++){
            bool separationLigne = (i % x == taille.tailleCase); 
            bool separationColonne = (j % x == taille.tailleCase);

            if(separationLigne && !separationColonne){
                tab[i][j] = "-" ;
            }
            else if(separationColonne && !separationLigne){
                tab[i][j] = "|" ;
            }
            else if (separationColonne && separationLigne){
                tab[i][j] = "+" ;
            }
            else{
                tab[i][j] = "*"; 
            }
        }
    }
}

void afficherGrille(grille taille, std::string tab[][100]){
    int Morpion = (taille.tailleGrille * taille.tailleCase) + (taille.tailleGrille - 1);
    for (int i = 0; i < Morpion; i++){
        for (int j = 0; j < Morpion; j++){
            std::cout<<tab[i][j];
        }
        std::cout<<std::endl;
    }
}

grille initGrille(grille & taille){
    int x = 0;
    int tailleGrilleInvalide = 0 ;
    int tailleCaseInvalide = 0 ;
        
    do{    
        do{
            std::cout<<"Taille de la grille ?" <<std::endl;
            std::cin>>taille.tailleGrille;
            tailleGrilleInvalide = (taille.tailleGrille <= 2) ;
            if (std::cin.fail()) {
                    std::cin.clear();
            }   
            if(tailleGrilleInvalide){
                std::cout<<"Impossible !"<<std::endl;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }while(tailleGrilleInvalide);

        do{
            std::cout<<"Taille de chaque case ?" <<std::endl;
            std::cin>>taille.tailleCase;
            tailleCaseInvalide = (taille.tailleCase <= 0) ;
            if (std::cin.fail()) {
                    std::cin.clear();
            }   
            if(tailleCaseInvalide){
                std::cout<<"Impossible !"<<std::endl;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }while(tailleCaseInvalide);
        x = (taille.tailleGrille * taille.tailleCase + (taille.tailleGrille - 1));
    }while(x > 100);
    return taille ;
}

std::string debutPartie(grille & taille, std::string tab[][100]){
    
    std::string Joueur ;

    creerGrille(taille, tab);
        do{
        std::cout<<"Qui commence ?" <<std::endl;
        std::cin>>Joueur;
        for (char &c : Joueur){
            c = std::tolower(static_cast<unsigned char>(c));
        }
    } while( Joueur != "croix" && Joueur != "cercle");

    return Joueur ;

}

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

bool victoireO(std::string tabX[][100], std::string tabO[][100], grille & taille){
    int untilVictoireO = 0 ;
    
    for(int i = 1 ; i <= taille.tailleGrille ; i++){
        for(int j = 1 ; j <= taille.tailleGrille ; j++){
            if (estAuSommet(tabO, tabX, i, j)){
                untilVictoireO++ ;
            }
        }
        if(untilVictoireO == taille.tailleGrille){
                return true ;
        }
        untilVictoireO = 0 ;
    }
    
    untilVictoireO = 0 ;
    
    for(int i = 1 ; i <= taille.tailleGrille ; i++){
        for(int j = 1 ; j <= taille.tailleGrille ; j++){
            if (estAuSommet(tabO, tabX, j, i)){
                untilVictoireO++ ;
            }
        }
        if(untilVictoireO == taille.tailleGrille){
                return true ;
        }
        untilVictoireO = 0 ;
    }

    for(int i = 1 ; i <= taille.tailleGrille ; i ++){
        if (estAuSommet(tabO, tabX, i, i)){
                untilVictoireO++ ;
            }
        }
    if(untilVictoireO == taille.tailleGrille){
            return true ;
    }
    untilVictoireO = 0 ;
    
    for(int i = taille.tailleGrille ; i >= 1 ; i --){
        if (estAuSommet(tabO, tabX, (taille.tailleGrille + 1)- i, i)){
                untilVictoireO++ ;
            }
        }
    if(untilVictoireO == taille.tailleGrille){
            return true ;
    }
    return false ;
   
}

bool victoireX(std::string tabX[][100], std::string tabO[][100], grille & taille){
    int untilVictoireX = 0 ;
    
    for(int i = 1 ; i <= taille.tailleGrille ; i++){
        for(int j = 1 ; j <= taille.tailleGrille ; j++){
            if (estAuSommet(tabX, tabO, i, j)){
                untilVictoireX++ ;
            }
        }
        if(untilVictoireX == taille.tailleGrille){
                return true ;
        }
        untilVictoireX = 0 ;
    }
    
    untilVictoireX = 0 ;
    
    for(int i = 1 ; i <= taille.tailleGrille ; i++){
        for(int j = 1 ; j <= taille.tailleGrille ; j++){
            if (estAuSommet(tabX, tabO, j, i)){
                untilVictoireX++ ;
            }
        }
        if(untilVictoireX == taille.tailleGrille){
                return true ;
        }
        untilVictoireX = 0 ;
    }

    for(int i = 1 ; i <= taille.tailleGrille ; i ++){
        if (estAuSommet(tabX, tabO, i, i)){
                untilVictoireX++ ;
            }
        }
    if(untilVictoireX == taille.tailleGrille){
            return true ;
    }
    untilVictoireX = 0 ;
    
    for(int i = taille.tailleGrille ; i >= 1 ; i --){
        if (estAuSommet(tabX, tabO, (taille.tailleGrille + 1)- i, i)){
                untilVictoireX++ ;
            }
        }
    if(untilVictoireX == taille.tailleGrille){
            return true ;
    }
    return false ;

}

void afficherStock(grille taille, std::string joueur, int stock[]){
    int taillePionMax = (taille.tailleCase + 1) / 2 ;
    std::cout<<"Pions restants ("<<joueur<<") :"<<std::endl;
    for(int i = 1 ; i <= taillePionMax ; i++){
        std::cout<<"  taille "<<i<<" : "<<stock[i]<<std::endl;
    }
}

void dessinerCercle(std::string partie[][100], int posfinalX, int posfinalY, int taillePion){

    int posdecalX = posfinalX;
    int posdecalY = posfinalY;
    int x = taillePion - 1 ;   // distance entre le centre et un côté du carré

    if (taillePion == 1){
        // Cercle de taille 1 : un seul caractère
        partie[posfinalY][posfinalX] = 'O';
    }
    else {
        // Côté "bas" du carré
        for (int j = 0 - x; j <= x; j++){
            posdecalX = posfinalX + j ;
            posdecalY = posfinalY + x ;
            partie[posdecalY][posdecalX] = 'O';
        }
        // Côté "haut"
        for (int j = 0 - x; j <= x; j++){
            posdecalX = posfinalX + j ;
            posdecalY = posfinalY - x ;
            partie[posdecalY][posdecalX] = 'O';
        }
        // Côté "gauche"
        for (int j = 0 - x; j <= x; j++){
            posdecalX = posfinalX - x ;
            posdecalY = posfinalY + j ;
            partie[posdecalY][posdecalX] = 'O';
        }
        // Côté "droit"
        for (int j = 0 - x; j <= x; j++){
            posdecalX = posfinalX + x ;
            posdecalY = posfinalY + j ;
            partie[posdecalY][posdecalX] = 'O';
        }
    }
}

void dessinerCroix(std::string partie[][100], int posfinalX, int posfinalY, int taillePion){

    int posdecalX = posfinalX;
    int posdecalY = posfinalY;

    // Le centre
    partie[posfinalY][posfinalX] = 'X';

    // Diagonale vers le bas à droite
    for (int j = 0; j < (taillePion - 1); j++){
        posdecalX = posdecalX + 1 ;
        posdecalY = posdecalY + 1 ;
        partie[posdecalY][posdecalX] = 'X';
    }
    // On repart du centre : diagonale vers le haut à gauche
    posdecalX = posfinalX ;
    posdecalY = posfinalY ;
    for (int j = 0; j < (taillePion - 1); j++){
        posdecalX = posdecalX - 1 ;
        posdecalY = posdecalY - 1 ;
        partie[posdecalY][posdecalX] = 'X';
    }

    // Diagonale vers le bas à gauche
    posdecalX = posfinalX ;
    posdecalY = posfinalY ;

    for (int j = 0; j < (taillePion - 1); j++){
        posdecalX = posdecalX + 1 ;
        posdecalY = posdecalY - 1 ;
        partie[posdecalY][posdecalX] = 'X';
    }
    // Diagonale vers le haut à droite
    posdecalX = posfinalX ;
    posdecalY = posfinalY ;
    for (int j = 0; j < (taillePion - 1); j++){
        posdecalX = posdecalX - 1 ;
        posdecalY = posdecalY + 1 ;
        partie[posdecalY][posdecalX] = 'X';
    }
}

bool estAuSommet(std::string tabJoueur[][100], std::string tabAdverse[][100], int ligne, int colonne){
    return tailleDansCase(tabJoueur[ligne][colonne]) > tailleDansCase(tabAdverse[ligne][colonne]) ;
}

bool estDansCase(const std::string & contenu, int taille){
    return (taille >= 1 && taille < static_cast<int>(contenu.size()) && contenu[taille] == '1');
}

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

int initPion(int tailleCase){
    int taillepion = 0;
    bool tailleInvalide = false;
    do{
        std::cout<<"Taille du pion ?"<<std::endl;
        std::cin>>taillepion;
        tailleInvalide = (taillepion > ((tailleCase + 1)/2)  || taillepion <= 0 );
        if (std::cin.fail()) {
            std::cin.clear();
        }   
        if(tailleInvalide){
            std::cout<<"Impossible !"<<std::endl;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }while(tailleInvalide); 
    return taillepion ;
}

position initPos(int tailleGrille){
    position posXY;
    posXY.colonne = 0;
    posXY.ligne = 0;
    
    bool colonneInvalide = false;
    bool ligneInvalide = false;

    do{
        std::cout<<"Quelle colonne ?"<<std::endl;
        std::cin>>posXY.colonne;
        colonneInvalide = (posXY.colonne > tailleGrille || posXY.colonne <= 0);
        if (std::cin.fail()) {
            std::cin.clear();
        }   
        if(colonneInvalide){
            std::cout<<"Impossible !"<<std::endl;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }while(colonneInvalide);
    do{
        std::cout<<"Quelle ligne ?"<<std::endl;
        std::cin>>posXY.ligne;
        ligneInvalide = (posXY.ligne > tailleGrille || posXY.ligne <= 0);
        if (std::cin.fail()) {
            std::cin.clear();
        }   
        if(ligneInvalide){
            std::cout<<"Impossible !"<<std::endl;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }while(ligneInvalide);

   return posXY ;
}

void initStock(grille taille, int nbPions, int stock[]){
    int taillePionMax = (taille.tailleCase + 1) / 2 ;
    for(int i = 1 ; i <= taillePionMax ; i++){
        stock[i] = nbPions ;
    }
}

void initTabPosCercle(grille taille, std::string tab[][100]){
    int taillePionMax = (taille.tailleCase + 1) / 2 ;
    for(int i = 1 ; i <= taille.tailleGrille ; i++){
        for(int j = 1 ; j <= taille.tailleGrille ; j++){
            tab[i][j] = std::string(taillePionMax + 1, '0') ; // aucun pion dans la case
        }
    }
}

void initTabPosCroix(grille taille, std::string tab[][100]){
    int taillePionMax = (taille.tailleCase + 1) / 2 ;
    for(int i = 1 ; i <= taille.tailleGrille ; i++){
        for(int j = 1 ; j <= taille.tailleGrille ; j++){
            tab[i][j] = std::string(taillePionMax + 1, '0') ; // aucun pion dans la case
        }
    }
}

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

bool jouerPossible(position pos, int taillePion, std::string tabX[][100], std::string tabO[][100], int stock[]){

    bool resteDesPions = (stock[taillePion] > 0) ;

    bool tailleLibre = !estDansCase(tabX[pos.ligne][pos.colonne], taillePion)
                    && !estDansCase(tabO[pos.ligne][pos.colonne], taillePion) ;

    return (resteDesPions && tailleLibre) ;
}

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

void TabPosCercle(std::string tab[][100],position position, int taillePion){
    tab[position.ligne][position.colonne][taillePion] = '1';
}

void TabPosCroix(std::string tab[][100],position position, int taillePion){
    tab[position.ligne][position.colonne][taillePion] = '1';
}

int tailleDansCase(const std::string & contenu){
    int tailleMax = 0 ;
    for (int i = 1 ; i < static_cast<int>(contenu.size()) ; i++){
        if (contenu[i] == '1'){
            tailleMax = i ;
        }
    }
    return tailleMax ;
}

void tictacstack(){
    grille taille ;
    std::string tab[100][100];
    std::string partie[100][100];
    std::string tabX[100][100];
    std::string tabO[100][100];


    Partie(taille, partie,tabX,tabO);
}