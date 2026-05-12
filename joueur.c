/**
 * @file joueur.c
 * @brief Implémentation des fonctions de gestion du joueur.
 * @author Mohamed Aziz Loulou
 * @version 1.0
 * @date 2026
 *
 * Ce fichier contient les fonctions nécessaires pour initialiser,
 * afficher, déplacer et faire sauter un joueur dans le jeu SDL2.
 */

#include "joueur.h"
#include <SDL2/SDL_image.h>
#include <stdio.h>

/**
 * @brief Initialise un joueur.
 * @param j Pointeur vers le joueur à initialiser.
 * @param renderer Renderer SDL utilisé pour créer la texture.
 * @param imagePath Chemin de l'image du joueur.
 * @param xDepart Position initiale du joueur sur l'axe X.
 * @return Rien.
 */
void initJoueur(Joueur *j, SDL_Renderer *renderer, const char *imagePath, float xDepart)
{
    SDL_Surface *surface = IMG_Load(imagePath);
    if (!surface) {
        printf("Erreur chargement %s: %s\n", imagePath, IMG_GetError());
        return;
    }
    
    j->texture = SDL_CreateTextureFromSurface(renderer, surface);
    j->largeur = 64;
    j->hauteur = 64;
    j->source.x = 0;
    j->source.y = 0;
    j->source.w = j->largeur;
    j->source.h = j->hauteur;
    SDL_FreeSurface(surface);
    
    j->x = xDepart;
    j->y = 530;
    j->vitesse = 0;
    j->direction = 1;
    j->up = 0;
    j->saut = 0;
    j->vies = 3;
    j->score = 0;
}

/**
 * @brief Affiche un joueur à l'écran.
 * @param j Joueur à afficher.
 * @param renderer Renderer SDL utilisé pour l'affichage.
 * @return Rien.
 */
void afficherJoueur(Joueur j, SDL_Renderer *renderer)
{
    SDL_Rect rect;
    rect.x = (int)j.x;
    rect.y = (int)j.y;
    rect.w = j.largeur;
    rect.h = j.hauteur;
    
    SDL_RenderCopy(renderer, j.texture, &j.source, &rect);
}

/**
 * @brief Déplace le joueur horizontalement.
 * @param j Pointeur vers le joueur à déplacer.
 * @param dt Temps écoulé entre deux images.
 * @return Rien.
 */
void deplacerJoueur(Joueur *j, Uint32 dt)
{
    j->x += j->vitesse * (dt / 16.67f);
    
    if (j->x < 0) j->x = 0;
    if (j->x > 900 - j->largeur) j->x = 900 - j->largeur;
}

/**
 * @brief Gère le saut et la gravité du joueur.
 * @param j Pointeur vers le joueur.
 * @param dt Temps écoulé entre deux images.
 * @param solY Position du sol sur l'axe Y.
 * @return Rien.
 */
void sautJoueur(Joueur *j, Uint32 dt, int solY)
{
    const float GRAVITE = 0.8f;
    const float FORCE_SAUT = -12.0f;
    
    if (j->saut) {
        j->y += FORCE_SAUT * (dt / 16.67f);
        j->saut = 0;
    }
    
    if (j->y < solY - j->hauteur) {
        j->y += GRAVITE * (dt / 16.67f);
        if (j->y >= solY - j->hauteur) {
            j->y = solY - j->hauteur;
            j->up = 0;
        }
    } else {
        j->y = solY - j->hauteur;
        j->up = 0;
    }
}
