#pragma once

#include "ModeExecution.hpp"
#include "AfficheurSfml.hpp"

namespace console
{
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