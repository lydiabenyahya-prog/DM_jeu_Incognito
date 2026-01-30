#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>//pour miniscule et majuscule


#define TAILLE 5  // Taille du plateau de jeu
#define TAILLE_MAX 100 // Taille ligne dans fichier
#define MAX_MOVES 100 // Maximum de mouvements à enregistrer 


typedef enum { BLANC, NOIR} Couleur;  // Les deux couleurs possibles
typedef enum { CHEVALIER, ESPION,CHATEAU} Type;  // Les deux types de pions

// Structure pour représenter un pion
typedef struct {
    Type type;      // Type de pion (chevalier ou espion)
    Couleur couleur; // Couleur du pion (blanc ou noir)
} Pion;

// Structure pour représenter une case du plateau
typedef struct {
    int x, y;  // Coordonnées de la case sur le plateau
} Case;

// Structure pour le jeu
typedef struct {
    Pion* plateau[TAILLE][TAILLE];  // Plateau de jeu
    Couleur joueur_actuel; // Joueur qui doit jouer (blanc ou noir)
    char espion_blanc[3];  // Position de l'espion blanc, par exemple "a1"
    char espion_noir[3];// Position de l'espion noir
    char* historique_moves[MAX_MOVES];// Historique des mouvements 
} Jeu;

//structure pour representé les cordonnees
typedef struct {
    int colonne; //  1-5
    int ligne; // indice de tableau
    int valide;

} Coordonnees;

// Les historie des deplacements 
void ajouter_historique_move(Jeu* jeu, const char* move) {
    /*Fonction pour ajouter un deplacement a l'historique des mouvements du jeu.
    Arguments : 
    - Jeu* jeu : Pointeur vers la structure de jeu contenant l'historique des mouvements.
    - const char* move : Chaine de caracteres representant le deplacement a ajouter.
    Valeur de retour : Aucune.
    Effets de bord : Modifie l'historique des mouvements dans la structure Jeu.
    Exemple : Si move est "e2-e4", cette fonction l'ajoutera a l'historique si un emplacement est disponible */
    for (int i = 0; i < MAX_MOVES; i++) {
        if (jeu->historique_moves[i] == NULL) {
            jeu->historique_moves[i] = strdup(move); // Assurez-vous d'inclure <string.h>
            break;
        }
    }
}

// Vérifie que les coordonnées sont valides
int coordonneesValides(int x, int y) {
    /*Fonction pour verifier si les coordonnees (x, y) sont valides dans le plateau de jeu.
    Arguments : 
    int x : Coordonnee x a verifier.
    int y : Coordonnee y a verifier.
        Valeur de retour : int : Retourne 1 si les coordonnees sont valides, 0 sinon.
    Effets de bord : Aucun.*/
    return x >= 0 && x < TAILLE && y >= 0 && y < TAILLE;
}

//Deplace vallide chevalier
int est_deplacement_valide_chevalier(Pion* plateau[TAILLE][TAILLE], int x_depart, int y_depart, int x_arrivee, int y_arrivee) {
    /*Fonction pour verifier si un deplacement pour un chevalier est valide sur le plateau.
     Arguments : 
     - Pion* plateau[TAILLE][TAILLE] : Plateau de jeu contenant les pions.
     - int x_depart : Coordonnee x de depart.
     - int y_depart : Coordonnee y de depart.
     - int x_arrivee : Coordonnee x d'arrivee.
     - int y_arrivee : Coordonnee y d'arrivee.
    Valeur de retour : int : Retourne 1 si le deplacement est valide, 0 sinon.
    Effets de bord : Aucun*/

    int dx = abs(x_arrivee - x_depart);
    int dy = abs(y_arrivee - y_depart);
 
    // Vérifier si le déplacement est en ligne droite ou en diagonale
    if (dx == dy || dx == 0 || dy == 0) {
        // Vérifier si le chemin est libre
        int pas_x = (x_arrivee > x_depart) ? 1 : ((x_arrivee < x_depart) ? -1 : 0);
        int pas_y = (y_arrivee > y_depart) ? 1 : ((y_arrivee < y_depart) ? -1 : 0);
        
        int x = x_depart + pas_x;
        int y = y_depart + pas_y;
        
        while (x != x_arrivee || y != y_arrivee) {
            if (plateau[x][y] != NULL) {
                return 0; // Chemin bloqué
            }
            x += pas_x;
            y += pas_y;
        }
        return 1; // Déplacement valide
    }
    return 0; // Déplacement non valide
}

