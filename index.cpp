#include <iostream>
#include <stdlib.h>
#include "utils/clearScreen.h"
#include "tictacstack/tictacstack.h"

void displayMenu(std::string games[], int nbGames);
int menuInput(std::string games[], int nbGames);

int menuInput(std::string games[], int nbGames) {
    int chosenGame;
    bool validEntry = false;

    while(!validEntry) {
        displayMenu(games, nbGames);
        std::cout<<"Enter a number ";
        std::cin>>chosenGame;

        if(chosenGame < 0 || chosenGame > nbGames - 1) {
            validEntry = false;
            std::cout<<"Please enter a valid number"<<std::endl;
        } else {
            validEntry = true;
        }
    }

    clearScreen();
    return chosenGame;
}

void displayMenu(std::string games[], int nbGames) {
    clearScreen();
    std::cout<<"Choose a game : "<<std::endl;
    for(int i = 0; i < nbGames; i++) {
        std::cout<<i<<" "<<games[i]<<std::endl;
    }
}

bool chooseGame(int gameNb) {
    switch (gameNb) {
    case 0:
        return false;
       
    case 1:
        tictacstack();
        return true;
    
    default:
        return true;
    }
}