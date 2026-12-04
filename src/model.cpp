#include "../include/model.hpp"

using namespace std;



////////////////////////// Modèle du jeux de la vie ////////////////////////////////
namespace model{

    
/////////////////////////// GRILLE ////////////////////////////
    class Grid{
    private:
        int lignes;
        int colonnes;
        vector<vector<Cellule>> cellules;
    public:
        Grid(int lignes,int colonnes):lignes(lignes),colonnes(colonnes){};
        int getlignes() {return lignes;};
        int getcolonnes() {return colonnes;};
        Cellule& getCellule(int l,int c) {return cellules[l][c];};

        int compteVoisinsVivants(int l,int c){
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
        };

        //préparation de l'état suivant de chaque cellule
        void calculerSuivant(const Regles::Regle& rule){
            for(int i=0;i<lignes;i++){
                for(int j=0;j<colonnes;j++){
                    cellules[i][j].preparerSuivant(rule,compteVoisinsVivants(i,j));
                }
            }
        };

        //application de l'état suivant de chaque cellule
        bool appliquerSuivant(){
            bool changed=false;
            for(int i=0;i<lignes;i++){
                for(int j=0;j<colonnes;j++){
                    if(cellules[i][j].appliquer()){
                        changed=true;
                    }
                }
            }
            return changed;
        };

        //verification des grilles supposées identiques
        bool operator==(const Grid& other){
            if(lignes!=other.lignes || colonnes!=other.colonnes){
                return false;
            }
            for(int i=0;i<lignes;i++){
                for(int j=0;j<colonnes;j++){
                    if(cellules[i][j].getEtat()!=other.cellules[i][j].getEtat()){
                        return false;
                    }
                }
            }
            return true;
        };
    };



////////////////////// Cellules //////////////////////////

    class Cellule{
    private:
        const EtatCellule* Etat;
        const EtatCellule* nextState;
    public:
        Cellule(const EtatCellule* Etat):Etat(Etat){};
        bool isAlive(){
            for(int i=0;i<=sizeof(Etat);i++){
                cout << Etat[i];
            }
        };
        const EtatCellule& getEtat(){
            return *Etat;
        }
        void setEtat(const EtatCellule* Etat){
            this->Etat=Etat;   
        }
        void preparerSuivant(const Regles::Regle& rule,int VoisinsVivants){
            nextState=rule.nextState(*Etat,VoisinsVivants);
        }
        bool appliquer(){
            if(nextState!=Etat){
                Etat=nextState;
                return 1;
            }
            return 0;
        }
    };
    
    class EtatCellule{
    public:
        virtual bool isAlive()=0;
        virtual char symbol();
    };

    class EtatVivant:public EtatCellule{
        bool isAlive() {return 1;}
        char symbol(){}
        const EtatVivant& instance();
    };
    class EtatMort:public EtatCellule{
        bool isAlive() {return 0;}
        char symbol(){}
        const EtatMort& instance();
    };

}
//////////////////////////////////////////////////////////////////////////////////