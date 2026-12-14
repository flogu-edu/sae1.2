# SAE1.1
Isaac Bigot--Bachir,
Benjamin Chaudet,
Florentin Guillet
## Intro 

Le but de cette SAE est de créer une bibliothèque de jeu en C++. 

## Compilation

Les instructions de compilations et d'executions sont dans le README du projet.

Nous avons fait le choix d'utiliser CMAKE pour faciliter la compilation du projet. Cela permet de compiler tous les fichiers du projet avec une commande réduite. Cela permet aussi de choisir une version de C++ commune pour tous les utilisateurs du projet.

## Répartition du travail

- Isaac : Puissance n, blackjack
- Benjamin : 2048, Tic Tac Stack (+ v2)
- Florentin : Menu, Wordle, Pendu, Snake, fonctions utilitaires

## Programmes 
### Menu

Le programme utilise un tableau de string pour afficher tous les jeux. Ce tableau est utilisé uniquement par l'affichage. Le lancement des jeux se fait via un switch case suivant les inputs de l'utilisateur.

### Wordle

Le jeu Wordle consiste à retrouver un mot de cinq lettres choisi aléatoirement par le programme. Le joueur dispose de cinq tentatives pour trouver le mot. Après chaque proposition, les lettres sont affichées avec une couleur indiquant si elles sont bien placées, présentes dans le mot ou inexistantes.

#### Représentation des données

Le jeu repose principalement sur deux tableaux à deux dimensions de taille `5 × 5` :

- `letters` : un tableau de chaînes de caractères (`std::string`) qui stocke les lettres proposées par le joueur. Chaque ligne représente une tentative et chaque colonne représente une lettre du mot. Les cases sont initialisées avec le caractère `"-"`.
- `status` : un tableau d'entiers (`int`) qui stocke l'état de chaque lettre. Chaque valeur correspond à une couleur :
  - `0` : la lettre n'est pas présente dans le mot (blanc).
  - `1` : la lettre existe dans le mot, mais n'est pas à la bonne position (jaune).
  - `2` : la lettre est à la bonne position (vert).

D'autres variables permettent de gérer la partie :

- `chosenWord` : contient le mot à trouver, choisi aléatoirement dans un tableau de chaînes de caractères.
- `userWord` : contient le mot saisi par le joueur à chaque tentative.
- `attempt` : permet de compter le nombre de tentatives effectuées.

#### Algorithmes et fonctionnement

Plusieurs fonctions permettent de gérer les différentes étapes du jeu :

- `clearWordle` : initialise les deux tableaux. Elle utilise deux boucles `for` imbriquées pour parcourir les cinq lignes et les cinq colonnes. Chaque case de `letters` reçoit la valeur `"-"` et chaque case de `status` reçoit la valeur `0`. Cette fonction permet de remettre le jeu à zéro avant une nouvelle partie.

- `getUserWord` : récupère le mot proposé par le joueur. Une boucle `while` vérifie que le mot saisi contient exactement cinq caractères. Si la longueur est incorrecte, un message d'erreur est affiché et le joueur doit recommencer. La fonction renvoie ensuite le mot valide.

- `checkWord` : compare le mot proposé avec le mot à trouver afin de déterminer le statut de chaque lettre. La fonction utilise deux boucles `for` :

1. La première parcourt les cinq lettres du mot proposé.
2. Pour chaque lettre, le programme vérifie d'abord si elle correspond à la lettre située à la même position dans `chosenWord`. Si c'est le cas, son statut passe à `2` (vert).
3. Sinon, une deuxième boucle parcourt l'ensemble du mot à trouver pour vérifier si cette lettre existe à une autre position. Si une correspondance est trouvée, son statut passe à `1` (jaune).
4. Si aucune correspondance n'est trouvée, le statut reste à `0` (gris).

Enfin, la lettre proposée est enregistrée dans le tableau `letters` à la ligne correspondant à la tentative actuelle.

- `displayWordle` : affiche les cinq tentatives et leurs lettres avec les couleurs correspondantes. La fonction parcourt les deux tableaux et utilise une structure `switch` pour choisir la couleur selon le statut de chaque lettre. Les couleurs sont affichées grâce aux séquences ANSI :

- Gris pour les lettres inexistantes.
- Jaune pour les lettres présentes mais mal placées.
- Vert pour les lettres correctement placées.

- `isSuccess` : vérifie si le joueur a trouvé le mot. La fonction parcourt les lignes du tableau `status` et compte le nombre de lettres ayant le statut `2`. Si une ligne contient cinq lettres correctement placées, la fonction renvoie `true`. Sinon, elle renvoie `false`.

#### Déroulement d'une partie

Au lancement du jeu, le générateur aléatoire sélectionne un mot de cinq lettres dans le tableau `wordList` grâce à la fonction `getRandomWord`.

Les deux tableaux sont ensuite initialisés avec `clearWordle`. Le compteur de tentatives (`attempt`) est initialisé à zéro, puis la grille vide est affichée.

Une boucle `while` gère le déroulement de la partie. Elle continue tant que le joueur dispose de tentatives (`attempt` est inférieur ou égal à 4) et qu'il n'a pas encore trouvé le mot (`isSuccess` renvoie `false`).

À chaque tour :

1. Le joueur saisit un mot de cinq lettres avec `getUserWord`.
2. La fonction `checkWord` compare sa proposition avec le mot à trouver et met à jour les deux tableaux.
3. L'écran est effacé avec `clearScreen`.
4. Le compteur de tentatives est incrémenté.
5. La grille est réaffichée avec les nouvelles couleurs grâce à `displayWordle`.

Lorsque la boucle se termine, le programme vérifie si le joueur a trouvé le mot. Si c'est le cas, un message de victoire est affiché. Sinon, le mot recherché est révélé et un message de défaite est affiché.

Enfin, la fonction `backToMenu` permet de revenir au menu principal.

#### Limites

- La fonction `checkWord` ne gère pas correctement les lettres répétées. Par exemple, si une lettre apparaît une seule fois dans le mot à trouver mais plusieurs fois dans la proposition, plusieurs occurrences peuvent être affichées en jaune ou en vert. Une gestion plus précise nécessiterait de comptabiliser les occurrences disponibles dans le mot recherché.


### Pendu

