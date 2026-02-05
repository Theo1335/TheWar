#include "header.h"

// liste + booleen pour les joueurs jouer
// faire une liste d'objet joeurs 

void boucle_de_jeu(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueurs[NB_JOUEURS]){
    int saisie;
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    int jActuel = 0;
    int valeur = std::rand() % NB_JOUEURS;

    Joueur* joueurUn = joueurs[valeur];
    Joueur* joueurDeux = joueurs[1 - valeur];
    Joueur* joueurActuel = nullptr;

    if(joueurUn->getJ_couleurs()[0] == 'R'){
        jActuel = 0;
    }
    else{
        jActuel = 1;
    }

    std::cout << "\033[32;43;1m" << " The War !" << "\033[0m  " << std::endl; 
    std::cout << "\033[42;1m" << "Regle: " << "\033[0m  " << std::endl;
    std::cout << "\033[42;1m" << "Bienvenue dans The War ! il s'agit d'un jeu tour par tour ou le but est de detruire les chateau adverse.\nLe jeu opposera les Rouges contre les bleus. La partie prend fin lorsque l'un des deux chateaux est detruit.\nLe joueur qui commence est designe aleatoirement. il existe plusieurs types de pions et un seul ordre peut etre donnee par pions chaque tour.\nLes pions: il existe different type de pions chacun avec ses propres capacites, C: Chateaux P: Paysan S: Seigneur G: Guerrier A: Archer,\nBonne chance, et que le meilleur gagne !" << "\033[0m" << std::endl;
 
    std::cout << "veuiller entrer 100 pour commencer a jouer: " << std::endl;
    std::cin >> saisie;


    if(saisie == 100){


        if(jActuel == 0){
            joueurActuel = joueurUn;
        }
        else{
            joueurActuel = joueurDeux;
        }


       

        while (true)
        {
            // au debut de chaque tour donner du gold et afficher l'or actuel on regarde tout les chateau du joueur et on ajaute le nb d'or d'un chateau * le nb de chateaux fire une autre fonc
            
            joueurActuel = joueurs[jActuel];
            reset_etat_pions(grille, joueurActuel);



            if(joueurActuel->getJ_couleurs() == "Rouge"){
                std::cout << "\033[41m" << "au tour de: Joueur Rouge" << "\033[0m  " << std::endl;
            }else if(joueurActuel->getJ_couleurs() == "Bleu"){
                std::cout << "\033[44m" << "au tour de: Joueur Bleu" << "\033[0m  " << std::endl;
            }
            les_impots(grille, joueurActuel, 1, joueurs);


            std::cout << "\033[4mVous avez: " << joueurActuel->get_gold() << " gold\033[0m "<< std::endl;

            std::cout << "Action:  Quitter: 0, Afficher: 1, Suivant 3" << std::endl;
            std::cin >> saisie;

            if (saisie == 0)
            {
                std::cout << "\033[41;36;1m" << "EXIT !" << "\033[0m  " << std::endl;
                liberer_grille(grille, joueurs);
                return;
                // appeler destructeurs ds le main ?
                //gerer les actions invalides

            }

            if(saisie == 1){
                affichage(grille);
                continue;
            }
        

           if(saisie == 3){
                std::cout << "Action: Passer/ne rien faire: 2, Selectionner un pion: 3" << std::endl;
                std::cout << "veuillez entrer un nombre: " << std::endl;
                std::cin >> saisie;

                if(saisie == 2){
                        std::cout << "Vous avez passe votre tour." << std::endl;
                        
                        if(jActuel == 0){
                            joueurUn = joueurActuel;
                        } else {
                            joueurDeux = joueurActuel;
                        }

                        jActuel = 1 - jActuel;
                        les_impots(grille, joueurActuel, 0, joueurs);
                        joueurActuel = joueurs[jActuel];


                        continue;
                }
                if(saisie == 3){
                    ciblage(grille, joueurActuel, joueurs);
                }

                // avant la fin de chaque tour il faudrait sauvegadé joueur actuel dans j1 ou j2 selon la var     int jActuel = 0;

                if(jActuel == 0){
                    joueurUn = joueurActuel;
                }
                else{
                    joueurDeux = joueurActuel;
                }
                
                jActuel = 1 - jActuel;
                les_impots(grille, joueurActuel, 0, joueurs);

            }

        }      

    }
    else{
        std::cout << "\033[41;36;1m" << "EXIT !" << "\033[0m  " << std::endl;
        liberer_grille(grille, joueurs);
        return;
    }
}

