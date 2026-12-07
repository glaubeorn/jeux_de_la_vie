#pragma once

#include "model.hpp"
#include "console.hpp"
#include "io.hpp"
#include "Regles.hpp"
#include "tests.hpp"
#include <string>

using namespace std;


namespace app{
    // Point d'entrée du programme : lit les arguments, charge la grille,
    // crée le jeu et choisit le mode d'exécution (console ou graphique).
    //
    // Utilisation :
    //   ./main <fichier> [console|graphique] [iterations] [delaiMs]
    //   ./main test
    class Application{
    private:
        int maxIterations=100;   // nombre d'itérations maximum
        int delaiMs=100;         // délai entre deux itérations en mode graphique

        // crée le mode demandé (avec new) ; renvoie nullptr si le mode est inconnu
        console::ModeExecution* creerMode(const string& mode,const string& chemin,const model::Grille& grille);
        void afficherUsage(const string& programme);

    public:
        int lancer(int argc,char** argv);
    };
}