Le jeu du pendu repose principalement sur l'utilisation de chaînes de caractères (std::string) pour représenter les différents éléments de la partie.
Représentation des données

Trois chaînes de caractères sont utilisées pour stocker les informations du jeu :

- word : contient le mot à deviner. Il est choisi aléatoirement dans un tableau de mots grâce à la fonction getRandomWord.

- userWord : contient l'état actuel du mot à deviner. Au départ, chaque lettre est remplacée par un caractère _. Lorsqu'une lettre est trouvée, elle est remplacée par la lettre correspondante.

- fails : contient les lettres proposées par le joueur qui ne sont pas présentes dans le mot.

Deux variables entières permettent également de gérer le nombre d'erreurs (failsNb) et une variable de type char stocke la lettre saisie par le joueur.
Algorithmes et fonctionnement

Plusieurs fonctions permettent de gérer les différentes étapes du jeu :

- init : initialise le mot à trouver. Elle parcourt le mot choisi et ajoute un caractère _ dans une nouvelle chaîne pour chaque lettre. La longueur de userWord est donc identique à celle du mot original.

- getUserInput : récupère une lettre saisie par le joueur avec cin. La fonction utilise toupper pour convertir automatiquement la saisie en majuscule. Cela permet de comparer les lettres sans avoir à gérer les différences entre majuscules et minuscules.

- check : vérifie si la lettre proposée est présente dans le mot. Pour cela, elle parcourt chaque caractère de word avec une boucle for. Si une correspondance est trouvée, la lettre est placée à la même position dans userWord. Une variable booléenne (isCorrect) permet de savoir si la lettre existe dans le mot. Si aucune correspondance n'est trouvée, le compteur d'erreurs est incrémenté et la lettre est ajoutée à fails.

- checkSuccess : vérifie si le joueur a trouvé toutes les lettres du mot. Pour cela, la fonction parcourt userWord et recherche la présence du caractère _. Si elle en trouve un, le joueur n'a pas encore gagné. Si aucun _ n'est présent, le joueur a gagné.

- displayPendu : affiche le mot en cours de découverte. Elle parcourt userWord et affiche chaque caractère séparé par un espace afin de rendre le mot plus lisible.

- displayFailures : affiche le dessin du pendu en fonction du nombre d'erreurs. Les différentes étapes du dessin sont stockées dans un tableau de chaînes de caractères (std::string failureStates). Chaque case contient un dessin ASCII correspondant à un nombre précis d'erreurs. L'utilisation de chaînes brutes (R"()") permet d'écrire facilement ces dessins sur plusieurs lignes sans avoir à gérer les caractères spéciaux et les retours à la ligne manuellement. La fonction utilise également la chaîne fails pour afficher les lettres déjà proposées et incorrectes.
Déroulement d'une partie

Au lancement du jeu, le générateur aléatoire permet de sélectionner un mot dans le tableau wordList. Les différentes variables sont ensuite initialisées : userWord est rempli de _, tandis que fails et failsNb sont initialisés à vide et à zéro.

Une boucle while gère ensuite le déroulement de la partie. Elle continue tant que le joueur n'a pas trouvé le mot (checkSuccess renvoie false) et qu'il n'a pas atteint six erreurs (failsNb est inférieur à 6).

À chaque tour :

1. Le joueur saisit une lettre.

2. La fonction check vérifie si cette lettre est présente dans le mot et met à jour les données.

3. L'écran est effacé avec clearScreen.

4. Le dessin du pendu et le mot en cours sont réaffichés.

Lorsque la boucle se termine, le programme vérifie si le joueur a gagné ou perdu. Dans les deux cas, le mot à trouver est affiché, puis la fonction backToMenu permet de revenir au menu principal.

#### Limites

Le choix de pouvoir entrer plusieurs fois la même lettre, même si elle est fausse a été fait, on part du principe que cela fait partie du jeu.

### Pow_n (puissance n)

Pow_n est un simple jeu de puissance 4. Au lancement, le joueur choisit le nombre de colonnes `c`. La grille fait alors `c - 2` lignes et il faut aligner `c - 2` pions pour gagner.

#### Fonctionnement
- **Grille** : un `vector<vector<char>>` (pour avoir une grille) rempli de `'.'` (case vide), `'X'` ou `'O'`. `displayPow_n` l'affiche avec les numéros de colonnes en dessous.
- **Saisie** : `askInt` lit la réponse en `string` et ne l'accepte que si elle correspond à un nombre entre 1 et le nombre de colonnes. Une saisie invalide ne fait donc pas planter le programme.
- **Gravité** : le pion part de la ligne du bas et remonte jusqu'à la première case vide. Si la colonne est pleine, un message s'affiche et le joueur rejoue.
- **Victoire** : on ne parcourt pas toute la grille. `checkVictory` regarde seulement autour du dernier pion posé, dans 4 directions (horizontale, verticale, deux diagonales). Pour chacune, `countPawns` compte les pions identiques d'un côté puis de l'autre ; si `1 + gauche + droite >= n`, le joueur gagne.
- **Égalité** : un compteur de tours s'arrête quand toutes les cases (`lignes × colonnes`) sont remplies.

#### Limites
Le nombre de colonnes est lu directement avec `cin >> columns`, sans vérification : une valeur trop petite (moins de 3) ou du texte donne une grille invalide.

### Blackjack

Le joueur affronte le croupier (dealer). Le but est d'avoir une main plus proche de 21 que celle du croupier, sans dépasser 21.

#### Fonctionnement
- **Cartes** : une `struct Cards` contient le rang (1 à 13), la valeur (As = 11, figures = 10, sinon la valeur simple) et la couleur (`H`, `D`, `C`, `S`). `createCards` génère les 52 cartes du jeu.
- **Valeur d'une main** : `handValue` additionne les cartes en comptant les As à 11, puis retire 10 pour chaque As tant que la main dépasse 21. Un As vaut donc 11 ou 1 selon ce qui arrange le joueur.
- **Début de partie** : deux cartes pour le joueur et deux pour le croupier, dont une seule est visible. Un Blackjack (21 avec deux cartes) termine la manche directement (`isBlackjack`), et si les deux en ont un, c'est une égalité.
- **Tour du joueur** : `playerTurn` lui demande de tirer (`1`) ou de rester (`0`) tant qu'il ne dépasse pas 21. S'il dépasse, il perd (« bust »).
- **Tour du croupier** : `dealerTurn` suit la règle classique du casino : il tire tant qu'il a moins de 17.
- **Résultat** : le croupier perd s'il dépasse 21, sinon on compare les deux mains.
- **Rejouer** : `blackjack()` lance une manche dans une boucle `do ... while (askReplay())`, puis revient au menu.