void ciblage(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueurActuel, Joueur* joueurs[NB_JOUEURS]){
    int saisie;
    int saisie_2;
    Position cases_vides[MAX_CASES_VIDES];
    Position p_cible;
    int ord_rest = 0;
    int x, y;
    int err = -1;
    int nb_c_vides;



    std::cout << "X de 0 - 19: ";
    std::cin >> saisie;
    p_cible.x = saisie; 

    std::cout << "Y de 0 - 19: ";
    std::cin >> saisie;
    std::cout << std::endl;
    p_cible.y = saisie;

    if(p_cible.x > 19 || p_cible.y > 19 || p_cible.y < 0 || p_cible.x < 0){
        std::cout << "Ceci n'est pas une case valide veuiller re-essayer" << std::endl;
        ciblage(grille, joueurActuel, joueurs);
    }
    
    std::cout << "le pion choisi est: " << " x: " << p_cible.x <<  ", " << " y: " << p_cible.y << std::endl;
    std::cout << "taper 1 pour confirmer, 2 pour re saisir un pion et taper 3 pour passer votre tour" << std::endl;
    std::cin >> saisie;

    if (saisie == 2)
    {
        ciblage(grille, joueurActuel, joueurs);
    }
    else if (saisie == 3)
    {
        ord_rest = surveille_grille(grille, joueurActuel, 0);
        std::cout << "\033[4m" << "il vous reste: " << ord_rest << " ordre !" << " Etes vous sur de vouloir passer votre tour ? (1 oui, 2 non) " << "\033[0m" << std::endl;
        std::cin >> saisie;
        std::cout << saisie << " skip  " << std::endl;
        if(saisie == 1){
            return;
        }
        else{
            ciblage(grille, joueurActuel, joueurs);
        }
    }
    
    else if(saisie == 1){
        if(grille[p_cible.y][p_cible.x] != NULL){

            Pion* laCible = grille[p_cible.y][p_cible.x];
            if(laCible->get_color() == joueurActuel->getJ_couleurs()){
                std::cout << "pion selectionner: "<< laCible->get_t_pion()[0] << std::endl;
                std::cout << "que voulez vous faire ?: " << std::endl;

                if(laCible->get_jouer() == 1 || laCible->estNouveau() == true){
                    std::cout << "Ce pion a deja ete utilise ce tour ! ou ne peut pas etre jouer maintenant" << std::endl;
                    ciblage(grille, joueurActuel, joueurs);
                }
                else{ // differents cas en fonction du type de pions

                    if(laCible->get_t_pion()[0] == 'C'){
                        
                        std::cout << "\033[4mVous avez selectionner votre chateau, vous puvez faire differentes troupes: 1:Seigneur 10G, 2:Paysan 20G, 3:Guerrier 10G, 4:Archer 12G\033[0m" << std::endl;
                        std::cin >> saisie_2;
                        nb_c_vides = trouver_cases_vides(laCible->get_position(), grille, cases_vides);
                        std::cout << "il y a: " << nb_c_vides << " cases vides a cote de votre pion" << std::endl;
                        ord_rest = surveille_grille(grille, joueurActuel, 0);


                        if(nb_c_vides > 0){
                            if(saisie_2 == 1){
                                if(joueurActuel->get_gold() >= 10){
                                    laCible->setJouer(1);
                                    joueurActuel->set_gold(-10);
                                    invoquerPion(grille, joueurActuel, cases_vides, nb_c_vides, laCible, "S", joueurs);

                                }
                                else{
                                    std::cout << "\033[35m" << "Desole vous n'avez pas asser de gold pour effectuer cette action, gold actuel: " << joueurActuel->get_gold()<< "\033[0m" << std::endl;
                                    laCible->setJouer(0);
                                    ciblage(grille, joueurActuel, joueurs);
                                }

                            }
                            else if(saisie_2 == 2){

                                if(joueurActuel->get_gold() >= 20){
                                    laCible->setJouer(1);
                                    joueurActuel->set_gold(-20);
                                    invoquerPion(grille, joueurActuel, cases_vides, nb_c_vides, laCible, "P", joueurs);

                                }
                                else{
                                    std::cout << "\033[35m" << "Desole vous n'avez pas asser de gold pour effectuer cette action, gold actuel: " << joueurActuel->get_gold()<< "\033[0m" << std::endl;
                                    laCible->setJouer(0);
                                    ciblage(grille, joueurActuel, joueurs);
                                }
                            }
                            else if(saisie_2 == 3){
                                if(joueurActuel->get_gold() >= 10){
                                    laCible->setJouer(1);
                                    joueurActuel->set_gold(-10);
                                    invoquerPion(grille, joueurActuel, cases_vides, nb_c_vides, laCible, "G", joueurs);

                                }
                                else{
                                    std::cout << "\033[35m" << "Desole vous n'avez pas asser de gold pour effectuer cette action, gold actuel: " << joueurActuel->get_gold()<< "\033[0m" << std::endl;
                                    laCible->setJouer(0);
                                    ciblage(grille, joueurActuel, joueurs);
                                }

                            } 
                            else if(saisie_2 == 4){
                                if(joueurActuel->get_gold() >= 12){
                                    laCible->setJouer(1);
                                    joueurActuel->set_gold(-12);
                                    invoquerPion(grille, joueurActuel, cases_vides, nb_c_vides, laCible, "A", joueurs);

                                }
                                else{
                                    std::cout << "\033[35m" << "Desole vous n'avez pas asser de gold pour effectuer cette action, gold actuel: " << joueurActuel->get_gold()<< "\033[0m" << std::endl;
                                    laCible->setJouer(0);
                                    ciblage(grille, joueurActuel, joueurs);
                                }

                            } 

                            ord_rest = surveille_grille(grille, joueurActuel, 1);
                            if(ord_rest > 0){
                                ciblage(grille, joueurActuel, joueurs);
                            }
                            else{
                                return;
                            }
                        }else{
                            std::cout << "\033[32m" << "Attention il n'y a plus de place autour de votre chateau. Veuillez deplacer un pion" << "\033[0m  " << "\n";
                            ciblage(grille, joueurActuel, joueurs);
                        }

   

                        return; 
                    }  
                    if(laCible->get_t_pion()[0] == 'S' && laCible->estNouveau() == false){ 
                        std::cout << "\033[4mVous avez selectionne un Seigneur. Que voulez-vous faire ?\n1: Se deplacer\n2: Se transformer en chateau 15G, \n3: attaquer\033[0m" << std::endl;
                        std::cin >> saisie_2;


                        if(saisie_2 == 1){
                            laCible->setJouer(1);

                            for(int m = 0; m < laCible->get_mov(); m++){
                                err = -1;
                                while (err == -1) {
                                    
                                    std::cout << "vous vous deplacer a destionation de: " << std::endl;
                                    std::cout << "X de 0 - 19: ";
                                    std::cin >> x;

                                    std::cout << "Y de 0 - 19: ";
                                    std::cin >> y;

                                    err = laCible->deplacer(x, y, grille);

                                    if (err == -1) {
                                        std::cout << "Deplacement invalide. Reessayez.\n";
                                    }
                                }
                                affichage(grille);
                            }


                        }
                        else if(saisie_2 == 2){

                            if(joueurActuel->get_gold() >= 10){
                                laCible->setJouer(1);
                                joueurActuel->set_gold(-15);
                                laCible->transformerEnChateau(grille);
                            }
                            else{
                                std::cout << "\033[35m" << "Desole vous n'avez pas asser de gold pour effectuer cette action, gold actuel: " << joueurActuel->get_gold() << "\033[0m" << std::endl;
                                laCible->setJouer(0);
                                ciblage(grille, joueurActuel, joueurs);
                            }
                        }
                        else if(saisie_2 == 3){
                            laCible->setJouer(1);
                            while (err == -1) {
                                    
                                std::cout << "vous attaquer le pion sur la case: " << std::endl;
                                std::cout << "X de 0 - 19: ";
                                std::cin >> x;

                                std::cout << "Y de 0 - 19: ";
                                std::cin >> y;

                                err = laCible->attaquer(grille, grille[y][x], joueurActuel, joueurs);

                                if (err == -1) {
                                    std::cout << "Deplacement invalide. Reessayez.\n";
                                }
                            }
                            affichage(grille);
                        }

                    }// peut etre du faire un menu avk tt les actions passer une cible est utilisé que d methode virtual
                    else if(laCible->get_t_pion()[0] == 'P' && laCible->estNouveau() == false){
                        std::cout << "\033[4mVous avez selectionne un Paysan. Que voulez-vous faire ?\n1: Se deplacer\n2: cultiver du ble\033[0m" << std::endl;
                        std::cin >> saisie_2;

                        if(saisie_2 == 1){
                            laCible->setJouer(1);

                            for(int m = 0; m < laCible->get_mov(); m++){
                                err = -1;
                                while (err == -1) {
                                    
                                    std::cout << "vous vous deplacer a destionation de: " << std::endl;
                                    std::cout << "X de 0 - 19: ";
                                    std::cin >> x;

                                    std::cout << "Y de 0 - 19: ";
                                    std::cin >> y;

                                    err = laCible->deplacer(x, y, grille);

                                    if (err == -1) {
                                        std::cout << "Deplacement invalide. Reessayez.\n";
                                    }
                                }
                                affichage(grille);
                            }


                        }
                        else if(saisie_2 == 2){
                            laCible->setJouer(1);
                            joueurActuel->set_gold(laCible->get_prod());
                        }


                        
                    }
                    else if(laCible->get_t_pion()[0] == 'G' && laCible->estNouveau() == false){
                        std::cout << "\033[4mVous avez selectionne un Guerrier. Que voulez-vous faire ?\n1: Se deplacer\n2: Attaquer\033[0m" << std::endl;
                        std::cin >> saisie_2;
                    
                        if(saisie_2 == 1){
                            laCible->setJouer(1);

                            for(int m = 0; m < laCible->get_mov(); m++){
                                err = -1;
                                while (err == -1) {
                                    
                                    std::cout << "vous vous deplacer a destionation de: " << std::endl;
                                    std::cout << "X de 0 - 19: ";
                                    std::cin >> x;

                                    std::cout << "Y de 0 - 19: ";
                                    std::cin >> y;

                                    err = laCible->deplacer(x, y, grille);

                                    if (err == -1) {
                                        std::cout << "Deplacement invalide. Reessayez.\n";
                                    }
                                }
                                affichage(grille);
                            }


                        }
                        else if(saisie_2 == 2){
                            laCible->setJouer(1);
                            while (err == -1) {
                                    
                                std::cout << "vous attaquer le pion sur la case: " << std::endl;
                                std::cout << "X de 0 - 19: ";
                                std::cin >> x;

                                std::cout << "Y de 0 - 19: ";
                                std::cin >> y;

                                err = laCible->attaquer(grille, grille[y][x], joueurActuel, joueurs);

                                if (err == -1) {
                                    std::cout << "Deplacement invalide. Reessayez.\n";
                                }
                            }
                            affichage(grille);
                        }
                    }
                    else if(laCible->get_t_pion()[0] == 'A' && laCible->estNouveau() == false){
                        std::cout << "\033[4mVous avez selectionne un Guerrier. Que voulez-vous faire ?\n1: Se deplacer\n2: Attaquer\033[0m" << std::endl;
                        std::cin >> saisie_2;
                    
                        if(saisie_2 == 1){
                            laCible->setJouer(1);

                            for(int m = 0; m < laCible->get_mov(); m++){
                                err = -1;
                                while (err == -1) {
                                    
                                    std::cout << "vous vous deplacer a destionation de: " << std::endl;
                                    std::cout << "X de 0 - 19: ";
                                    std::cin >> x;

                                    std::cout << "Y de 0 - 19: ";
                                    std::cin >> y;

                                    err = laCible->deplacer(x, y, grille);

                                    if (err == -1) {
                                        std::cout << "Deplacement invalide. Reessayez.\n";
                                    }
                                }
                                affichage(grille);
                            }


                        }
                        else if(saisie_2 == 2){
                            laCible->setJouer(1);
                            while (err == -1) {
                                    
                                std::cout << "vous attaquer le pion sur la case: " << std::endl;
                                std::cout << "X de 0 - 19: ";
                                std::cin >> x;

                                std::cout << "Y de 0 - 19: ";
                                std::cin >> y;

                                err = laCible->attaquer(grille, grille[y][x], joueurActuel, joueurs);

                                if (err == -1) {
                                    std::cout << "Deplacement invalide. Reessayez.\n";
                                }
                            }
                            affichage(grille);
                        }
                    }
                    else if(laCible->estNouveau() == true){
                        std::cout << "Le pion est nouveau est ne peut pas encore etre utilise" << std::endl;
                        ciblage(grille, joueurActuel, joueurs);
                    }

                    ord_rest = surveille_grille(grille, joueurActuel, 1);
                    if(ord_rest > 0){
                        ciblage(grille, joueurActuel, joueurs);
                    }
                    else{
                        return;
                    }

                }

                


            }
            else{
                std::cout <<  "\033[32;43;1m" << "Vous ne pouvez pas selectionner le pion de votre advesaire !" << "\033[0m" << std::endl;
                ciblage(grille, joueurActuel, joueurs);
            }
        }
        else if(grille[p_cible.y][p_cible.x] == NULL){
            std::cout << "La case est vide !" << std::endl;

            surveille_grille(grille, joueurActuel, 1);
            ciblage(grille, joueurActuel, joueurs);
        }  
    }

    
}


