#include "../include/tests.hpp"

#include <iostream>

using namespace std;


////////////////////////// Tests unitaires ////////////////////////////////
namespace tests{

/////////////////////////// outils ////////////////////////////

    model::Grille TesteurJeu::creerGrille(int lignes,int colonnes,const vector<pair<int,int>>& vivantes){
        model::Grille grille(lignes,colonnes);   // toutes les cellules mortes
        for(const pair<int,int>& cellule:vivantes){
            grille.getCellule(cellule.first,cellule.second).setEtat(&model::EtatVivant::instance());
        }
        return grille;
    }

    void TesteurJeu::verifier(const string& nom,bool resultat){
        if(resultat){
            reussis++;
            cout<<"[OK]    "<<nom<<endl;
        }else{
            echoues++;
            cout<<"[ECHEC] "<<nom<<endl;
        }
    }


/////////////////////////// test paramétré ////////////////////////////

    bool TesteurJeu::testerApresIterations(model::Grille initiale,const model::Grille& attendue,int n){
        // le Jeu libère la règle dans son destructeur
        model::Jeu jeu(initiale,new Regles::ConwayRule(),n);
        for(int i=0;i<n;i++){
            jeu.etape();
        }
        return jeu.getGrille()==attendue;
    }


/////////////////////////// liste des tests ////////////////////////////

    void TesteurJeu::lancerTous(){
        reussis=0;
        echoues=0;
        cout<<"===== Tests du jeu de la vie ====="<<endl;

        // une cellule seule meurt d'isolement
        verifier("cellule isolee meurt apres 1 iteration",
            testerApresIterations(creerGrille(3,3,{{1,1}}),
                                  creerGrille(3,3,{}),1));

        // le bloc 2x2 est stable
        model::Grille bloc=creerGrille(4,4,{{1,1},{1,2},{2,1},{2,2}});
        verifier("bloc 2x2 stable apres 5 iterations",
            testerApresIterations(bloc,bloc,5));

        // le clignotant alterne horizontal / vertical
        model::Grille horizontal=creerGrille(5,5,{{2,1},{2,2},{2,3}});
        model::Grille vertical=creerGrille(5,5,{{1,2},{2,2},{3,2}});
        verifier("clignotant vertical apres 1 iteration",
            testerApresIterations(horizontal,vertical,1));
        verifier("clignotant horizontal apres 2 iterations",
            testerApresIterations(horizontal,horizontal,2));

        // naissance : une cellule morte avec exactement 3 voisines devient vivante
        verifier("naissance avec 3 voisines (coin -> bloc)",
            testerApresIterations(creerGrille(4,4,{{1,1},{1,2},{2,1}}),
                                  creerGrille(4,4,{{1,1},{1,2},{2,1},{2,2}}),1));

        // le planeur (exemple de l'énoncé) se décale d'une case en diagonale en 4 itérations
        verifier("planeur decale de (1,1) apres 4 iterations",
            testerApresIterations(creerGrille(5,10,{{0,2},{1,3},{2,1},{2,2},{2,3}}),
                                  creerGrille(5,10,{{1,3},{2,4},{3,2},{3,3},{3,4}}),4));

        cout<<"===== "<<reussis<<" reussi(s), "<<echoues<<" echoue(s) ====="<<endl;
    }

    bool TesteurJeu::toutReussi() const{
        return echoues==0;
    }
}
//////////////////////////////////////////////////////////////////////////////////