#### Limites
Les cartes sont tirées au hasard avec `deck[rand() % 52]` sans être retirées du paquet, donc la même carte peut sortir plusieurs fois dans une manche.

### Snake

Le jeu Snake repose sur l'utilisation de listes doublement chaînées pour représenter le corps du serpent. Cette structure permet d'ajouter facilement des segments lorsque le joueur mange un fruit et de déplacer l'ensemble du serpent.

#### Représentation des données

Plusieurs `struct` sont utilisées pour représenter les différents éléments du jeu :

- `position` : contient deux entiers `x` et `y` qui représentent les coordonnées d'un élément sur la grille.
- `maillon` : représente un segment du serpent. Il contient deux pointeurs `next` et `prev` permettant de relier les segments entre eux, une position `position pos` et une direction `char direction`.
- `snake` : contient deux pointeurs vers les extrémités du serpent : `head` représente la tête et `tail` représente la queue.
- `fruit` : contient les coordonnées `x` et `y` du fruit sur la grille.

Le serpent est donc représenté par une liste doublement chaînée. Chaque segment connaît le segment suivant et le segment précédent. Dans notre implémentation, `next` permet de remonter vers la tête et `prev` de descendre vers la queue.

#### Algorithmes et fonctionnement

Plusieurs fonctions permettent de gérer le déplacement du serpent, les collisions et l'affichage :

- `init` : initialise le serpent avec un premier segment placé au milieu de la grille. Sa direction initiale est vers l'est `'E'`. Les pointeurs `head` et `tail` pointent tous les deux vers ce premier segment.

- `addTail` : ajoute un nouveau segment à la queue du serpent. Pour cela, la fonction crée un nouveau maillon et le relie à l'ancien dernier segment. Sa position est calculée en fonction de la direction de la queue afin de prolonger le serpent dans le sens opposé à son déplacement. Les pointeurs sont ensuite mis à jour pour conserver la structure de la liste doublement chaînée.

- `forwardSnake` : gère le déplacement du serpent. La fonction commence par parcourir les maillons depuis la queue vers la tête. Chaque segment récupère la position et la direction du segment qui le précède. Ainsi, chaque partie du corps prend la place de la partie située devant elle. Une fois les segments déplacés, la tête avance d'une case selon sa direction actuelle.

L'utilisation de modulo permet de gérer les limites de la grille : lorsque le serpent dépasse un bord, il réapparaît de l'autre côté.

- `chooseDirection` : récupère les commandes du joueur pour changer la direction du serpent. Le fonctionnement dépend du système d'exploitation. Sous Windows, le programme utilise `_getch()` et `_kbhit()` pour récupérer les touches du clavier sans attendre une saisie. Sous Linux, étant donné nos connaissances limitées, le choix a été fait de récupérer un code fonctionnel sur internet.

Les touches fléchées sont interprétées pour obtenir une direction : nord (`'N'`), sud (`'S'`), est (`'E'`) ou ouest (`'W'`).

- `changeDirection` : modifie la direction de la tête du serpent. La fonction empêche les demi-tours directs : par exemple, si le serpent se déplace vers le nord, il ne peut pas immédiatement aller vers le sud. Cela évite au serpent de se retourner directement sur lui-même.

- `createFruit` : crée un fruit et lui attribue des coordonnées aléatoires sur la grille grâce à `getRandomNb`.

- `checkEat` : vérifie si la tête du serpent se trouve sur la même case que le fruit. Si c'est le cas, la fonction ajoute un segment à la queue avec `addTail`, supprime l'ancien fruit et en génère un nouveau. Le score est également incrémenté.

- `checkContinue` : vérifie si le serpent est entré en collision avec son propre corps. Pour cela, la fonction parcourt tous les segments à partir de celui qui suit la tête et compare leurs coordonnées avec celles de la tête. Si deux positions sont identiques, la fonction renvoie `false` et la partie se termine.

#### Affichage

L'affichage du jeu repose sur les séquences ANSI, qui permettent de déplacer le curseur dans le terminal et de modifier la couleur des caractères.

- `draw` : positionne le curseur aux coordonnées indiquées et affiche un symbole avec une couleur définie. Par exemple, le serpent est affiché en vert et le fruit en rouge.
- `setCursor` : déplace simplement le curseur à une position donnée dans le terminal.
- `displayGrid` : dessine les contours de la grille à l'aide de caractères ASCII.
- `displaySnake` : parcourt la liste doublement chaînée et affiche chaque segment. La tête est représentée par `'O'` et le reste du corps par `'o'`.
- `displayFruit` : affiche le fruit avec le caractère `'#'`.
- `displayScore` : affiche le score actuel sous la grille.

L'utilisation des séquences ANSI permet de redessiner les éléments directement à leurs positions sans avoir besoin d'afficher toute la grille sous forme de tableau à chaque modification.

#### Déroulement d'une partie

Au lancement du jeu, le joueur choisit la taille de la grille puis la vitesse de déplacement du serpent. Trois niveaux de difficulté sont disponibles :

- Facile : 500 ms entre chaque déplacement.
- Normal : 250 ms entre chaque déplacement.
- Difficile : 100 ms entre chaque déplacement.

Le serpent est ensuite initialisé avec deux segments et un premier fruit est généré aléatoirement.

La boucle principale continue tant que le serpent ne s'est pas mordu lui-même et que le score n'a pas atteint la limite fixée (`gridSize * (gridSize / 2) - 2`).

À chaque itération :

1. L'écran est effacé avec `clearScreen`.
2. La grille, le fruit, le serpent et le score sont affichés.
3. Le programme vérifie si le fruit a été mangé.
4. L'affichage est envoyé au terminal avec `std::flush`.
5. Le programme attend pendant la durée correspondant à la vitesse choisie grâce à `std::this_thread::sleep_for`.
6. Le serpent avance avec `forwardSnake`.
7. Le programme récupère les éventuelles commandes du joueur et met à jour sa direction.