// Deplace_ESPION_valide
int est_deplacement_valide_espion(Pion* plateau[TAILLE][TAILLE], int x_depart, int y_depart, int x_arrivee, int y_arrivee) {
    /*Fonction pour verifier si un deplacement pour un espion est valide sur le plateau.
    Arguments : 
    - Pion* plateau[TAILLE][TAILLE] : Plateau de jeu contenant les pions.
     - int x_depart : Coordonnee x de depart.
     - int y_depart : Coordonnee y de depart.
     - int x_arrivee : Coordonnee x d'arrivee.
     - int y_arrivee : Coordonnee y d'arrivee.
     Valeur de retour : int : Retourne 1 si le deplacement est valide, 0 sinon.
     Effets de bord : Aucun.*/
    
    int dx = abs(x_arrivee - x_depart);
    int dy = abs(y_arrivee - y_depart);
    
    if (dx <= 2 && dy <= 2) {
        return est_deplacement_valide_chevalier(plateau, x_depart, y_depart, x_arrivee, y_arrivee);
    }
    return 0;

}

// Fonction pour convertir les coordonnées
Coordonnees convertir_coordonnees(char* input) {
    /* Fonction pour convertir une chaine de caracteres en coordonnees de jeu.
        Arguments : 
        char* input : Chaine de caracteres a convertir.
        Valeur de retour : Coordonnees : Structure contenant les coordonnees et un indicateur de validite.
        Effets de bord : Aucun*/

    Coordonnees result = {-1, -1, 0};  // Initialisation avec valeurs invalides

    if (input == NULL || strlen(input) < 2) {
        return result;
    }

    // Conversion de la colonne (lettre)
    char colonne = tolower(input[0]);  
    if (colonne >= 'a' && colonne <= 'e') {
        result.colonne = colonne - 'a';  
    } else {
        return result;
    }

    // Conversion de la ligne (nombre)
    if (input[1] >= '1' && input[1] <= '5') {
        result.ligne = input[1] - '1';  
    } else {
        return result;
    }

    result.valide = 1;
    return result;
}

// convertir en string 
void coordonneesEnString(Coordonnees coord, char* buffer, size_t bufferSize) {
    /* Fonction pour convertir une structure de coordonnees en une chaine de caracteres.
    Arguments : 
    - Coordonnees coord : Structure de coordonnees a convertir.
     - char* buffer : Buffer dans lequel la chaine sera ecrite.
     - size_t bufferSize : Taille du buffer.
     Valeur de retour : Aucune.
     Effets de bord : Modifie le contenu du buffer en fonction des coordonnees.
    Exemple : Si coord est valide et represente (0, 0), buffer contiendra "a1". Si coord est invalide, buffer contiendra "Invalide".*/
    if (coord.valide) {
        snprintf(buffer, bufferSize, "%c%d", 'a' + coord.colonne, coord.ligne + 1); // Ajout de 1 pour les humains
    } else {
        snprintf(buffer, bufferSize, "Invalide");
    }
}

