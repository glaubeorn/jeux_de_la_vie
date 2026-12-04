#pragma once

#include <SFML/Graphics.hpp>
#include <optional>

namespace jdlv::view
{
    class SfmlRenderer
    {
    private:
        sf::RenderWindow fenetre;
        int cellsize;

    public:
        SfmlRenderer(int lignes,int colonnes,int cellsize);
        bool isOpen() const;
        std::optional<sf::Event> pollEvent();

        void close();
        
    };
}