Lorsque la boucle se termine, le programme réinitialise les paramètres du terminal sous Linux afin de réactiver le comportement normal du clavier. Il affiche ensuite le résultat de la partie, libère la mémoire utilisée par le serpent et le fruit, puis revient au menu principal.

#### Gestion de la mémoire

Comme le serpent utilise des pointeurs et des allocations dynamiques avec `new`, il est nécessaire de libérer la mémoire à la fin de la partie.

Deux fonctions sont utilisées :

- `deleteSnake` : parcourt tous les maillons de la liste avec le pointeur `prev` et libère chacun d'entre eux avec `delete`. Le serpent lui-même est ensuite supprimé.
- `deleteFruit` : libère la mémoire occupée par le fruit actuel.

#### Limites

- Le fruit peut apparaître directement sur le corps du serpent, car sa génération ne vérifie pas les cases déjà occupées.

- Sur windows, à cause des mauvaises performances de `system("cls")` l'écran a tendance a clignoter


### Fonctions utilitaires (Utils)

Le projet utilise plusieurs fonctions utilitaires communes aux différents jeux. Elles sont regroupées dans un dossier `utils` afin d'éviter de réécrire plusieurs fois le même code. Cela permet également de faciliter la maintenance du projet.

#### `backToMenu`

Cette fonction permet de revenir au menu principal à la fin d'une partie.

Elle commence par utiliser `std::cin.ignore()` avec `std::numeric_limits<std::streamsize>::max()` afin de vider le buffer d'entrée de `cin`. Cela permet notamment de supprimer le retour à la ligne (`\n`) laissé par les saisies précédentes.

Ensuite, la fonction affiche un message demandant au joueur d'appuyer sur Entrée. Elle utilise `std::getline()` pour attendre cette action. L'utilisation de `getline` permet de ne pas demander de caractère particulier : seul le retour à la ligne est nécessaire.

Enfin, `clearScreen()` est appelée pour effacer le terminal avant de revenir au menu.

#### `clearScreen`

Cette fonction permet d'effacer le contenu du terminal. Son fonctionnement dépend du système d'exploitation utilisé.

Elle utilise une directive de préprocesseur `#ifdef _WIN32` pour détecter si le programme est compilé sous Windows :

- Sous Windows, elle exécute la commande `cls`.
- Sous Linux et les autres systèmes Unix, elle exécute la commande `clear`.

La fonction `system()` permet d'exécuter ces commandes directement depuis le programme C++.

#### `getRandomNb`

Cette fonction permet de générer un nombre entier aléatoire compris entre `0` et `max - 1`.

Elle utilise `rand()` de la bibliothèque `<cstdlib>`, puis applique l'opérateur modulo (`% max`) pour limiter le résultat à l'intervalle souhaité.

Cette fonction est notamment utilisée dans le jeu Snake pour générer les coordonnées aléatoires des fruits.

#### `getRandomWord`

Cette fonction permet de sélectionner un mot aléatoire dans un tableau de chaînes de caractères.

Elle reçoit deux paramètres :

- `wordList` : le tableau contenant les mots disponibles.
- `size` : le nombre de mots présents dans le tableau.

Elle génère un indice aléatoire compris entre `0` et `size - 1` avec `rand() % size`, puis récupère le mot correspondant dans le tableau.

Cette fonction est utilisée dans Wordle et le Pendu pour choisir le mot à trouver au début d'une partie.

# 2048

## Géneral 

C'est une version dans le terminal du jeu 2048 :

- une grille de **4 × 4** cases contenant des nombres (0 = case vide) ;
- au départ, **deux tuiles** (2 ou 4) sont placées au hasard ;
- à chaque tour le joueur choisit une direction ; toutes les tuiles glissent **le plus loin possible** dans ce sens, et **deux tuiles de même valeur qui se rencontrent fusionnent** (2+2 → 4, 4+4 → 8, etc.) ;
- une tuile ne peut fusionner **qu'une seule fois par coup** ;
- le **score** augmente de la valeur de chaque tuile créée par une fusion ;
- si le coup a réellement fait bouger quelque chose, une **nouvelle tuile** (90 % de 2, 10 % de 4) apparaît sur une case vide au hasard ;
- **victoire** : une tuile 2048 apparaît (le jeu affiche un message mais on peut continuer) ;
- **défaite** : la grille est pleine et aucune fusion n'est possible ;
- **Échap** quitte la partie.

### Commandes du jeux 

On peut jouer avec differentes touches : z,q,s,d, ou flèche droite, flèche haut, flèche bas, flèche gauche. Echap quitte le jeux. 

| Action | Touches | Code renvoyé par `direction()` |
|---|---|---|
| Droite | `D` ou flèche droite | 100 ou 224 + 77 |
| Haut | `Z` ou flèche haut | 122 ou 224 + 72 |
| Bas | `S` ou flèche bas | 115 ou 224 + 80 |
| Gauche | `Q` ou flèche gauche | 113 ou 224 + 75 |
| Quitter | `Échap` | 27 |

Toute autre touche est ignorée (la fonction `direction()` attend une touche valide).

## Déroulement d'une partie

1. `partie()` initialise le hasard (`srand`), met le score à 0
2. `creerGrille` initalise la grille ( la remplit la grille de 0 )
3. `initGrille` place les deux premières tuiles
4. Boucle de jeu :
   1. `afficherGrille` efface l'écran et dessine la grille, puis `afficherScore` et le rappel « Echap pour quitter »
   2. `victoire` → message de félicitations si une tuile 2048 existe (la partie continue)
   3. `defaite` → message et sortie de la boucle si plus aucun coup n'est possible
   4. `direction` attend la touche du joueur, si c'est Échap, on sort de la boucle 
   5. `deplacer` fait glisser et fusionner les tuiles, met à jour le score, et renvoie `true` si la grille a changé
   6. si la grille a changé, `positionnerNombre` ajoute une nouvelle tuile
5. `system("pause")` laisse la fenêtre ouverte à la fin

## Qui inclut quoi

```
2048.h
├── creerGrille.h
├── afficherGrille.h
├── positionnerNombre.h
│   ├── choisirChiffre.h
│   └── grillePleine.h
├── initGrille.h
│   ├── afficherGrille.h
│   └── positionnerNombre.h
├── direction.h
├── deplacer.h
│   ├── direction.h
│   └── comparer.h
├── score.h
├── victoire.h
└── defaite.h
    └── grillePleine.h
```
---

