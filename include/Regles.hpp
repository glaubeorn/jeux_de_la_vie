#pragma once
#include "model.hpp"

using namespace std;

namespace Regles{
    class Regle{
    public:
        virtual ~Regle() = default;
        // renvoie un pointeur vers l'état suivant (on ne peut pas renvoyer une classe abstraite par valeur)
        virtual const model::EtatCellule* nextState(const model::EtatCellule& current,int VoisinsVivants) const = 0;
    };
    class ConwayRule:public Regle{
    public:
        const model::EtatCellule* nextState(const model::EtatCellule& current, int VoisinsVivants) const {
            if (!current.estVivant() && VoisinsVivants == 3) {
                return &model::EtatVivant::instance();   // naissance
            }
            if (current.estVivant() && (VoisinsVivants < 2 || VoisinsVivants > 3)) {
                return &model::EtatMort::instance();     // mort (isolement ou surpopulation)
            }
            return &current;                             // l'état ne change pas
        }
    };
}