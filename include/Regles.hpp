#pragma once
#include "model.hpp"

using namespace std;

namespace Regles{
    class Regle{
    public:
        virtual const model::EtatCellule nextState(const model::EtatCellule& current,int VoisinsVivants) = 0;
    };
    class ConwayRule:public Regle{
    public:
        const model::EtatCellule nextState(const model::EtatCellule& current, int VoisinsVivants) override {
            model::EtatCellule nextState = current;
            if (!current.isAlive() && VoisinsVivants == 3) {
                nextState= new EtatVivant();
            } else if (current.isAlive() && (VoisinsVivants < 2 || VoisinsVivants > 3)) {
                nextState= new EtatMort();
            }
            return nextState;
        }
    };
}