## Fichier par fichier

### `2048.h` — L'executeur du programme 

`2048.h` contient la fonction `int partie()`, qui deroule la partie. Elle déclare :

- `int tab[4][4]` : la grille ;
- `int score` : le score ;
- `int touche` : la dernière touche lue.

C'est le fichier qui inclut tous les autres.

- ### `creerGrille.h`

`void creerGrille(int tab[][4])` : parcourt toutes les cases et les met à '0'.

- ### `initGrille.h`

`void initGrille(int tab[4][4])` : positionne deux chiffres avec `positionnerNombre`, puis `afficherGrille`.

- ### `afficherGrille.h`

`void afficherGrille(int tab[][4])` : `system("CLS")` efface la console, puis affiche les 16 valeurs ligne par ligne avec `std::setw(5)` pour que les colonnes soient alignées. Les cases vides s'affichent comme `0`.

- ### `score.h`

`void afficherScore(int score)` : affiche le score ainsi que la valeur : `Score : <valeur>`.

- ### `choisirChiffre.h`

`int choisirChiffre()` : renvoie la valeur d'une nouvelle tuile. Un tableau de 10 éléments contient neuf `2` et un `4` ; un indice aléatoire (`rand()%10`) en tire un. Il y a donc 90 % de 2, 10 % de 4.

- ### `grillePleine.h`

`bool grillePleine(int tab[4][4])` : renvoie `false` dès qu'elle trouve une case à `0`, sinon `true`.

- ### `positionnerNombre.h`

`void positionnerNombre(int tab[4][4])` : ajoute une tuile sur une case vide choisie au hasard.

- si la grille est pleine, ne fait rien ;
- sinon tire une ligne et une colonne au hasard ; si la case est vide, y place `choisirChiffre()` ; sinon se rappelle elle-même pour retirer une autre case.

- ### `comparer.h`

`bool comparer(int tab[4][4], int temp[4][4])` : compare la grille actuelle à une copie. Renvoie `true` si au moins une case est différente, `false` si elles sont identiques. Elle sert à savoir si un coup a réellement changé quelque chose.

- ### `direction.h`

`int direction()` : lit une touche au clavier avec `_getch()`et ne return la direction que pour une touche valide.

- renvoie un code ASCII pour les touches z,q,s,d et un code special pour les fleches directionelles, 224 puis un chiffre corespondant a chaque touche.

- si le premier code est `0` (touches de fonction), le deuxième est lu et ignoré ;

- les touches valides sont `Échap` (27), `Z/Q/S/D` et les 4 flèches ; tout le reste est ignoré.

- ### `deplacer.h` — le cœur du jeu

`bool deplacer(int tab[4][4], int x, int &score)` : applique le déplacement correspondant à la touche `x`. Le score est passé en référence pour être modifié. Renvoie `true` si la grille a changé, `false` sinon (y compris pour une touche inconnue).

La fonction contient quatre blocs presque identiques, un par direction. Dans chacun :

1. la grille est copiée dans `temp` (pour la comparaison finale) ;
2. un tableau `bool fusionne[4][4]` (tout à `false`) mémorise les cases qui ont déjà fusionné pendant ce coup ;
3. on parcourt les cases en partant du côté vers lequel les tuiles vont (pour que les tuiles de devant bougent en premier) ;
4. pour chaque tuile non nulle :
   - elle glisse tant que la case suivante est vide (`k` compte le nombre de pas) ;
   - elle fusionne si la case suivante contient la même valeur et n'a pas déjà fusionné : la case d'arrivée double, le score augmente de cette nouvelle valeur, la case d'origine passe à 0, et `fusionne` est mis à `true` ;
   - `k` est remis à 1 pour la tuile suivante ;
5. on renvoie `comparer(tab, temp)`.

| Direction | Touches | Parcours | Sens du glissement |
|---|---|---|---|
| Droite | `D` / → | lignes 3→0, colonnes 3→0 | colonne + 1 |
| Haut | `Z` / ↑ | colonnes 3→0, lignes 0→3 | ligne − 1 |
| Bas | `S` / ↓ | colonnes 0→3, lignes 3→0 | ligne + 1 |
| Gauche | `Q` / ← | lignes 0→3, colonnes 0→3 | colonne − 1 |

Exemple (droite) : `[2, 2, 2, 0]` devient `[0, 0, 2, 4]` et le score augmente de 4. Le 2 de droite fusionne avec celui du milieu, et le troisième 2 ne refusionne pas dans le même coup grâce au tableau `fusionne`.

- ### `victoire.h`

`bool victoire(int tab[4][4])` : return `true` si au moins une case vaut exactement `2048`.

### `defaite.h`

`bool defaite(int tab[4][4])` :

- si la grille n'est pas pleine → `false` (reste des cases libres) ;
- sinon, pour chaque case, on compare avec la voisine de droite et la voisine du dessous : si deux valeurs égales sont côte à côte → `false` (une fusion est encore possible) ;
- sinon → `true` : plus aucun coup possible.

---


# Programme « tictacstack »

## Ce que fait le programme

C'est un morpion à pions empilables (Tic Tac Stack) à deux joueurs, sur le terminal.

- Croix (X) contre Cercles (O), sur une grille de N × N cases ;
- les tailles de la grille (N) et de chaque case sont choisies au lancement ;
- chaque pion a une taille : de 1 jusqu'à `(tailleCase + 1) / 2` ;
- les pions sont dessinés en caractères et centrés dans leur case : la croix est faite de deux diagonales de `X`, le cercle est un contour carré de `O` (un seul `O` pour la taille 1) ;
- règle de pose : dans une case, un pion de taille t ne peut être posé que si le pion actuellement au sommet est de taille t − 1. On empile donc dans l'ordre 1, 2, 3… (par l'un ou l'autre des joueurs). Sur une case vide, seule la taille 1 est possible ;
- victoire : un joueur gagne quand, sur N cases alignées (ligne, colonne ou une des deux diagonales), son pion est au sommet, c'est-à-dire strictement plus grand que celui de l'adversaire dans la case ;
- match nul : quand tous les pions possibles ont été posés sans vainqueur (nombre de coups = N² × nombre de tailles de pion).

### Exemples de tailles

