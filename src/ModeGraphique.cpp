#include "../include/console.hpp"
#include "../include/model.hpp"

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

    void ModeGraphique::lancer(model::Jeu& jeu)
    {
    afficheur.dessiner(jeu.getGrille());

    while (afficheur.estOuverte() && !jeu.estTermine())
    {
        gererEvenements();

        if (!afficheur.estOuverte())
        {
            break;
        }

        sf::sleep(sf::milliseconds(delaiMs));

        jeu.etape();

        afficheur.dessiner(jeu.getGrille());
    }
    }

    class ModeConsole : public ModeExecution
    {
    private:
    std::string dossierSortie;
    io::GrilleWriter ecrivain;

    public:
    ModeConsole(const std::string& cheminEntree);

    void lancer(model::Jeu& jeu) override;
    };
}