#include "joueur.h"

Joueur::Joueur(std::string c) : couleur(c), gold(35), nb_ordre(0), pop_acc(1), pop_max(10) {}
Joueur::~Joueur(){};

std::string Joueur::getJ_couleurs() const{
    return couleur;
}

int Joueur::get_gold() const{
    return gold;
}

int Joueur::get_nb_ordre() const{
    return nb_ordre;
}


int Joueur::get_pop_max() const{
    return pop_max;
}

void Joueur::set_nb_ordre(int nb){
    nb_ordre = nb;
}

void Joueur::set_pop_max(int nb){
    pop_max = nb;
}

void Joueur::set_pop_acc(int nb){
    pop_acc = nb;
}

void Joueur::set_gold(int nb){
    gold = gold + nb;
}