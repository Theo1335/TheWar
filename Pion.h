#ifndef PION_HPP
#define PION_HPP

#include "header.h"


struct Position {
    int x, y;
};

class Pion
{
private:
    std::string couleur;
    std::string t_pion;
    Position pos;

    int atk;
    int pv;
    int mov;
    int prod;
    int cost; 
    bool aJouer;
    bool nouveau;

public:
    Pion(); 
    Pion(std::string c, std::string t, Position pos, int atk, int pv, int mov, int prod, int cost);
    
    virtual ~Pion();

    std::string get_color() const;
    std::string get_t_pion() const;
    int get_atk() const;
    int get_pv() const;
    int get_mov() const;
    int get_prod() const;
    int get_cost() const;
    int get_x() const;
    int get_y() const;
    bool get_jouer() const;
    Position get_position() const;

    void setJouer(int n);
    void set_pv(int pv);
    void setNouveau(bool n);
    bool estMort() const;
    bool estNouveau() const;
    int deplacer(int nv_x, int nv_y, Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE]);
    int attaquer(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE],Pion* cible, Joueur* joueurActuel, Joueur* joueurs[NB_JOUEURS]);

    virtual void transformerEnChateau(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE]);
    int trouver_cases_rempli(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Position cases_vides[MAX_CASES_VIDES], int portee);
    


};

class Chateau: public Pion{
    public:
        Chateau(std::string c, int x, int y);
        ~Chateau();

};

class Guerrier: public Pion{
    public:
        Guerrier(std::string c, int x, int y);
        int trouver_cases_rempli(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Position cases_vides[MAX_CASES_VIDES], int portee);
        ~Guerrier();

};

class Paysan: public Pion{
    public:
        Paysan(std::string c, int x, int y);
        ~Paysan();
    
};

class Seigneur: public Pion{
    public:
        Seigneur(std::string c, int x, int y);
        ~Seigneur();

        void transformerEnChateau(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE]);

    
};



class Archer: public Pion{
    public:
        Archer(std::string c, int x, int y);
        ~Archer();
        int trouver_cases_rempli(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Position cases_vides[MAX_CASES_VIDES], int portee);
};

#endif