// fonction reset etat pions

// fonction qui va controlé si tt les ordres ont eté donné quel pion a pas ete jouer le nb de pion de tel ou tel faction 
int surveille_grille(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* jA, int affiche) {
    int cpt_pion = 0;
    int cpt_ordre_fait = 0; 
    //Position p_oublie;
    int reste_ordre = 0;


    for(int i = 0; i < TAILLE_GRILLE; i++){
        for(int j = 0; j < TAILLE_GRILLE; j++){
            if(grille[i][j] != NULL){
                if(grille[i][j]->get_color() == jA->getJ_couleurs()){
                    cpt_pion++;
                    if (grille[i][j]->get_jouer() == 0 && grille[i][j]->estNouveau() == false)
                    {
                        //p_oublie.x = i;
                        //p_oublie.y = j;

                        if(affiche == 1){
                            std::cout << "vous pouvez donner un ordre au pion: " << grille[i][j]->get_t_pion() << " aux coordonnees: x=" << j << " y=" << i << std::endl;
                        }

                    }
                    else{
                        cpt_ordre_fait++;
                    }
                    
                }

            }
        }
    }


    jA->set_pop_acc(cpt_pion);
    jA->set_nb_ordre(cpt_pion);
    reste_ordre = jA->get_nb_ordre() - cpt_ordre_fait;
    //std::cout << jA->getJ_couleurs() << " il vous reste: " << reste_ordre << " ordre a donee !" << std::endl;

    return reste_ordre;
}



