#include "../include/io.hpp"

#include <fstream>
#include <stdexcept>

using namespace std;


////////////////////////// Entrées / sorties fichier ////////////////////////////////
namespace io{

/////////////////////////// écriture du fichier ////////////////////////////

    void GrilleWriter::write(const model::Grille& grille,const string& path){
        ofstream fichier(path);
        if(!fichier){
            throw runtime_error("Impossible de creer le fichier : "+path);
        }

        // première ligne : la taille de la grille
        fichier<<grille.getLignes()<<" "<<grille.getColonnes()<<"\n";

        // puis une ligne par ligne de la grille : 1 = vivante, 0 = morte
        for(int i=0;i<grille.getLignes();i++){
            for(int j=0;j<grille.getColonnes();j++){
                if(j>0){
                    fichier<<" ";
                }
                fichier<<grille.getCellule(i,j).getEtat().symbol();
            }
            fichier<<"\n";
        }
    }


/////////////////////////// lecture du fichier ////////////////////////////

    model::Grille GrilleLoader::load(const string& path){
        ifstream fichier(path);
        if(!fichier){
            throw runtime_error("Impossible d'ouvrir le fichier : "+path);
        }

        // première ligne : la taille de la grille
        int lignes,colonnes;
        if(!(fichier>>lignes>>colonnes) || lignes<=0 || colonnes<=0){
            throw runtime_error("Taille de grille invalide dans : "+path);
        }

        // toutes les cellules sont mortes au départ (constructeur de Grille)
        model::Grille grille(lignes,colonnes);

        // puis la matrice de 0 et de 1
        for(int i=0;i<lignes;i++){
            for(int j=0;j<colonnes;j++){
                int valeur;
                if(!(fichier>>valeur)){
                    throw runtime_error("Il manque des cellules dans : "+path);
                }
                if(valeur==1){
                    grille.getCellule(i,j).setEtat(&model::EtatVivant::instance());
                }else if(valeur!=0){
                    throw runtime_error("Valeur invalide (ni 0 ni 1) dans : "+path);
                }
            }
        }
        return grille;
    }
}
//////////////////////////////////////////////////////////////////////////////////
