#pragma once

#include <iostream>
#include <vector>
#include "Regles.hpp"

using namespace std;

namespace model{
    class Grille;
    class Regle;

    class Jeu {
        Grille grille;
        Regles::Regle* regle;
        int iteration;
        int maxIteration;
        bool stable;

    public:
        Jeu(Grille grille,Regles::Regle* regle,int maxIteration);
        ~Jeu();
        bool etape();
        bool estTermine();
        int getIteration();
        const Grille& getGrille();
    };

    class Grille{
    private:
        int lignes;
        int colonnes;
        vector<vector<Cellule>> cellules;
    public:
        Grille(int lignes,int colonnes);
        int getLignes();
        int getColonnes();
        Cellule& getCellule(int l,int c);

        int compteVoisinsVivants(int l,int c);
        void calculerSuivant(const Regles::Regle& rule);
        bool appliquerSuivant();
        bool operator==(const Grille& other){};
    };

    class Cellule{
    private:
        const EtatCellule* etat;
        const EtatCellule* nextState;
    public:
        Cellule(const EtatCellule* etat);
        bool isAlive();
        const EtatCellule& getEtat();
        void preparerSuivant(const Regles::Regle& rule,int VoisinsVivants);
        bool appliquer();
    };

    class EtatCellule{
    public:
        virtual bool estVivant();
        virtual char symbol();
    };

    class EtatVivant:public EtatCellule{
        bool estVivant();
        char symbol();
        const EtatVivant& instance();
    };
    class EtatMort:public EtatCellule{
        bool estVivant();
        char symbol();
        const EtatMort& instance();
    };
}