| Taille d'une case | Tailles de pion possibles | Place prise par le plus gros pion |
|---|---|---|
| 3 | 1, 2 | 3 × 3 |
| 4 | 1, 2 | 3 × 3 |
| 5 | 1, 2, 3 | 5 × 5 |

Contraintes de saisie : la grille doit faire au moins 3 × 3, la taille de case doit être ≥ 1, et l'affichage complet (`N × tailleCase + (N − 1)` caractères de côté) doit tenir dans 100 × 100, sinon le programme redemande les deux valeurs.

## Déroulement d'une partie

fonction `Partie` (`4Partie.h`) :

1. `initGrille` demande la taille de la grille puis la taille de chaque case.
2. `debutPartie` initialise le plateau d'affichage (`creerGrille`) puis demande « Qui commence ? » (`croix` ou `cercle`, en minuscules ou majuscules).
3. Le plateau vide est affiché, le nombre total de coups possibles est calculé, et les tableaux logiques des deux joueurs sont initialisés à `"0"`.
4. Boucle tant qu'il n'y a ni victoire des croix, ni victoire des cercles, ni plateau complet :
   1. le joueur courant saisit une taille de pion (`initPion`) puis une colonne et une ligne (`initPos`) ;
   2. `jouerPossible` vérifie la règle « taille au sommet + 1 » ; sinon « Coup impossible ! » et on redemande ;
   3. `jouerPion` dessine le pion, met à jour le tableau logique et réaffiche le plateau ;
   4. le compteur de coups est incrementé, et c'est à l'autre joueur.
5. À la fin, le programme affiche "les croix ont gagnées", "les ronds ont gagnées" ou "Match nul !".

### Les quatre tableaux

Ce sont tous des `std::string [100][100]` créés dans `tictacstack()` :

| Tableau | Rôle | Indices |
|---|---|---|
| `partie` | affichage : les caractères `* - \| + X O` | à partir de 0 |
| `tabX` | logique des croix : ce que chaque case contient pour les croix | à partir de 1 (ligne/colonne du joueur) |
| `tabO` | logique des cercles | à partir de 1 |

Dans les tableaux logiques, une case jamais jouée vaut `"0"` ; une case jouée vaut `"X3"` (croix de taille 3) ou `"O2"` (cercle de taille 2).

## Qui inclut quoi (fichiers réellement utilisés)

```
tictacstack.cpp
└── 4Partie.h
    ├── 2initGrille.h  (via 3debutPartie.h)
    ├── 3debutPartie.h → 1creerGrille.h, initPion.h, initPos.h, 2initGrille.h
    ├── 2afficherGrille.h
    ├── jouerPossible.h → tailleDansCase.h
    ├── jouerPion.h → 2afficherGrille.h, TabPosCroix.h, TabPosCercle.h
    ├── 5victoireX.h / 5victoireO.h → estAuSommet.h → tailleDansCase.h
    └── initTabPosCroix.h / initTabPosCercle.h
```

Structures : `structGrille.h` et `structpos.h` sont incluses un peu partout.

---

## Fichier par fichier

### Fichiers de départ

#### `tictacstack.h`
Contient la déclaration `void tictacstack();` avec son `#ifndef`.

#### `tictacstack.cpp`
Définit `tictacstack()` : crée la structure `grille taille` et les quatre tableaux (`tab`, `partie`, `tabX`, `tabO`), puis appelle `Partie(taille, partie, tabX, tabO)`.


### Préparation de la partie

#### `2initGrille.h`
`grille initGrille(grille & taille)` : demande « Taille de la grille ? » (refuse ≤ 2) et « Taille de chaque case ? » (refuse ≤ 0). Si le plateau complet dépasse 100 caractères de côté, recommence les deux questions. Une saisie non numérique est refusée (« Impossible ! ») : le flux est remis en état avec `cin.clear()` puis la ligne est vidée avec `cin.ignore`. Renvoie la structure remplie.

#### `3debutPartie.h`
`std::string debutPartie(grille & taille, std::string tab[][100])` : construit le plateau d'affichage avec `creerGrille`, puis demande « Qui commence ? » en boucle jusqu'à obtenir `croix` ou `cercle` (la saisie est passée en minuscules). Renvoie ce texte.

