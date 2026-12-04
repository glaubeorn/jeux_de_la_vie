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
} 