void affichage(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE]){
    std::cout << "    " << std::endl;
    std::cout << "       " << "\033[32;43;1m" << " The War !" << "\033[0m  " << std::endl;
    std::cout << "    " << std::endl;


    std::cout << "   ";
    for (int j = 0; j < TAILLE_GRILLE; j++) {
        if (j < 10){
            std::cout << j << "  ";
        }
        else std::cout << j << " ";
    }
    std::cout << std::endl;

    for(int i = 0; i < TAILLE_GRILLE; i++){
        if(i < 10){
            std::cout << i << "  ";
        }
        else
        {
            std::cout << i << " ";
        }

        for(int j = 0; j < TAILLE_GRILLE; j++){
            if(grille[i][j] != NULL){
                char type_p = grille[i][j]->get_t_pion()[0];
                std::string couleur = grille[i][j]->get_color();

                if(couleur == "Rouge"){
                    std::cout << "\033[31m" << type_p << "\033[0m  ";
                }
                else if(couleur == "Bleu"){
                    std::cout << "\033[34m" << type_p << "\033[0m  ";
                }

                
            }
            else{
                std::cout << ".  ";
            }
            
        }
        std::cout << std::endl;
    }
}


void reset_etat_pions(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* jA) {
    for (int i = 0; i < TAILLE_GRILLE; i++) {
        for (int j = 0; j < TAILLE_GRILLE; j++) {
            if (grille[i][j] != NULL && grille[i][j]->get_color() == jA->getJ_couleurs()) {
                grille[i][j]->setJouer(0);
                grille[i][j]->setNouveau(false);
            }
        }
    }
}




