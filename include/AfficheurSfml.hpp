#pragma once

#include <SFML/Graphics.hpp>
#include <optional>

namespace model
{
    class Grille;
}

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
        bool estOuverte() const;
        std::optional<sf::Event> lireEvenement();
        void fermer();
        void effacer();
        void afficher();
        void dessiner(const model::Grille& grille);
        void testerDessin();
    };
}