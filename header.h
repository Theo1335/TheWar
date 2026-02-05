#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include <stdio.h>
#include <stdbool.h>
#include <ctime>

#include "constantes.h"
#include "joueur.h"
#include "Pion.h"



// modifier avec du passage par reference pour les objet attention cela implique de modifier l'accesseur au lieu de -> utilisé .

void boucle_de_jeu(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueurs[NB_JOUEURS]);
void ciblage(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueurActuel, Joueur* joueurs[NB_JOUEURS]);
void affichage(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE]);
int surveille_grille(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* jA, int affiche);// prend le joueur actuel et un tableau de joueur
void reset_etat_pions(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueur);
int trouver_cases_vides(Position position_piece, Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Position cases_vides[MAX_CASES_VIDES]);
void invoquerPion(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueurActuel, Position* cases_vides, int nb_c_vides, Pion* laCible, std::string t, Joueur* joueurs[NB_JOUEURS]);
void les_impots(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueurActuel, int win_cond, Joueur* joueurs[NB_JOUEURS]); // taxe les gentils paysans !
void liberer_grille(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueurs[NB_JOUEURS]);


#endif