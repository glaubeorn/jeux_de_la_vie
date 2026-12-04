#include "SfmlRenderer.hpp"

namespace jdlv::view
{
    SfmlRenderer::SfmlRenderer(int lignes, int colonnes, int taille)
        : cellsize(taille)
     {
        fenetre.create(
            sf::VideoMode({
                static_cast<unsigned int>(colonnes * taille),
                static_cast<unsigned int>(lignes * taille)
            }),
            "Jeu de la vie - Thibault et Clovis.B"
        );
    }
    bool SfmlRenderer::isOpen() const
    {
    return fenetre.isOpen();
    }

    std::optional<sf::Event> SfmlRenderer::pollEvent()
    {
    return fenetre.pollEvent();
    }

    void SfmlRenderer::close()
    {
    fenetre.close();
    }

    void SfmlRenderer::dessinerCellule(int ligne, int colonne)
    {
    sf::RectangleShape carre(
        sf::Vector2f(cellsize - 1.f, cellsize - 1.f)
    );

    carre.setPosition(sf::Vector2f(
        static_cast<float>(colonne * cellsize),
        static_cast<float>(ligne * cellsize)
    ));

    fenetre.draw(carre);
    }

    void SfmlRenderer::effacer()
    {
    fenetre.clear(sf::Color::Black);
    }

    void SfmlRenderer::afficher()
    {
    fenetre.display();
    }
} 