// sauvgarde partie 
void sauvegarder_partie(Jeu* jeu, const char* nom_fichier) {
    /* Fonction pour sauvegarder l'etat actuel de la partie dans un fichier.
   Arguments : 
   - Jeu* jeu : Pointeur vers la structure de jeu contenant l'etat de la partie.
    - const char* nom_fichier : Nom du fichier dans lequel sauvegarder la partie.
    Valeur de retour : Aucune.
    Effets de bord : Crée ou modifie un fichier pour enregistrer l'etat de la partie.
    Exemple : Si nom_fichier est "sauvegarde.txt", l'etat de la partie sera sauvegardé dans ce fichier. */

    FILE* fichier = fopen(nom_fichier, "w");
    if (!fichier) {
        perror("Erreur lors de l'ouverture du fichier pour sauvegarde");
        return;
    }

    // Enregistrer la position initiale des espions
    fprintf(fichier, "B %s\n", jeu->espion_blanc); // Position de l'espion blanc
    fprintf(fichier, "N %s\n", jeu->espion_noir); // Position de l'espion noir
    fprintf(fichier, "%c\n", (jeu->joueur_actuel == BLANC) ? 'B' : 'N'); // Joueur qui commence

    // Enregistrer chaque mouvement effectué
    for (int i = 0; i < MAX_MOVES; i++) {
        if (jeu->historique_moves[i] != NULL) {
            fprintf(fichier, "%s\n", jeu->historique_moves[i]);
        }
    }

    // Enregistrer le gagnant
    fprintf(fichier, "%c\n", (jeu->joueur_actuel == BLANC) ? 'B' : 'N');

    fclose(fichier);
    printf("Partie sauvegardée dans %s\n", nom_fichier);
}

// Deplace pion 
int deplacerPion(Jeu* jeu, char* depart_input, char* arrivee_input) {
    /* Fonction pour deplacer un pion sur le plateau.
    Arguments : 
    - Jeu* jeu : Pointeur vers la structure de jeu contenant le plateau.
    - char* depart_input : Chaine de caracteres représentant la case de départ.
    - char* arrivee_input : Chaine de caracteres représentant la case d'arrivée.
    Valeur de retour : int : Retourne 1 si le deplacement est réussi, 0 sinon.
    Effets de bord : Modifie l'état du plateau en deplaçant un pion.
    Exemple : Si depart_input est "a2" et arrivee_input est "a3", le pion sera déplacé de a2 à a3. */

    // Étape 1: Conversion des coordonnées
    Coordonnees depart = convertir_coordonnees(depart_input);
    Coordonnees arrivee = convertir_coordonnees(arrivee_input);
    
    // Vérification des coordonnées
    if (!depart.valide || !arrivee.valide) {
        printf("Les coordonnées sont hors limites ou invalides.\n");
        return 0;
    }

    // Étape 2: Vérification de la présence d'un pion à la case de départ
    Pion* pion = jeu->plateau[depart.ligne][depart.colonne];
    if (pion == NULL) {
        printf("Aucun pion à cette case de départ (%c%d) !\n", depart_input[0], depart_input[1]);
        return 0;
    }

    // Étape 3: Vérification que le pion appartient au joueur actuel
    if (pion->couleur != jeu->joueur_actuel) {
        printf("Ce pion n'appartient pas au joueur actuel !\n");
        return 0;
    }

    // Étape 4: Vérification du déplacement selon le type de pion
    int deplacement_valide = 0;
    if (pion->type == CHEVALIER) {
        deplacement_valide = est_deplacement_valide_chevalier(jeu->plateau, depart.ligne, depart.colonne, arrivee.ligne, arrivee.colonne);
    } else if (pion->type == ESPION) {
        deplacement_valide = est_deplacement_valide_espion(jeu->plateau, depart.ligne, depart.colonne, arrivee.ligne, arrivee.colonne);
    }

    if (!deplacement_valide) {
        printf("Déplacement non valide pour ce type de pion !\n");
        return 0;
    }

    // Étape 5: Vérification de la case d'arrivée
    Pion* pion_destination = jeu->plateau[arrivee.ligne][arrivee.colonne];
    if (pion_destination != NULL) {
        if (pion_destination->couleur == pion->couleur) {
            printf("La case d'arrivée (%c%d) est occupée par un de vos pions !\n", arrivee_input[0], arrivee_input[1]);
            return 0;
        } else {
            printf("Capture d'un pion adverse en (%c%d) !\n", arrivee_input[0], arrivee_input[1]);
            free(pion_destination);  // Libérer la mémoire du pion adverse capturé
        }
    }

    // Étape 6: Effectuer le déplacement
        jeu->plateau[arrivee.ligne][arrivee.colonne] = pion;  // Déplacer le pion vers la case d'arrivée
        jeu->plateau[depart.ligne][depart.colonne] = NULL;     // Vider la case de départ
        printf("Déplacement effectué de (%c%d) à (%c%d)\n", depart_input[0], depart_input[1], arrivee_input[0], arrivee_input[1]);

        // Enregistrer le mouvement dans l'historique
        char move[100];
        char depart_string[20]; // Buffer pour la représentation de depart
        char arrivee_string[20]; // Buffer pour la représentation de arrivee

        // Convertir les coordonnées en chaînes de caractères
        coordonneesEnString(depart, depart_string, sizeof(depart_string));
        coordonneesEnString(arrivee, arrivee_string, sizeof(arrivee_string));

        // Formater la chaîne pour l'historique
        snprintf(move, sizeof(move), "D %s -> %s", depart_string, arrivee_string);
        ajouter_historique_move(jeu, move);

    
    return 1;  // Déplacement réussi
}

