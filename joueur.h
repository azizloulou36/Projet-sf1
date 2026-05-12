/**
 * @file joueur.h
 * @brief Déclaration de la structure Joueur et des fonctions de gestion du joueur.
 * @author Mohamed Aziz Loulou
 * @version 1.0
 * @date 2026
 *
 * Ce fichier contient la structure Joueur ainsi que les prototypes
 * des fonctions qui permettent d'initialiser, afficher, déplacer
 * et faire sauter un joueur dans le jeu SDL2.
 */

#ifndef JOUEUR_H
#define JOUEUR_H

#include <SDL2/SDL.h>

/**
 * @struct Joueur
 * @brief Structure qui représente un joueur dans le jeu.
 */
typedef struct {
    float x, y;           /*!< Position du joueur sur l'écran */
    float vitesse;        /*!< Vitesse horizontale du joueur */
    int direction;        /*!< Direction du joueur */
    int up;               /*!< Indique si le joueur est en l'air */
    int saut;             /*!< Indique si le joueur doit sauter */
    int vies;             /*!< Nombre de vies du joueur */
    int score;            /*!< Score du joueur */
    SDL_Texture *texture; /*!< Texture utilisée pour afficher le joueur */
    SDL_Rect source;      /*!< Rectangle source de l'image du joueur */
    int largeur, hauteur; /*!< Dimensions du joueur */
} Joueur;

/**
 * @brief Initialise un joueur.
 * @param j Pointeur vers le joueur à initialiser.
 * @param renderer Renderer SDL utilisé pour créer la texture.
 * @param imagePath Chemin de l'image du joueur.
 * @param xDepart Position initiale du joueur sur l'axe X.
 * @return Rien.
 */
void initJoueur(Joueur *j, SDL_Renderer *renderer, const char *imagePath, float xDepart);

/**
 * @brief Affiche un joueur à l'écran.
 * @param j Joueur à afficher.
 * @param renderer Renderer SDL utilisé pour l'affichage.
 * @return Rien.
 */
void afficherJoueur(Joueur j, SDL_Renderer *renderer);

/**
 * @brief Déplace le joueur horizontalement.
 * @param j Pointeur vers le joueur à déplacer.
 * @param dt Temps écoulé entre deux images.
 * @return Rien.
 */
void deplacerJoueur(Joueur *j, Uint32 dt);

/**
 * @brief Gère le saut et la gravité du joueur.
 * @param j Pointeur vers le joueur.
 * @param dt Temps écoulé entre deux images.
 * @param solY Position du sol sur l'axe Y.
 * @return Rien.
 */
void sautJoueur(Joueur *j, Uint32 dt, int solY);

#endif
