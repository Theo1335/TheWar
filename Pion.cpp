#include "header.h"

Pion::Pion() : couleur(""), t_pion(""),  pos{0, 0}, atk(0), pv(0), mov(0), prod(0), cost(0) {}
Pion::Pion(std::string c, std::string t, Position pos,int atk, int pv, int mov, int prod, int cost): couleur(c), t_pion(t), pos(pos), atk(atk), pv(pv), mov(mov), prod(prod), cost(cost) {}

Pion::~Pion() {
    
}

std::string Pion::get_color()const{
    return couleur;
}

std::string Pion::get_t_pion() const{
    return t_pion;
}

int Pion::get_atk() const{
    return atk;
}

int Pion::get_mov() const{
    return mov;
}

int Pion::get_prod() const{
    return prod;
}

int Pion::get_pv() const{
    return pv;
}

int Pion::get_cost() const{
    return cost;
}

int Pion::get_x() const{
    return pos.x;
}

int Pion::get_y() const{
    return pos.y;
}

Position Pion::get_position() const{
    return pos;
}

void Pion::set_pv(int pv){
    this->pv = pv;
}

bool Pion::estMort() const{
    if(get_pv() < 1){
        return 1;
    }

    return 0;
}

void Pion::setJouer(int n){
    aJouer = n;
}

bool Pion::get_jouer() const{
    return aJouer;
}

void Pion::transformerEnChateau(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE]) {
    
    std::cout << grille[0][0] << "ne peut pas fonctionner si c pas un Seigneur" << std::endl; // ici je met grille[0] juste pour pas avoir le warning comme quoi j'utilise pas grille alors que je le passe en parametre
}




int Pion::attaquer(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE],Pion* cible, Joueur* joueurActuel, Joueur* joueurs[NB_JOUEURS]){ // attention ici la cible designe la cible a atk est c this pr l'obj courrant donc notre pion
    Position c_vides[MAX_CASES_VIDES];
    int nb_cases_vides;

    if(cible->get_color() == joueurActuel->getJ_couleurs()){
        std::cout << "Vous ne pouver pas vous attaquer vous meme !" << std::endl;
        std::cout << "Choisisser un nouveau pion !" << std::endl;
        this->setJouer(0);
        ciblage(grille, joueurActuel, joueurs);
    }

    if (this->get_t_pion()[0] == 'G'){
        nb_cases_vides = trouver_cases_rempli(grille, c_vides, 2);
    }
    else if(this->get_t_pion()[0] == 'A'){
        nb_cases_vides = this->trouver_cases_rempli(grille, c_vides, 2);
    }

    if (cible != NULL) {
        bool cible_valide = false;
        for (int i = 0; i < nb_cases_vides; ++i) {
            if (c_vides[i].x == cible->pos.x && c_vides[i].y == cible->pos.y) {
                cible_valide = true;
                break;
            }
        }

        if (!cible_valide) {
            std::cout << "Cible hors de portee, veuillez reessayer !" << std::endl;
            this->setJouer(0);
            std::cout << "Choisisser \033[4mvotre\033[0m pion" << std::endl;
            ciblage(grille, joueurActuel, joueurs);
            return 0;
        }
    }

    if(cible != NULL){
        cible->set_pv(cible->get_pv() - this->atk);
        if(cible->get_pv() <= 0){
            delete grille[cible->pos.y][cible->pos.x];
            grille[cible->pos.y][cible->pos.x] = NULL;
            std::cout << "Ennemie eliminer !" << std::endl;

            les_impots(grille, joueurActuel, 1, joueurs);
        }
        else{
            std::cout << "Vous avez enlever: "<< this->atk << " a votre cible, il ne lui reste que: "<< cible->get_pv() << " pv !"<< std::endl;
        }
    }
    else{
        std::cout << "case invalide veuillez re-essayer!"<< std::endl;
        this->setJouer(0);
        std::cout << "Choisisser \033[4mvotre\033[0m pion" << std::endl;
        ciblage(grille, joueurActuel, joueurs);
        return -1;
    }

    return 0;
}

