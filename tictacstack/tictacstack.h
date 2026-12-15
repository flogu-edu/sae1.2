#ifndef TICTACSTACK_V2_H
#define TICTACSTACK_V2_H

struct grille{
        int tailleGrille;
        int tailleCase ;
};

struct position{
        int colonne ;
        int ligne ;
};

void tictacstack();
void creerGrille(grille taille, std::string tab[][100]);
grille initGrille(grille & taille);
std::string debutPartie(grille & taille, std::string tab[][100]);
void Partie(grille & taille, std::string partie[][100],std::string tabX[][100], std::string tabO[][100]);
bool victoireO(std::string tabX[][100], std::string tabO[][100], grille & taille);
bool victoireX(std::string tabX[][100], std::string tabO[][100], grille & taille);
void afficherStock(grille taille, std::string joueur, int stock[]);
void dessinerCercle(std::string partie[][100], int posfinalX, int posfinalY, int taillePion);
void dessinerCroix(std::string partie[][100], int posfinalX, int posfinalY, int taillePion);
bool estAuSommet(std::string tabJoueur[][100], std::string tabAdverse[][100], int ligne, int colonne);
bool estDansCase(const std::string & contenu, int taille);
int initNbPions();
int initPion(int tailleCase);
position initPos(int tailleGrille);
void initStock(grille taille, int nbPions, int stock[]);
void initTabPosCercle(grille taille, std::string tab[][100]);
void initTabPosCroix(grille taille, std::string tab[][100]);
void jouerPion(position pos, grille taille, int taillePion, std::string joueur, std::string partie[][100], std::string tabX[][100], std::string tabO[][100]);
bool jouerPossible(position pos, int taillePion, std::string tabX[][100], std::string tabO[][100], int stock[]);
bool peutJouer(grille taille, int stock[], std::string tabX[][100], std::string tabO[][100]);
void TabPosCercle(std::string tab[][100],position position, int taillePion);
void TabPosCroix(std::string tab[][100],position position, int taillePion);
int tailleDansCase(const std::string & contenu);

#endif //TICTACSTACK_V2_H