#pragma once

#include <iostream>
#include <vector>
// Déclaration anticipée : model.hpp n'a besoin que du NOM de Regles::Regle
// (utilisé par pointeur / référence). Inclure Regles.hpp ici créerait une
// inclusion circulaire, car Regles.hpp inclut déjà model.hpp.
namespace Regles{
    class Regle;
}



namespace model{

    // Les classes sont déclarées dans l'ordre où elles sont utilisées :
    // EtatCellule -> EtatVivant / EtatMort -> Cellule -> Grille -> Jeu

    class EtatCellule{
    public:
        virtual ~EtatCellule() = default;
        virtual bool estVivant() const = 0;
        virtual char symbol() const = 0;
    };

    class EtatVivant:public EtatCellule{
        bool estVivant() const override;
        char symbol() const override;
    public:
        static const EtatVivant& instance();
    };
    class EtatMort:public EtatCellule{
        bool estVivant() const override;
        char symbol() const override;
    public:
        static const EtatMort& instance();
    };

    class Cellule{
    private:
        const EtatCellule* etat;
        const EtatCellule* nextState;
    public:
        Cellule(const EtatCellule* etat);
        bool isAlive() const;
        const EtatCellule& getEtat() const;
        void setEtat(const EtatCellule* etat);
        void preparerSuivant(const Regles::Regle& rule,int VoisinsVivants);
        bool appliquer();
    };

    class Grille{
    private:
        int lignes;
        int colonnes;
        std::vector<std::vector<Cellule>> cellules;
    public:
        Grille(int lignes,int colonnes);
        int getLignes() const;
        int getColonnes() const;
        Cellule& getCellule(int l,int c);
        const Cellule& getCellule(int l,int c) const;   // version lecture seule (grille const)

        int compteVoisinsVivants(int l,int c);
        void calculerSuivant(const Regles::Regle& rule);
        bool appliquerSuivant();
        bool operator==(const Grille& other) const;
    };

    class Jeu {
        Grille grille;
        Regles::Regle* regle;
        int iteration;
        int maxIteration;
        bool stable;

    public:
        Jeu(Grille grille,Regles::Regle* regle,int maxIteration);
        ~Jeu();
        // le Jeu possède sa règle (delete dans ~Jeu) : on interdit la copie
        // pour éviter que deux Jeu suppriment la même règle
        Jeu(const Jeu&) = delete;
        Jeu& operator=(const Jeu&) = delete;
        bool etape();
        bool estTermine();
        int getIteration();
        const Grille& getGrille();
    };
}