#### `1creerGrille.h`
`void creerGrille(grille taille, std::string tab[][100])` : remplit le tableau d'affichage. Taille totale = `N × tailleCase + (N − 1)`. Pour chaque caractère :
- ligne de séparation et pas colonne de séparation → `-` ;
- colonne de séparation et pas ligne → `|` ;
- les deux → `+` ;
- sinon (intérieur d'une case) → `*`.

#### `2afficherGrille.h`
`void afficherGrille(grille taille, std::string tab[][100])` : affiche le tableau.

#### `initTabPosCroix.h` et `initTabPosCercle.h`
Deux fonctions identiques (`grille taille, std::string tab[][100]`) : mettent `"0"` dans toutes les cases logiques de 1 à N. Une pour `tabX`, une pour `tabO`.

### Saisies

#### `initPion.h`
`int initPion(int tailleCase)` : demande « Taille du pion ? » et redemande tant que la valeur n'est pas entre 1 et `(tailleCase + 1) / 2`.

#### `initPos.h`
`position initPos(int tailleGrille)` : demande « Quelle colonne ? » puis « Quelle ligne ? », chacune entre 1 et N. Renvoie une `position`.

### Règles

#### `tailleDansCase.h`
`int tailleDansCase(const std::string & contenu)` : lit la taille du pion dans une case logique. Chaîne de moins de 2 caractères (`"0"`) → 0. Sinon on ignore la première lettre (`X` ou `O`) et on convertit le reste avec `std::stoi` (`"X3"` → 3).

#### `jouerPossible.h`
`bool jouerPossible(position pos, int taillePion, tabX, tabO)` : récupère la taille présente chez les croix et chez les cercles dans la case, prend la plus grande, et renvoie `true` si `taillePion == taillePresente + 1`.

#### `estAuSommet.h`
`bool estAuSommet(tabJoueur, tabAdverse, ligne, colonne)` : `true` si la taille du joueur dans la case est strictement supérieure à celle de l'adversaire.

#### `5victoireX.h` et `5victoireO.h`
`bool victoireX(tabX, tabO, taille)` et `bool victoireO(tabX, tabO, taille)` : même algorithme, avec les rôles des deux joueurs inversés. Elles testent dans l'ordre :
1. chaque ligne : N cases au sommet ?
2. chaque colonne ;
3. la diagonale (1,1) → (N,N) ;
4. l'anti-diagonale (N,1) → (1,N).

Un compteur est incrémenté à chaque case où `estAuSommet` est vrai ; s'il atteint N, la fonction renvoie `true`.

### Jeu d'un coup

#### `jouerPion.h`
`void jouerPion(position pos, grille taille, int taillePion, std::string joueur, std::string partie[][100], std::string tab[][100])` :
1. vérifie que la case est dans la grille et que le pion tient dans la case (`2 × taillePion − 1 ≤ tailleCase`) ;
2. calcule le centre de la case dans le tableau d'affichage : `(colonne − 1) × (tailleCase + 1) + décalage`, avec un décalage de `tailleCase / 2` pour une case impaire, ou `(tailleCase − 1) / 2` pour une case paire (pas de milieu exact, on prend le caractère juste avant) ;
3. dessine le pion : la croix avec quatre diagonales de longueur `taillePion − 1`, le cercle avec les quatre côtés d'un carré de demi-côté `taillePion − 1` (un seul `O` si la taille est 1) ;
4. met à jour le tableau logique du joueur (`TabPosCroix` ou `TabPosCercle`) ;
5. réaffiche le plateau.

#### `TabPosCroix.h` et `TabPosCercle.h`
Écrivent dans le tableau logique : `tab[ligne][colonne] = "X" + taille` (ou `"O" + taille`). Par exemple `"X2"`.

# Programme « tictacstack_v2_finale »

## Ce que fait le programme

C'est la version du morpion à pions empilables (Tic Tac Stack), à deux joueurs, sur le terminal. Par rapport à la version precedente, on a maintenant un stock de pions limité et la possibilité de jouer n'importe quelle taille sur n'importe quelle case.

### Exemples de tailles

| Taille d'une case | Tailles de pion possibles | Place prise par le plus gros pion |
|---|---|---|
| 3 | 1, 2 | 3 × 3 |
| 4 | 1, 2 | 3 × 3 |
| 5 | 1, 2, 3 | 5 × 5 |

Contraintes de saisie : la grille doit faire au moins 3 × 3, la taille de case doit être ≥ 1, et l'affichage complet (`N × tailleCase + (N − 1)` caractères de côté) doit tenir dans 100 × 100, sinon le programme redemande les deux valeurs.

### Règles

- Croix (X) contre Cercles (O) sur une grille de N × N cases (au moins 3 × 3).
- Au lancement, on choisit la taille de la grille, la taille de chaque case, le nombre de pions de chaque taille (le même pour les deux joueurs et pour toutes les tailles) et qui commence.
- Les pions ont une taille de 1 à `(tailleCase + 1) / 2`. La croix est dessinée avec deux diagonales de `X`, le cercle avec un contour carré de `O` (un seul `O` pour la taille 1). Ils sont centrés dans la case.
- Pose d'un pion : un joueur peut poser un pion de taille t sur une case si :
  1. il lui reste au moins un pion de cette taille ;
  2. la case ne contient pas déjà un pion de taille t (ni à lui, ni à l'adversaire).

  Toutes les autres tailles sont autorisées, dans n'importe quel ordre. Une case contient donc au maximum un pion de chaque taille.
- Affichage : à chaque coup, la case est redessinée en partant du plus petit pion jusqu'au plus grand, pour que le plus grand soit visible par-dessus.
- Victoire : un joueur gagne quand, sur N cases alignées (ligne, colonne ou une des deux diagonales), son plus grand pion est strictement plus grand que le plus grand pion de l'adversaire dans la case.
- Fin sans vainqueur : si le joueur dont c'est le tour **ne peut plus rien poser** (plus de stock utilisable, ou chaque taille qu'il lui reste est déjà présente dans toutes les cases), la partie s'arrête sur « Match nul ! », même si l'adversaire aurait encore pu jouer.

### Contraintes de saisie

- grille ≥ 3, taille de case ≥ 1, nombre de pions ≥ 1 ;
- le plateau complet (`N × tailleCase + (N − 1)` caractères de côté) doit tenir dans 100 × 100, sinon les deux tailles sont redemandées ;
- la taille du pion doit être entre 1 et `(tailleCase + 1) / 2`, la colonne et la ligne entre 1 et N ;
- toute saisie non numérique est refusée (« Impossible ! ») ;
- un coup contraire aux règles affiche « Coup impossible ! » et on redemande.

## Déroulement d'une partie

Tout est dans `Partie` (`4Partie.h`) :

1. `initGrille` : taille de la grille et taille des cases.
2. `initNbPions` : nombre de pions de chaque taille.
3. `initStock` est appelée pour chaque joueur : `stock[t]` = nombre de pions de taille t restants.
4. `debutPartie` : construit le plateau d'affichage et demande qui commence.
5. Le plateau vide est affiché, les tableaux logiques `tabX` / `tabO` sont initialisés.
6. Boucle tant qu'il n'y a ni victoire des croix, ni victoire des cercles, ni blocage :
   1. `peutJouer` : si le joueur courant ne peut rien poser → blocage, la boucle s'arrête ;
   2. `afficherStock` montre ses pions restants ;
   3. saisie de la taille (`initPion`) et de la position (`initPos`) jusqu'à ce que `jouerPossible` accepte le coup ;
   4. `jouerPion` met à jour le tableau logique, redessine la case et réaffiche le plateau ;
   5. le stock de cette taille diminue de 1, et c'est au tour de l'autre joueur.
7. Message final : "les croix ont gagnées", "les ronds ont gagnées" ou "Match nul !".

### Les tableaux

`partie` : affichage : les caractères `* - \ + X O` à partir de 0  
`tabX`, `tabO` : logique de chaque joueur  à partir de 1  
`stockX`, `stockO` : pions restants par taille (`int [100]`) taille de pion (1, 2, 3…)

Chaque case de `tabX` / `tabO` est une chaîne de `'0'` et de `'1'` de longueur `taillePionMax + 1`. Le caractère à l'indice t vaut `'1'` si le joueur a un pion de taille t dans la case (l'indice 0 n'est pas utilisé). Exemple : `"0101"` = pions de taille 1 et 3 dans la case.

## Qui inclut quoi

```
tictacstack_v2.h
└── 4Partie.h
    ├── structGrille.h, structpos.h
    ├── 3debutPartie.h → 1creerGrille.h, initPion.h, initPos.h, 2initGrille.h
    ├── 2afficherGrille.h
    ├── jouerPossible.h → estDansCase.h
    ├── jouerPion.h → 2afficherGrille.h, TabPosCroix.h, TabPosCercle.h,
    │                 estDansCase.h, dessinerCroix.h, dessinerCercle.h
    ├── 5victoireX.h / 5victoireO.h → estAuSommet.h → tailleDansCase.h
    ├── initTabPosCroix.h / initTabPosCercle.h
    ├── initNbPions.h, initStock.h, afficherStock.h
    └── peutJouer.h → estDansCase.h
```
---

## Fichier par fichier

### Fichier de départ

- #### `tictacstack_v2.h`
Remplace le couple `tictacstack.cpp` / `tictacstack.h` de la version precedente. Définit `void tictacstack()` : crée la structure `grille taille` et les tableaux, puis appelle `Partie(taille, partie, tabX, tabO)`.

### Préparation de la partie

#### `2initGrille.h`
`grille initGrille(grille & taille)` : demande la taille de la grille (> 2) et la taille de case (> 0), recommence si le plateau dépasse 100 caractères de côté. Rejette les saisies non numériques. Return la structure.

- #### `initNbPions.h`
`int initNbPions()` : demande « Nombre de pions de chaque taille ? » et redemande tant que la valeur est ≤ 0. Ce nombre sert pour les deux joueurs et pour toutes les tailles.

- #### `initStock.h`
`void initStock(grille taille, int nbPions, int stock[])` : met `stock[t] = nbPions` pour chaque taille t de 1 à `(tailleCase + 1) / 2`.

- #### `3debutPartie.h`
`std::string debutPartie(grille & taille, std::string tab[][100])` : construit le plateau d'affichage (`creerGrille`) puis demande « Qui commence ? » jusqu'à `croix` ou `cercle` (insensible à la casse). Return ce texte.

- #### `1creerGrille.h`
`void creerGrille(grille taille, std::string tab[][100])` : remplit le tableau d'affichage, de côté `N × tailleCase + (N − 1)`. Séparateur horizontal `-`, séparateur vertical `|`, croisement `+`, intérieur de case `*`.

- #### `2afficherGrille.h`
`void afficherGrille(grille taille, std::string tab[][100])` : affiche le tableau d'affichage.

- #### `initTabPosCroix.h` et `initTabPosCercle.h`
Mettent dans chaque case logique (de 1 à N) la chaîne `std::string(taillePionMax + 1, '0')`, c'est-à-dire « aucun pion ». Les deux fonctions sont identiques ; l'une sert à `tabX`, l'autre à `tabO`.

- #### `afficherStock.h`
`void afficherStock(grille taille, std::string joueur, int stock[])` : affiche « Pions restants (croix) : » puis une ligne `taille t : nombre` pour chaque taille.

### Saisies

- #### `initPion.h`
`int initPion(int tailleCase)` : demande « Taille du pion ? » entre 1 et `(tailleCase + 1) / 2`.

- #### `initPos.h`
`position initPos(int tailleGrille)` : demande « Quelle colonne ? » puis « Quelle ligne ? », entre 1 et N.

### Règles

- #### `estDansCase.h`
`bool estDansCase(const std::string & contenu, int taille)` : `true` si le caractère à l'indice `taille` de la chaîne logique vaut `'1'` (avec vérification que l'indice est valide). Sert à savoir si un joueur a déjà un pion de cette taille dans la case.