// Fonction interroger pion
int interrogerPion(Jeu* jeu, char* interrogateur_input, char* interroge_input) {
    /* Fonction pour interroger un pion adverse.
   Arguments : 
    - Jeu* jeu : Pointeur vers la structure de jeu contenant le plateau.
    - char* interrogateur_input : Chaine de caracteres représentant la case du pion interrogateur.
    - char* interroge_input : Chaine de caracteres représentant la case du pion à interroger.
    Valeur de retour : int : Retourne 0 si l'interrogation échoue, 1 si le pion est perdu, 2 si un espion est découvert, 3 si le joueur perd la partie.
    Effets de bord : Modifie l'état du plateau et peut entraîner la victoire ou la défaite d'un joueur.
    Exemple : Si interrogateur_input est "b2" et interroge_input est "c2", l'interrogation sera effectuée. */

    // Conversion des coordonnées
    Coordonnees pos_interrogateur = convertir_coordonnees(interrogateur_input);
    Coordonnees pos_interroge = convertir_coordonnees(interroge_input);

    // Vérification de la validité des coordonnées
    if (!pos_interrogateur.valide || !pos_interroge.valide) {
        printf("Coordonnées invalides!\n");
        return 0;
    }

    // Vérification de la présence d'un pion interrogateur
    Pion* p_interrogateur = jeu->plateau[pos_interrogateur.ligne][pos_interrogateur.colonne];
    if (p_interrogateur == NULL || p_interrogateur->couleur != jeu->joueur_actuel) {
        printf("Pas de pion allié en case %s!\n", interrogateur_input);
        return 0;
    }

    // Vérification de la présence d'un pion à interroger
    Pion* p_interroge = jeu->plateau[pos_interroge.ligne][pos_interroge.colonne];
    if (p_interroge == NULL) {
        printf("Pas de pion à interroger en case %s!\n", interroge_input);
        return 0;
    }

    // Vérification que le pion interrogé est un pion adverse
    if (p_interroge->couleur == jeu->joueur_actuel) {
        printf("Vous ne pouvez pas interroger vos propres pions!\n");
        return 0;
    }

    // Vérification de la distance d'interrogation (cases adjacentes)
    int dx = abs(pos_interroge.ligne - pos_interrogateur.ligne);
    int dy = abs(pos_interroge.colonne - pos_interrogateur.colonne);
    if (!(dx <= 1 && dy <= 1 && (dx + dy > 0))) {
        printf("L'interrogation n'est possible que sur une case adjacente!\n");
        return 0;
    }

    // Traitement du résultat de l'interrogation
    if (p_interroge->type == ESPION) {
        printf("ESPION DÉCOUVERT en %s! Le joueur %s gagne la partie!\n", 
               interroge_input, 
               (jeu->joueur_actuel == BLANC) ? "blanc" : "noir");
        return 2; // Code spécial pour victoire par découverte d'espion
    } else {
        printf("Le pion en %s n'est pas un espion.\n", interroge_input);
        printf("Le pion interrogateur en %s est perdu!\n", interrogateur_input);

        // Vérifier si le pion perdu était un espion
        if (p_interrogateur->type == ESPION) {
            printf("Le joueur %s perd la partie car il a perdu son espion!\n",
                   (jeu->joueur_actuel == BLANC) ? "blanc" : "noir");
            free(p_interrogateur);
            jeu->plateau[pos_interrogateur.ligne][pos_interrogateur.colonne] = NULL;
            return 3; // Code spécial pour défaite par perte d'espion
        }

        // Supprimer le pion interrogateur
        free(p_interrogateur);
        jeu->plateau[pos_interrogateur.ligne][pos_interrogateur.colonne] = NULL;
        return 1; // Interrogation effectuée, pion perdu
    }
}
// Fonction créer pion
Pion* creerPion(Type type, Couleur couleur) {
    /* Fonction pour créer un nouveau pion.
   Arguments : 
    - Type type : Type du pion à créer.
    - Couleur couleur : Couleur du pion à créer.
    Valeur de retour : Pion* : Retourne un pointeur vers le pion créé, ou NULL en cas d'échec.
    Effets de bord : Alloue de la mémoire pour un nouveau pion.
    Exemple : Si type est CHEVALIER et couleur est BLANC, un pion chevalier blanc sera créé. */

    Pion* pion = (Pion*)malloc(sizeof(Pion));  // Allouer de la mémoire pour un pion
    if (pion != NULL) {
        pion->type = type;      // Attribuer le type
        pion->couleur = couleur; // Attribuer la couleur
    }
    return pion;  // Retourner le pion créé
}

