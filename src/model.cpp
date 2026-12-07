#include "../include/model.hpp"
#include "../include/Regles.hpp"   // nécessaire pour appeler rule.nextState(...)

using namespace std;


////////////////////////// Modèle du jeux de la vie ////////////////////////////////
namespace model{

////////////////////// États des cellules //////////////////////////

    bool EtatVivant::estVivant() const { return true; }
    char EtatVivant::symbol() const { return '1'; }
    const EtatVivant& EtatVivant::instance(){
        static EtatVivant etat;   // créé une seule fois, partagé par toutes les cellules
        return etat;
    }

    bool EtatMort::estVivant() const { return false; }
    char EtatMort::symbol() const { return '0'; }
    const EtatMort& EtatMort::instance(){
        static EtatMort etat;
        return etat;
    }


////////////////////// Cellules //////////////////////////

    Cellule::Cellule(const EtatCellule* etat):etat(etat),nextState(etat){}

    bool Cellule::isAlive() const{
        return etat->estVivant();
    }

    const EtatCellule& Cellule::getEtat() const{
        return *etat;
    }

    void Cellule::setEtat(const EtatCellule* etat){
        this->etat=etat;
    }

    void Cellule::preparerSuivant(const Regles::Regle& rule,int VoisinsVivants){
        nextState=rule.nextState(*etat,VoisinsVivants);
    }

    bool Cellule::appliquer(){
        if(nextState!=etat){
            etat=nextState;
            return true;
        }
        return false;
    }


/////////////////////////// GRILLE ////////////////////////////

    // toutes les cellules sont mortes au départ
    Grille::Grille(int lignes,int colonnes)
        :lignes(lignes),colonnes(colonnes),
         cellules(lignes,vector<Cellule>(colonnes,Cellule(&EtatMort::instance()))){}

    int Grille::getLignes() const {return lignes;}
    int Grille::getColonnes() const {return colonnes;}
    Cellule& Grille::getCellule(int l,int c) {return cellules[l][c];}
    const Cellule& Grille::getCellule(int l,int c) const {return cellules[l][c];}

    int Grille::compteVoisinsVivants(int l,int c){
        int VoisinsVivant=0;
        //on fait le tour de la cellule et on compte le nombre de voisins vivants
        for(int i=l-1;i<=l+1;i++){
            for(int j=c-1;j<=c+1;j++){
                if(i>=0 && i<lignes && j>=0 && j<colonnes && !(i==l && j==c)){
                    if(cellules[i][j].isAlive()){
                        VoisinsVivant++;
                    }
                }
            }
        }
        return VoisinsVivant;
    }

    //préparation de l'état suivant de chaque cellule
    void Grille::calculerSuivant(const Regles::Regle& rule){
        for(int i=0;i<lignes;i++){
            for(int j=0;j<colonnes;j++){
                cellules[i][j].preparerSuivant(rule,compteVoisinsVivants(i,j));
            }
        }
    }

    //application de l'état suivant de chaque cellule
    bool Grille::appliquerSuivant(){
        bool changed=false;
        for(int i=0;i<lignes;i++){
            for(int j=0;j<colonnes;j++){
                if(cellules[i][j].appliquer()){
                    changed=true;
                }
            }
        }
        return changed;
    }

    //verification des grilles supposées identiques
    bool Grille::operator==(const Grille& other) const{
        if(lignes!=other.lignes || colonnes!=other.colonnes){
            return false;
        }
        for(int i=0;i<lignes;i++){
            for(int j=0;j<colonnes;j++){
                if(cellules[i][j].isAlive()!=other.cellules[i][j].isAlive()){
                    return false;
                }
            }
        }
        return true;
    }


/////////////////////////// JEU ////////////////////////////

    Jeu::Jeu(Grille grille,Regles::Regle* regle,int maxIteration)
        :grille(grille),regle(regle),iteration(0),maxIteration(maxIteration),stable(false){}

    Jeu::~Jeu(){
        delete regle;   // la règle a été créée avec new et appartient au Jeu
    }

    //une itération : calcul puis application de l'état suivant
    bool Jeu::etape(){
        grille.calculerSuivant(*regle);
        bool changed=grille.appliquerSuivant();
        iteration++;
        stable=!changed;
        return changed;
    }

    bool Jeu::estTermine(){
        return stable || iteration>=maxIteration;
    }

    int Jeu::getIteration() {return iteration;}
    const Grille& Jeu::getGrille() {return grille;}
}
//////////////////////////////////////////////////////////////////////////////////
