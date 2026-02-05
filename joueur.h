#ifndef JOUEUR_H
#define JOUEUR_H

#include <iostream>

class Joueur {
    private:
        std::string couleur;
        int gold;
        int nb_ordre;
        int pop_acc;
        int pop_max;

    public:
        Joueur(std::string c);
        ~Joueur();

        std::string getJ_couleurs()const;
        int get_gold()const;
        int get_nb_ordre()const;
        int get_pop_max() const;

        void set_nb_ordre(int nb);
        void set_pop_max(int nb);
        void set_pop_acc(int nb);
        void set_gold(int nb);


    };
    

#endif