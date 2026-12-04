#pragma once

#include "model.hpp"
#include <string>

using namespace std;


namespace io{
    class GrilleWriter{
    public:
        void write(const model::Grille& grille,const std::string& filename);
    };
    
    class GrilleLoader{
    public:
        model::Grille load(const string& path,const model::Grille& grille){
            
        };
    };
}