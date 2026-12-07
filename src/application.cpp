#include "../include/application.hpp"

#include <iostream>
#include <stdexcept>

using namespace std;


////////////////////////// Application ////////////////////////////////
namespace app{

    void Application::afficherUsage(const string& programme){
        cerr<<"Utilisation :"<<endl;
        cerr<<"  "<<programme<<" <fichier> [console|graphique] [iterations] [delaiMs]"<<endl;
        cerr<<"  "<<programme<<" test"<<endl;
        cerr<<"Par defaut : mode console, 100 iterations, 100 ms entre deux iterations."<<endl;
    }

    console::ModeExecution* Application::creerMode(const string& mode,const string& chemin,const model::Grille& grille){
        if(mode=="console"){
            return new console::ModeConsole(chemin);
        }
        if(mode=="graphique"){
            return new console::ModeGraphique(grille.getLignes(),grille.getColonnes(),delaiMs);
        }
        return nullptr;   // mode inconnu
    }

    int Application::lancer(int argc,char** argv){
        string programme=argv[0];

        if(argc<2){
            afficherUsage(programme);
            return 1;
        }

        // mode test : lance les tests unitaires, pas besoin de fichier
        if(string(argv[1])=="test"){
            tests::TesteurJeu testeur;
            testeur.lancerTous();
            return testeur.toutReussi() ? 0 : 1;
        }

        string chemin=argv[1];
        string mode=(argc>=3) ? argv[2] : "console";

        try{
            // arguments optionnels : nombre d'itérations et délai
            if(argc>=4){
                maxIterations=stoi(argv[3]);
            }
            if(argc>=5){
                delaiMs=stoi(argv[4]);
            }
            if(maxIterations<=0 || delaiMs<0){
                throw invalid_argument("valeur negative");
            }
        }catch(const exception&){
            cerr<<"Erreur : iterations et delaiMs doivent etre des entiers positifs."<<endl;
            afficherUsage(programme);
            return 1;
        }

        try{
            // chargement de la grille depuis le fichier
            model::Grille grille=io::GrilleLoader().load(chemin);

            // création du jeu (le Jeu libère la règle dans son destructeur)
            model::Jeu jeu(grille,new Regles::ConwayRule(),maxIterations);

            // choix du mode d'exécution
            console::ModeExecution* modeExecution=creerMode(mode,chemin,grille);
            if(modeExecution==nullptr){
                cerr<<"Erreur : mode inconnu \""<<mode<<"\"."<<endl;
                afficherUsage(programme);
                return 1;
            }

            modeExecution->lancer(jeu);
            delete modeExecution;

            cout<<"Simulation terminee apres "<<jeu.getIteration()<<" iteration(s)."<<endl;
        }catch(const exception& e){
            cerr<<"Erreur : "<<e.what()<<endl;
            return 1;
        }
        return 0;
    }
}
//////////////////////////////////////////////////////////////////////////////////