int trouver_cases_vides(Position position_piece, Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Position cases_vides[MAX_CASES_VIDES]){
    int nb_cases_vides = 0;

    for (int ix = -1; ix <= 1; ix++){
        for(int iy = -1; iy <= 1; iy++){
            if(ix == 0 && iy == 0){
                continue;
            }
            else{
                int cx = position_piece.x + ix;
                int cy = position_piece.y + iy;

                if(cx >= 0 && cx < TAILLE_GRILLE && cy >= 0 && cy < TAILLE_GRILLE) {
                    if(grille[cy][cx] == NULL){
                        cases_vides[nb_cases_vides].x = cx;
                        cases_vides[nb_cases_vides].y = cy;
                        nb_cases_vides++;

                        if (nb_cases_vides >= MAX_CASES_VIDES) {
                            return nb_cases_vides;

                        }
                    }
                }
            }
        }
    }

    return nb_cases_vides;
}


void invoquerPion(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueurActuel, Position* cases_vides, int nb_c_vides, Pion* laCible, std::string t, Joueur* joueurs[NB_JOUEURS]) {
    if (nb_c_vides > 0) {
        int x = cases_vides[0].x;
        int y = cases_vides[0].y;

        if(t[0] == 'S'){
            grille[y][x] = new Seigneur(joueurActuel->getJ_couleurs(), x, y);
        }
        if(t[0] == 'P'){
            grille[y][x] = new Paysan(joueurActuel->getJ_couleurs(), x, y);
        }
        if(t[0] == 'G'){
            grille[y][x] = new Guerrier(joueurActuel->getJ_couleurs(), x, y);
        }
        if(t[0] == 'A'){
            grille[y][x] = new Archer(joueurActuel->getJ_couleurs(), x, y);
        }
        grille[y][x]->setNouveau(true);
        laCible->setJouer(1);

        affichage(grille);

        int ord_rest = surveille_grille(grille, joueurActuel, 1);
        std::string couleur = joueurActuel->getJ_couleurs();

        if (ord_rest > 0) {
            if (couleur == "Rouge") {
                std::cout << "\033[41m" << "Joueur " << couleur << " il vous reste: " << ord_rest << " ordre ! et " << joueurActuel->get_gold() << " gold ! " << "\033[0m  " << std::endl;
            } else {
                std::cout << "\033[44m" << "Joueur " << couleur << ", il vous reste: " << ord_rest << " ordre et " << joueurActuel->get_gold() << " gold ! " <<"\033[0m  " << std::endl;
            }
            ciblage(grille, joueurActuel, joueurs);
        } else {
            if (couleur == "Rouge") {
                std::cout << "\033[41m" << "Joueur " << couleur << " il vous reste: " << ord_rest << " ordre ! et " << joueurActuel->get_gold() << " gold ! " << "\033[0m  " << std::endl;
            } else {
                std::cout << "\033[44m" << "Joueur " << couleur << ", il vous reste: " << ord_rest << " ordre et " << joueurActuel->get_gold() << " gold ! " <<"\033[0m  " << std::endl;
            }
            return;
        }
    }
}






