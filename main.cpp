#include <iostream>
#include <stdlib.h>

#include "./index.h"

int main() {
    const int nbGame = 2;
    std::string games[] = {
        "Exit",
        "Tic Tac Stack"
    };

    bool continueMenu = true;

    while (continueMenu) {
        int chosenGame = menuInput(games, nbGame);
        continueMenu = chooseGame(chosenGame);
    }
}