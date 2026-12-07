#include "../include/console.hpp"

namespace console
{
    ModeGraphique::ModeGraphique(int lignes, int colonnes, int delaiMs)
        : afficheur(lignes, colonnes, 10),
          delaiMs(delaiMs)
    {
    }

    void ModeGraphique::gererEvenements()
    {
    while (const auto evenement = afficheur.lireEvenement())
    {
        if (evenement->is<sf::Event::Closed>())
        {
            afficheur.fermer();
        }
    }
    }
}