/**
 * @file main.c
 * @brief Programme principal du jeu SDL2 à deux joueurs.
 * @author Mohamed Aziz Loulou
 * @version 1.0
 * @date 2026
 *
 * Ce fichier contient la boucle principale du jeu. Il initialise SDL2,
 * charge les images et la police, gère les événements clavier,
 * met à jour les joueurs, affiche le jeu et libère les ressources.
 */

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include "joueur.h"

/**
 * @brief Initialise SDL, SDL_image, SDL_ttf, la fenêtre et le renderer.
 * @param window Adresse du pointeur vers la fenêtre SDL.
 * @param renderer Adresse du pointeur vers le renderer SDL.
 * @return Rien.
 */
void initialiserSDL(SDL_Window **window, SDL_Renderer **renderer);

/**
 * @brief Charge les textures du background et des cœurs.
 * @param renderer Renderer SDL utilisé pour créer les textures.
 * @param background Adresse de la texture du background.
 * @param coeur Adresse de la texture du cœur.
 * @return Rien.
 */
void chargerTextures(SDL_Renderer *renderer, SDL_Texture **background, SDL_Texture **coeur);

/**
 * @brief Charge la police utilisée pour afficher les scores.
 * @param font Adresse du pointeur vers la police TTF.
 * @return Rien.
 */
void chargerPolice(TTF_Font **font);

/**
 * @brief Initialise les deux joueurs du jeu.
 * @param j1 Pointeur vers le premier joueur.
 * @param j2 Pointeur vers le deuxième joueur.
 * @param renderer Renderer SDL utilisé pour créer les textures des joueurs.
 * @return Rien.
 */
void initialiserJeu(Joueur *j1, Joueur *j2, SDL_Renderer *renderer);

/**
 * @brief Gère les événements clavier et la fermeture de la fenêtre.
 * @param event Pointeur vers l'événement SDL.
 * @param running Pointeur vers la variable de contrôle de la boucle principale.
 * @param j1 Pointeur vers le premier joueur.
 * @param j2 Pointeur vers le deuxième joueur.
 * @return Rien.
 */
void gererEvenements(SDL_Event *event, int *running, Joueur *j1, Joueur *j2);

/**
 * @brief Met à jour la position et le saut des joueurs.
 * @param j1 Pointeur vers le premier joueur.
 * @param j2 Pointeur vers le deuxième joueur.
 * @param dt Temps écoulé entre deux images.
 * @return Rien.
 */
void mettreAJourJeu(Joueur *j1, Joueur *j2, Uint32 dt);

/**
 * @brief Affiche tous les éléments du jeu.
 * @param renderer Renderer SDL utilisé pour l'affichage.
 * @param background Texture du background.
 * @param coeur Texture du cœur.
 * @param font Police utilisée pour les scores.
 * @param j1 Premier joueur.
 * @param j2 Deuxième joueur.
 * @return Rien.
 */
void afficherJeu(SDL_Renderer *renderer, SDL_Texture *background, SDL_Texture *coeur, TTF_Font *font, Joueur j1, Joueur j2);

/**
 * @brief Libère toutes les ressources utilisées par le jeu.
 * @param window Fenêtre SDL.
 * @param renderer Renderer SDL.
 * @param background Texture du background.
 * @param coeur Texture du cœur.
 * @param font Police TTF.
 * @param j1 Pointeur vers le premier joueur.
 * @param j2 Pointeur vers le deuxième joueur.
 * @return Rien.
 */
void nettoyerRessources(SDL_Window *window, SDL_Renderer *renderer, SDL_Texture *background, SDL_Texture *coeur, TTF_Font *font, Joueur *j1, Joueur *j2);

/**
 * @brief Affiche les cœurs représentant les vies des deux joueurs.
 * @param renderer Renderer SDL utilisé pour l'affichage.
 * @param coeur Texture du cœur.
 * @param j1 Premier joueur.
 * @param j2 Deuxième joueur.
 * @return Rien.
 */