void les_impots(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueurActuel, int win_cond, Joueur* joueurs[NB_JOUEURS]){
    int nb_chateaux = 0;

    for (int i = 0; i < TAILLE_GRILLE; i++) {
        for (int j = 0; j < TAILLE_GRILLE; j++) {
            if(grille[j][i] != NULL){
                if(grille[j][i]->get_t_pion()[0] == 'C' && grille[j][i]->get_color() != joueurActuel->getJ_couleurs()){
                    nb_chateaux++;
                }
            }
        }
    }
    if(nb_chateaux <= 0 && win_cond == 1){
        affichage(grille);
        std::cout << "\033[43;35m" <<joueurActuel->getJ_couleurs() <<  " Victoire , Vous avez detruits tous les chateau ennemies !" << "\033[0m" << std::endl;
        liberer_grille(grille, joueurs);
        exit(EXIT_SUCCESS);
    }
    if(win_cond == 0){
        joueurActuel->set_gold(nb_chateaux * 2);
    }
}



void liberer_grille(Pion* grille[TAILLE_GRILLE][TAILLE_GRILLE], Joueur* joueurs[NB_JOUEURS]) {
    for (int y = 0; y < TAILLE_GRILLE; y++) {
        for (int x = 0; x < TAILLE_GRILLE; x++) {
            if (grille[y][x] != nullptr) {
                delete grille[y][x];
                grille[y][x] = nullptr;
            }
        }
    }

    for (int i = 0; i < NB_JOUEURS; ++i) {
        delete joueurs[i];
    }
}