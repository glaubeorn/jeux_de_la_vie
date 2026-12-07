#pragma once

#include "model.hpp"
#include <string>

using namespace std;


namespace io{
    class GrilleWriter{
    public:
        void write(const model::Grille& grille,const string& path);
    };

    class GrilleLoader{
    public:
        model::Grille load(const string& path);
    };
}
