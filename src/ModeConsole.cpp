#include "../include/console.hpp"
#include <filesystem>



namespace console
{
    ModeConsole::ModeConsole(const std::string& cheminEntree)
        : dossierSortie(cheminEntree + "_out")
    {
        std::filesystem::create_directories(dossierSortie);
    }

    void ModeConsole::lancer(model::Jeu& jeu)
    {
    while (!jeu.estTermine())
    {
        jeu.etape();

        std::string chemin = dossierSortie
            + "/generation_"
            + std::to_string(jeu.getIteration())
            + ".txt";

        ecrivain.write(jeu.getGrille(), chemin);
    }
    }
}