- #### `tailleDansCase.h`
`int tailleDansCase(const std::string & contenu)` : renvoie la taille du plus grand pion du joueur dans la case, c'est-à-dire le plus grand indice dont le caractère vaut `'1'` (0 s'il n'y en a aucun). `"0101"` donne 3.

- #### `estAuSommet.h`
`bool estAuSommet(tabJoueur, tabAdverse, ligne, colonne)` : `true` si le plus grand pion du joueur dans la case est strictement plus grand que celui de l'adversaire.

- #### `jouerPossible.h`
`bool jouerPossible(position pos, int taillePion, tabX, tabO, int stock[])` : renvoie `true` si le joueur a encore du stock pour cette taille et si cette taille n'est présente dans la case ni chez les croix ni chez les cercles.

- #### `peutJouer.h`
`bool peutJouer(grille taille, int stock[], tabX, tabO)` : cherche s'il existe au moins un coup possible : une taille qu'il reste au joueur et une case où cette taille est libre. Sert à détecter le blocage.

- #### `5victoireX.h` et `5victoireO.h`
Même algorithme pour chaque joueur (rôles inversés). Elles testent les lignes, les colonnes, la diagonale et l'anti-diagonale : si N cases consécutives vérifient `estAuSommet`, la fonction renvoie `true`.

### Jouer un coup

- #### `jouerPion.h`
`void jouerPion(position pos, grille taille, int taillePion, std::string joueur, std::string partie[][100], tabX, tabO)` :
1. vérifie que la case est dans la grille et que le pion tient dans la case ;
2. calcule le centre de la case dans le tableau d'affichage (milieu exact pour une case impaire, caractère juste avant le milieu pour une case paire) ;
3. met à jour le tableau logique du joueur (`TabPosCroix` ou `TabPosCercle`) ;
4. redessine toute la case : pour chaque taille de 1 au maximum, dessine la croix puis le cercle correspondants si présents (`dessinerCroix`, `dessinerCercle`). Le plus grand est dessiné en dernier, donc visible par-dessus ;
5. réaffiche le plateau.

- #### `dessinerCroix.h`
`void dessinerCroix(partie, posfinalX, posfinalY, taillePion)` : écrit un `X` au centre puis quatre diagonales de longueur `taillePion − 1`.

- #### `dessinerCercle.h`
`void dessinerCercle(partie, posfinalX, posfinalY, taillePion)` : taille 1 → un seul `O` ; sinon quatre côtés d'un carré de demi-côté `taillePion − 1`, tracés avec des `O`.

- #### `TabPosCroix.h` et `TabPosCercle.h`
Passent à `'1'` le caractère d'indice `taillePion` dans la chaîne logique de la case. Les deux sont identiques.

---