// Fonction place pion plateau
void placerPion(Jeu* jeu, Pion* pion, int x, int y) {
    /* Fonction pour placer un pion sur le plateau à une position donnée.
   Arguments : 
    - Jeu* jeu : Pointeur vers la structure de jeu contenant le plateau.
    - Pion* pion : Pointeur vers le pion à placer.
    - int x : Coordonnée x de la case où placer le pion.
    - int y : Coordonnée y de la case où placer le pion.
    Valeur de retour : Aucune.
    Effets de bord : Modifie l'état du plateau en plaçant le pion à la position spécifiée. */
    jeu->plateau[x][y] = pion;  // Placer le pion dans la case (x, y)
}

// Fonction initialiser pions plateau position spécifique
void initialiserPions(Jeu* jeu) {
    /* Fonction pour initialiser les pions sur le plateau à des positions spécifiques.
    Arguments : 
    - Jeu* jeu : Pointeur vers la structure de jeu contenant le plateau.
    Valeur de retour : Aucune.
    Effets de bord : Place les pions sur le plateau à des positions prédéfinies. */

    // Placement manuel des pions noirs
    placerPion(jeu, creerPion(ESPION, NOIR), 0, 2);  // Espion noir en c1

    placerPion(jeu, creerPion(CHEVALIER, NOIR), 0, 3);  // Chevalier noir en d1
    placerPion(jeu, creerPion(CHEVALIER, NOIR), 1, 3);  // Chevalier noir en d2
    placerPion(jeu, creerPion(CHEVALIER, NOIR), 1, 4);  // Chevalier noir en e2
    placerPion(jeu, creerPion(CHATEAU, NOIR), 0, 4);  // Château noir en e1
    placerPion(jeu, creerPion(CHEVALIER, NOIR), 2, 4);  // Chevalier noir en e3

    // Placement manuel des pions blancs
    placerPion(jeu, creerPion(CHEVALIER, BLANC), 2, 0);  // Chevalier blanc en a3
    placerPion(jeu, creerPion(CHEVALIER, BLANC), 3, 0);  // Chevalier blanc en a4
    placerPion(jeu, creerPion(CHEVALIER, BLANC), 3, 1);  // Chevalier blanc en b4
    placerPion(jeu, creerPion(CHATEAU, BLANC), 4, 0);  // Château blanc en a5
    placerPion(jeu, creerPion(CHEVALIER, BLANC), 4, 1);  // Chevalier blanc en b5
    placerPion(jeu, creerPion(ESPION, BLANC), 4, 2);  // Espion blanc en c5
}

