#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include "model.hpp"

namespace console
{
    class AfficheurSfml
    {
    private:
        sf::RenderWindow fenetre;
        int tailleCellule;
        void dessinerCellule(int ligne, int colonne);

    public:
        AfficheurSfml(int lignes,int colonnes,int tailleCellule);
        bool isOpen() const;
        std::optional<sf::Event> pollEvent();

        void close();
        void effacer();
        void afficher();
    };

    // ModeExecution doit être déclarée AVANT ModeGraphique, qui en hérite
    class ModeExecution
    {
    public:
        virtual ~ModeExecution() = default;

        virtual void lancer(model::Jeu& jeu) = 0;
    };

    class ModeGraphique : public ModeExecution
    {
    private:
        AfficheurSfml afficheur;
        int delaiMs;

        void gererEvenements();

    public:
        ModeGraphique(int lignes, int colonnes, int delaiMs);

        void lancer(model::Jeu& jeu) override;
    };
}