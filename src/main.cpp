#include "../include/application.hpp"

// Point d'entrée : toute la logique est dans app::Application
//   ./main <fichier> [console|graphique] [iterations] [delaiMs]
//   ./main test
int main(int argc, char** argv){
    app::Application application;
    return application.lancer(argc, argv);
}
