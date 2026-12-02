#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <optional>

using namespace std;

////////////////////// fichier SFML de base (SFML 3) /////////////////////////
const int cellSize = 10;
const int gridWidth = 80;
const int gridHeight = 80;

vector<vector<int>> grid(gridWidth, vector<int>(gridHeight));

void initializeGrid() {
    srand(time(0));
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            grid[x][y] = rand() % 2;  // Randomly initialize cells as alive or dead
        }
    }
}

void renderGrid(sf::RenderWindow &window) {
    int x, y;

    window.clear();
    sf::RectangleShape cell(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));
    for (x = 0; x < gridWidth; ++x) {
        for (y = 0; y < gridHeight; ++y) {
            if (grid[x][y] == 1) {
                // SFML 3 : setPosition prend un sf::Vector2f
                cell.setPosition(sf::Vector2f(static_cast<float>(x * cellSize),
                                              static_cast<float>(y * cellSize)));
                window.draw(cell);
            }
        }
    }
    window.display();
}

int main() {
    // SFML 3 : VideoMode prend un sf::Vector2u
    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(gridWidth * cellSize),
                                           static_cast<unsigned>(gridHeight * cellSize)}),
                            "Game of Life");

    initializeGrid();

    while (window.isOpen()) {
        // SFML 3 : pollEvent() renvoie un std::optional<sf::Event>
        while (const optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        renderGrid(window);

        sf::sleep(sf::milliseconds(100));
    }

    return 0;
}
////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////// Modèle du jeux de la vie ////////////////////////////////
namespace model{
    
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
                    cellules[i][j].prepareNext(rule,compteVoisinsVivants(i,j));
                }
            }
        };

        //application de l'état suivant de chaque cellule
        bool appliquerSuivant(){
            bool changed=false;
            for(int i=0;i<lignes;i++){
                for(int j=0;j<colonnes;j++){
                    if(cellules[i][j].applyNext()){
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
                cout<<Etat[i];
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
        virtual bool isAlive()=false;
        virtual char symbol();
    };

    class EtatVivant:public EtatCellule{
        bool isAlive() {return 1}
        char symbol(){}
        const EtatVivant& instance()
    };
    class EtatMort:public EtatCellule{
        bool isAlive() {return 0}
        char symbol(){}
        const EtatVivant& instance()
    };

}
//////////////////////////////////////////////////////////////////////////////////

///////////////////////// Régle du jeux de la vie ////////////////////////////////
namespace Regles{
    class Regle{
    public:
        virtual const model::EtatCellule nextState(const model::EtatCellule& current,int VoisinsVivants);
    };

    class ConwayRule:public Regle{
    public:
        const model::EtatCellule nextState(const model::EtatCellule& current,int VoisinsVivants){
            model::EtatCellule nextState;
            if(current.isAlive() == 0 && VoisinsVivant==3){
                nextState.EtatVivant();
            }
            else if(current.isAlive() == 1 && (VoisinsVivant==2 || VoisinsVivant==3)){
                nextState.EtatMort();
            }
            else if(current.isAlive() == 1 && VoisinsVivant<2){
                nextState.EtatMort();
            }
            else if(current.isAlive() == 1 && VoisinsVivant>3){
                nextState.EtatMort();
            }
            return nextState;
        }
    };
}
////////////////////////////////////////////////////////////////////////////////////