void afficherCoeurs(SDL_Renderer *renderer, SDL_Texture *coeur, Joueur j1, Joueur j2);

/**
 * @brief Affiche les scores des deux joueurs.
 * @param renderer Renderer SDL utilisé pour l'affichage.
 * @param font Police utilisée pour le texte.
 * @param j1 Premier joueur.
 * @param j2 Deuxième joueur.
 * @return Rien.
 */
void afficherScores(SDL_Renderer *renderer, TTF_Font *font, Joueur j1, Joueur j2);

/**
 * @brief Fonction principale du programme.
 * @return 0 si le programme se termine correctement.
 */
int main()
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Texture *background = NULL;
    SDL_Texture *coeur = NULL;
    TTF_Font *font = NULL;
    Joueur j1, j2;
    
    initialiserSDL(&window, &renderer);
    chargerTextures(renderer, &background, &coeur);
    chargerPolice(&font);
    initialiserJeu(&j1, &j2, renderer);
    
    int running = 1;
    SDL_Event event;
    Uint32 last = SDL_GetTicks();
    
    while (running)
    {
        Uint32 now = SDL_GetTicks();
        Uint32 dt = now - last;
        last = now;
        if (dt > 50) dt = 50;
        
        gererEvenements(&event, &running, &j1, &j2);
        mettreAJourJeu(&j1, &j2, dt);
        afficherJeu(renderer, background, coeur, font, j1, j2);
        
        SDL_Delay(16);
    }
    
    nettoyerRessources(window, renderer, background, coeur, font, &j1, &j2);
    return 0;
}

void initialiserSDL(SDL_Window **window, SDL_Renderer **renderer)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("Erreur SDL_Init: %s\n", SDL_GetError());
        exit(1);
    }
    if (IMG_Init(IMG_INIT_PNG) < 0) {
        printf("Erreur IMG_Init: %s\n", IMG_GetError());
        exit(1);
    }
    if (TTF_Init() < 0) {
        printf("Erreur TTF_Init: %s\n", TTF_GetError());
        exit(1);
    }
    
    *window = SDL_CreateWindow("Jeu 2 Joueurs", 
                                SDL_WINDOWPOS_CENTERED, 
                                SDL_WINDOWPOS_CENTERED, 
                                900, 600, 
                                SDL_WINDOW_SHOWN);
    if (!*window) {
        printf("Erreur fenêtre: %s\n", SDL_GetError());
        exit(1);
    }
    
    *renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_ACCELERATED);
    if (!*renderer) {
        printf("Erreur renderer: %s\n", SDL_GetError());
        exit(1);
    }
}

void chargerTextures(SDL_Renderer *renderer, SDL_Texture **background, SDL_Texture **coeur)
{
    SDL_Surface *bg_s = IMG_Load("background.png");
    if (!bg_s) {
        printf("Erreur chargement background.png: %s\n", IMG_GetError());
        exit(1);
    }
    *background = SDL_CreateTextureFromSurface(renderer, bg_s);
    SDL_FreeSurface(bg_s);
    
    SDL_Surface *coeur_s = IMG_Load("coeur.png");
    if (!coeur_s) {
        printf("Erreur chargement coeur.png: %s\n", IMG_GetError());
        exit(1);
    }
    *coeur = SDL_CreateTextureFromSurface(renderer, coeur_s);
    SDL_FreeSurface(coeur_s);
}

void chargerPolice(TTF_Font **font)
{
    *font = TTF_OpenFont("arial.ttf", 24);
    if (!*font) {
        printf("Erreur chargement arial.ttf: %s\n", TTF_GetError());
        exit(1);
    }
}

void initialiserJeu(Joueur *j1, Joueur *j2, SDL_Renderer *renderer)
{
    initJoueur(j1, renderer, "jr1.png", 100);
    initJoueur(j2, renderer, "jr1.png", 750);
}

