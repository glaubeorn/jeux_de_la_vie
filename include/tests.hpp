#pragma once

#include "model.hpp"
#include "Regles.hpp"
#include <string>
#include <vector>
#include <utility>

using namespace std;


namespace tests{
    // Tests unitaires
    class TesteurJeu{
    private:
        int reussis=0;
        int echoues=0;

        // crée une grille lignes x colonnes dont seules les cellules listées sont vivantes
        model::Grille creerGrille(int lignes,int colonnes,const vector<pair<int,int>>& vivantes);
        // affiche le résultat d'un test et met à jour les compteurs
        void verifier(const string& nom,bool resultat);

    public:
        // fait évoluer "initiale" pendant n itérations et compare le résultat à "attendue"
        bool testerApresIterations(model::Grille initiale,const model::Grille& attendue,int n);
        // lance tous les tests et affiche le bilan
        void lancerTous();
        // true si aucun test n'a échoué
        bool toutReussi() const;
    };
}
