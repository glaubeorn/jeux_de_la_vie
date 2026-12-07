#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include "io.hpp"

namespace model
{
    class Jeu;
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
    AfficheurSfml(int lignes, int colonnes, int tailleCellule);

    bool estOuverte() const;
    std::optional<sf::Event> lireEvenement();

    void fermer();
    void effacer();
    void afficher();

    void dessiner(const model::Grille& grille);
    };

    // ModeExecution doit etre déclaré AVANT ModeGraphique, qui en hérite
    class ModeExecution
    {
    public:
        virtual ~ModeExecution() = default;

        virtual void lancer(model::Jeu& jeu) = 0;
    };

    class ModeConsole : public ModeExecution
    {
    private:
    std::string dossierSortie;
    io::GrilleWriter ecrivain;

    public:
    ModeConsole(const std::string& cheminEntree);

    void lancer(model::Jeu& jeu) override;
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