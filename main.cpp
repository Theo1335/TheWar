#include "header.h"


int main(void){
    Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE] = {nullptr};
    Joueur* joueur[NB_JOUEURS];
    
    joueur[0] = new Joueur("Rouge");
    joueur[1] = new Joueur("Bleu");

    grille[2][2] = new Chateau("Rouge", 2, 2);
    grille[17][17] = new Chateau("Bleu", 17, 17);

    grille[0][0] = new Paysan("Rouge", 0, 0);
    grille[19][19] = new Paysan("Bleu", 19, 19);

    // grille[18][18] = new Guerrier("Rouge", 18, 18); //guerrier de test pour detruire chateaux
    // grille[15][18] = new Archer("Rouge", 18, 15); //Archer de test pour detruire chateaux



    boucle_de_jeu(grille, joueur);

    return 0;
}