void gererEvenements(SDL_Event *event, int *running, Joueur *j1, Joueur *j2)
{
    while (SDL_PollEvent(event))
    {
        if (event->type == SDL_QUIT) {
            *running = 0;
        }
        
        if (event->type == SDL_KEYDOWN) {
            if (event->key.keysym.sym == SDLK_d) {
                j1->vitesse = 5.0;
            }
            if (event->key.keysym.sym == SDLK_q) {
                j1->vitesse = -5.0;
            }
            if (event->key.keysym.sym == SDLK_z && j1->up == 0) {
                j1->saut = 1;
            }
            
            if (event->key.keysym.sym == SDLK_RIGHT) {
                j2->vitesse = 5.0;
            }
            if (event->key.keysym.sym == SDLK_LEFT) {
                j2->vitesse = -5.0;
            }
            if (event->key.keysym.sym == SDLK_UP && j2->up == 0) {
                j2->saut = 1;
            }
        }
        
        if (event->type == SDL_KEYUP) {
            if (event->key.keysym.sym == SDLK_d || event->key.keysym.sym == SDLK_q) {
                j1->vitesse = 0;
            }
            if (event->key.keysym.sym == SDLK_RIGHT || event->key.keysym.sym == SDLK_LEFT) {
                j2->vitesse = 0;
            }
        }
    }
}

void mettreAJourJeu(Joueur *j1, Joueur *j2, Uint32 dt)
{
    deplacerJoueur(j1, dt);
    deplacerJoueur(j2, dt);
    sautJoueur(j1, dt, 530);
    sautJoueur(j2, dt, 530);
}

void afficherCoeurs(SDL_Renderer *renderer, SDL_Texture *coeur, Joueur j1, Joueur j2)
{
    SDL_Rect c = {0, 0, 30, 30};
    
    for (int i = 0; i < j1.vies; i++) {
        c.x = 10 + i * 35;
        c.y = 10;
        SDL_RenderCopy(renderer, coeur, NULL, &c);
    }
    
    for (int i = 0; i < j2.vies; i++) {
        c.x = 850 - i * 35;
        c.y = 10;
        SDL_RenderCopy(renderer, coeur, NULL, &c);
    }
}

void afficherScores(SDL_Renderer *renderer, TTF_Font *font, Joueur j1, Joueur j2)
{
    SDL_Color white = {255, 255, 255};
    char txt[50];
    
    sprintf(txt, "J1: %d", j1.score);
    SDL_Surface *s1 = TTF_RenderText_Solid(font, txt, white);
    SDL_Texture *t1 = SDL_CreateTextureFromSurface(renderer, s1);
    SDL_Rect r1 = {200, 10, s1->w, s1->h};
    SDL_RenderCopy(renderer, t1, NULL, &r1);
    SDL_FreeSurface(s1);
    SDL_DestroyTexture(t1);
    
    sprintf(txt, "J2: %d", j2.score);
    SDL_Surface *s2 = TTF_RenderText_Solid(font, txt, white);
    SDL_Texture *t2 = SDL_CreateTextureFromSurface(renderer, s2);
    SDL_Rect r2 = {700, 10, s2->w, s2->h};
    SDL_RenderCopy(renderer, t2, NULL, &r2);
    SDL_FreeSurface(s2);
    SDL_DestroyTexture(t2);
}

void afficherJeu(SDL_Renderer *renderer, SDL_Texture *background, SDL_Texture *coeur, TTF_Font *font, Joueur j1, Joueur j2)
{
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, background, NULL, NULL);
    
    afficherJoueur(j1, renderer);
    afficherJoueur(j2, renderer);
    
    afficherCoeurs(renderer, coeur, j1, j2);
    afficherScores(renderer, font, j1, j2);
    
    SDL_RenderPresent(renderer);
}

void nettoyerRessources(SDL_Window *window, SDL_Renderer *renderer, SDL_Texture *background, SDL_Texture *coeur, TTF_Font *font, Joueur *j1, Joueur *j2)
{
    SDL_DestroyTexture(j1->texture);
    SDL_DestroyTexture(j2->texture);
    SDL_DestroyTexture(background);
    SDL_DestroyTexture(coeur);
    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}
