#pragma once

#include <SFML/Graphics.hpp>
#include <optional>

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
}