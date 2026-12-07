#include "../include/console.hpp"

namespace console
{
    AfficheurSfml::AfficheurSfml(int lignes, int colonnes, int taille)
        : tailleCellule(taille)
     {
        fenetre.create(
            sf::VideoMode({
                static_cast<unsigned int>(colonnes * taille),
                static_cast<unsigned int>(lignes * taille)
            }),
            "Jeu de la vie - Thibault et Clovis.B"
        );
    }
    bool AfficheurSfml::estOuverte() const
    {
    return fenetre.isOpen();
    }

    std::optional<sf::Event> AfficheurSfml::lireEvenement()
    {
    return fenetre.pollEvent();
    }

    void AfficheurSfml::fermer()
    {
    fenetre.close();
    }

    void AfficheurSfml::dessinerCellule(int ligne, int colonne)
    {
    sf::RectangleShape carre(
        sf::Vector2f(tailleCellule - 1.f, tailleCellule - 1.f)
    );

    carre.setPosition(sf::Vector2f(
        static_cast<float>(colonne * tailleCellule),
        static_cast<float>(ligne * tailleCellule)
    ));

    fenetre.draw(carre);
    }

    void AfficheurSfml::effacer()
    {
    fenetre.clear(sf::Color::Black);
    }

    void AfficheurSfml::afficher()
    {
    fenetre.display();
    }

    void AfficheurSfml::testerDessin()
    {
    effacer();

    for (int ligne = 2; ligne < 5; ligne++)
    {
    for (int colonne = 3; colonne < 6; colonne++)
    {
        dessinerCellule(ligne, colonne);
    }
    }

    afficher();
    }
} 