int Pion::deplacer(int nv_x, int nv_y, Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE]) {
    
    if (grille[pos.y][pos.x] == NULL) {
        printf("Aucun pion à cette position.\n");
        return 0;
    }
    
    if (nv_x < 0 || nv_x >= TAILLE_GRILLE || nv_y < 0 || nv_y >= TAILLE_GRILLE) {
        std::cout << "Coordonnees hors de la grille !" << std::endl;
        return -1;
    }

    if (grille[nv_y][nv_x] != nullptr) {
        std::cout << "Un pion se trouve deja sur cette case !" << std::endl;
        return -1;
    }

    Position cases_vides[MAX_CASES_VIDES];
    int nb_vides = trouver_cases_vides(pos, grille, cases_vides);
    int est_adjacent = 0;
    for (int i = 0; i < nb_vides; i++) {
        if (cases_vides[i].x == nv_x && cases_vides[i].y == nv_y) {
            est_adjacent = 1;
            break;
        }
    }

    if(est_adjacent == 0){
        printf("La case n’est pas adjacente ou n’est pas vide.\n");
        return -1;
    }

    grille[nv_y][nv_x] = grille[pos.y][pos.x]; // deplacement pion vers nouvel case (copie son ancien ptr)
    grille[pos.y][pos.x] = NULL;

    pos.x = nv_x;
    pos.y = nv_y;

    //mov--;
    return 0;
}

bool Pion::estNouveau() const { 
    return nouveau;
}

void Pion::setNouveau(bool n){
    nouveau = n;
}


int Pion::trouver_cases_rempli(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Position cases_vides[MAX_CASES_VIDES], int portee){   
    int nb_cases_remp = 0;
    Position pos = this->get_position();

    for (int ix = -portee; ix <= portee; ix++){
        for(int iy = -portee; iy <= portee; iy++){
            if(ix == 0 && iy == 0){
                continue;
            }

            int cx = pos.x + ix;
            int cy = pos.y + iy;

            if(cx >= 0 && cx < TAILLE_GRILLE && cy >= 0 && cy < TAILLE_GRILLE) {
                if(grille[cy][cx] != NULL){
                    cases_vides[nb_cases_remp].x = cx;
                    cases_vides[nb_cases_remp].y = cy;
                    nb_cases_remp++;

                    if (nb_cases_remp >= MAX_CASES_VIDES) {
                        return nb_cases_remp;
                    }
                }
            }
        }
    }

    return nb_cases_remp;
}
                                                                                    // remettre a 5
Guerrier::Guerrier(std::string c, int x, int y): Pion(c, "Guerrier", Position{x, y}, 5, 10, 3, 0, 10) {}
Guerrier::~Guerrier() {};

Chateau::Chateau(std::string c, int x, int y) : Pion(c, "Chateau",Position{x, y}, 0, 20, 0, 2, 15) {};
Chateau::~Chateau() {};

Paysan::Paysan(std::string c, int x, int y) : Pion(c, "Paysan", Position{x, y}, 0, 1, 2, 5, 20) {};
Paysan::~Paysan() {};

Seigneur::Seigneur(std::string c, int x, int y) : Pion(c, "Seigneur", Position{x, y}, 3, 5, 1, 0, 10) {};
Seigneur::~Seigneur() {};


Archer::Archer(std::string c, int x, int y): Pion(c, "Archer", Position{x, y}, 3, 7, 2, 0, 12) {}
Archer::~Archer() {};

void Seigneur::transformerEnChateau(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE]){
    Position pos = this->get_position();
    std::string color = this->get_color();
    int x = pos.x;
    int y = pos.y;


    delete grille[pos.y][pos.x];
    grille[pos.y][pos.x] = new Chateau(color, x, y); 

    std::cout << "\033[4mVotre Seigneur a ete transforme en Chateau !\033[0m\n" << std::endl;
}