// Fonction initialiser  plateau
void initialiserPlateau(Jeu* jeu) {
    /* Fonction pour initialiser le plateau de jeu en le vidant et en plaçant les pions.
    Arguments : 
    - Jeu* jeu : Pointeur vers la structure de jeu contenant le plateau.
    Valeur de retour : Aucune.
    Effets de bord : Vide le plateau et place les pions à leurs positions initiales. */

    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            jeu->plateau[i][j] = NULL;
        }
    }
    initialiserPions(jeu);  // Placer les pions sur le plateau
}

// Fonction afficher plateau 
void afficherPlateau(Jeu* jeu) {
    /* Fonction pour afficher l'état actuel du plateau de jeu.
    Arguments : 
    - Jeu* jeu : Pointeur vers la structure de jeu contenant le plateau.
    Valeur de retour : Aucune.
    Effets de bord : Affiche le plateau dans la console, représentant les pions et les cases vides.
    Exemple : Affiche le plateau avec les pions en place, utilisant des symboles pour chaque type de pion. */
    
    printf("\n");
    printf("B I E N V E N U DANS I N C O N I T O  JUSTE EN ASCII\n");

    // Afficher les lettres des colonnes
    printf("     a   b   c   d   e\n");
    for (int i = 0; i < TAILLE; i++) {
        printf("   +---+---+---+---+---+\n");
        printf(" %d |", i + 1);
        for (int j = 0; j < TAILLE; j++) {
            Pion* p = jeu->plateau[i][j];
            if (p == NULL) {
                printf("   |");  // Case vide
            } else if (p->type == ESPION) {
                printf(" E |");  // Espion
            } else if (p->type == CHATEAU) {
                if (p->couleur == BLANC) {
                    printf(" C |");  // Château blanc
                } else {
                    printf(" c |");  // Château noir
                }
            } else if (p->couleur == BLANC) {
                printf(" B |");  // Chevalier blanc
            } else {
                printf(" N |");  // Chevalier noir
            }
        }
        printf("\n");
    }
    printf("   +---+---+---+---+---+\n");
}

// Fonction vérifier fin partie 
int verifierFinPartie(Jeu* jeu) {
    /* Fonction pour vérifier si la partie est terminée.
    Arguments : 
    - Jeu* jeu : Pointeur vers la structure de jeu contenant le plateau.
    Valeur de retour : int : Retourne 1 si la partie est terminée, 0 sinon.
    Effets de bord : Affiche un message indiquant le résultat de la partie si elle est terminée.
    Exemple : Vérifie si un espion a capturé un château ou si un joueur a perdu son espion. */

    // 1. Vérifier si un espion est dans le château adverse
    // Château noir en e1 (0,4)
    if (jeu->plateau[0][4] != NULL) {
        Pion* pion = jeu->plateau[0][4];
        if (pion->type == ESPION && pion->couleur == BLANC) {
            printf("\n=== FIN DE LA PARTIE ===\n");
            printf("Le joueur BLANC a gagné en capturant le château noir avec son espion!\n");
            return 1;
        }
        // Si une pièce non-espion entre dans le château, elle est perdue
        else if (pion->couleur == BLANC) {
            printf("Une pièce blanche non-espion est entrée dans le château noir. Elle est perdue!\n");
            free(pion);
            jeu->plateau[0][4] = NULL;
        }
    }

    // Château blanc en a5 (4,0)
    if (jeu->plateau[4][0] != NULL) {
        Pion* pion = jeu->plateau[4][0];
        if (pion->type == ESPION && pion->couleur == NOIR) {
            printf("\n=== FIN DE LA PARTIE ===\n");
            printf("Le joueur NOIR a gagné en capturant le château blanc avec son espion!\n");
            return 1;
        }
        // Si une pièce non-espion entre dans le château, elle est perdue
        else if (pion->couleur == NOIR) {
            printf("Une pièce noire non-espion est entrée dans le château blanc. Elle est perdue!\n");
            free(pion);
            jeu->plateau[4][0] = NULL;
        }
    }

    // 2. Vérifier si un joueur n'a plus d'espion
    int espion_blanc_present = 0;
    int espion_noir_present = 0;

    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            if (jeu->plateau[i][j] != NULL && jeu->plateau[i][j]->type == ESPION) {
                if (jeu->plateau[i][j]->couleur == BLANC) {
                    espion_blanc_present = 1;
                } else {
                    espion_noir_present = 1;
                }
            }
        }
    }

    if (!espion_blanc_present) {
        printf("\n=== FIN DE LA PARTIE ===\n");
        printf("Le joueur NOIR a gagné car le joueur BLANC a perdu son espion!\n");
        return 1;
    }

    if (!espion_noir_present) {
        printf("\n=== FIN DE LA PARTIE ===\n");
        printf("Le joueur BLANC a gagné car le joueur NOIR a perdu son espion!\n");
        return 1;
    }

    return 0;  // La partie continue
}

// Fonction changer joueur
void changerJoueur(Jeu* jeu) {
    /* Fonction pour changer le joueur actuel.
   Arguments : 
    - Jeu* jeu : Pointeur vers la structure de jeu contenant l'information sur le joueur actuel.
    Valeur de retour : Aucune.
    Effets de bord : Modifie le joueur actuel dans la structure de jeu.
    Exemple : Si le joueur actuel est BLANC, il devient NOIR, et vice versa. */

    jeu->joueur_actuel = (jeu->joueur_actuel == BLANC) ? NOIR : BLANC;
}

// Fonction charge partie
void charger_partie(Jeu* jeu, const char* nom_fichier) {
    /* Fonction pour charger une partie à partir d'un fichier.
    Arguments : 
    - Jeu* jeu : Pointeur vers la structure de jeu dans laquelle charger l'état de la partie.
    - const char* nom_fichier : Nom du fichier à partir duquel charger la partie.
    Valeur de retour : Aucune.
    Effets de bord : Modifie l'état de la partie en chargeant les informations depuis le fichier.
    Exemple : Charge les positions des espions, le joueur qui commence, et l'historique des mouvements. */

    FILE* fichier = fopen(nom_fichier, "r");
    if (!fichier) {
        perror("Erreur lors de l'ouverture du fichier");
        return;
    }

    char ligne[100];
    
    // Charger la position de l'espion blanc
    fgets(ligne, sizeof(ligne), fichier);
    sscanf(ligne, "B %s", jeu->espion_blanc); // Assurez-vous que le format est correct

    // Charger la position de l'espion noir
    fgets(ligne, sizeof(ligne), fichier);
    sscanf(ligne, "N %s", jeu->espion_noir);

    // Charger le joueur qui commence
    fgets(ligne, sizeof(ligne), fichier);
    char joueur_commencant;
    sscanf(ligne, "%c", &joueur_commencant);
    jeu->joueur_actuel = (joueur_commencant == 'B') ? BLANC : NOIR;

    // Charger les mouvements
    while (fgets(ligne, sizeof(ligne), fichier)) {
        // Ignorer la dernière ligne qui contient le gagnant
        if (ligne[0] == 'B' || ligne[0] == 'N') break;
        // Enregistrer le mouvement dans l'historique
        ajouter_historique_move(jeu, ligne);
    }

    fclose(fichier);
    printf("Partie chargée depuis %s\n", nom_fichier);
}

// Fonction pour vider le tampon d'entrée
void viderTampon() {
    /* Fonction pour vider le tampon d'entrée standard.
   Arguments : Aucune.
    Valeur de retour : Aucune.
    Effets de bord : Lit et ignore tous les caractères restants dans le tampon d'entrée jusqu'à la fin de la ligne.
    Exemple : Utilisé pour éviter des entrées indésirables après une saisie utilisateur. */
    
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/************************************************************************************/
// Fonction principale du jeu
int main() {
    Jeu jeu;  
    jeu.joueur_actuel = BLANC;  
    strcpy(jeu.espion_blanc, "a1");  // Initialisez la position de l'espion blanc
    strcpy(jeu.espion_noir, "h8");   // Initialisez la position de l'espion noir

    initialiserPlateau(&jeu);  
    afficherPlateau(&jeu);  

    int partie_terminee = 0;
    
    while (!partie_terminee) {
        int action_valide = 0;
        printf("\nJoueur %s, voulez-vous déplacer (d), interroger (i), sauvegarder (s) ou charger (c) ?\n",
               (jeu.joueur_actuel == BLANC) ? "blanc" : "noir");
        char action;
        scanf(" %c", &action);
        viderTampon();

        if (action == 'd') {
            char depart[3], arrivee[3];
            
            printf("Entrez la case de départ (ex: a1) : ");
            scanf("%2s", depart);
            viderTampon();
            
            printf("Entrez la case d'arrivée (ex: b2) : ");
            scanf("%2s", arrivee);
            viderTampon();

            if (deplacerPion(&jeu, depart, arrivee)) {
                action_valide = 1;
                if (verifierFinPartie(&jeu)) {
                    partie_terminee = 1;
                    break;  
                }
            } else {
                printf("Déplacement invalide.\n");
            }
        }
        else if (action == 'i') {
            char interrogateur[3], interroge[3];

            printf("Entrez la case de l'interrogateur (ex: a1) : ");
            scanf("%2s", interrogateur);
            viderTampon();

            printf("Entrez la case du pion à interroger (ex: b2) : ");      
            scanf("%2s", interroge);
            viderTampon();

            int resultat = interrogerPion(&jeu, interrogateur, interroge);
            if (resultat == 2) {
                printf("Partie terminée - Victoire par découverte d'espion!\n");
                partie_terminee = 1;
                break;
            } else if (resultat == 3) {
                printf("Partie terminée - Défaite par perte d'espion!\n");
                partie_terminee = 1;
                break;
            } else if (resultat == 1) {
                action_valide = 1;
            }
        }
        else if (action == 's') { 
            char fichier_sauvegarde[100]; 
            printf("Entrez le nom du fichier de sauvegarde : ");
            scanf("%s", fichier_sauvegarde);
            viderTampon();
            sauvegarder_partie(&jeu, fichier_sauvegarde);
            printf("Partie sauvegardée dans %s\n", fichier_sauvegarde);
        }
        else if (action == 'c') {
            char fichier_sauvegarde[100]; 
            printf("Entrez le nom du fichier à charger : ");
            scanf("%s", fichier_sauvegarde);
            viderTampon();
            charger_partie(&jeu, fichier_sauvegarde);
            printf("Partie chargée depuis %s\n", fichier_sauvegarde);
            afficherPlateau(&jeu); // Montre le plateau après chargement
        }

        if (action_valide && !partie_terminee) {
            changerJoueur(&jeu);
            afficherPlateau(&jeu);
        }
    }

    printf("\nÉtat final du plateau :\n");
    afficherPlateau(&jeu);
    printf("\n=== FIN DE LA PARTIE ===\n");

    return 0;
}