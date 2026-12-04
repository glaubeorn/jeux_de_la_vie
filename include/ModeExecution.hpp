#pragma once

namespace model
{
    class Jeu;
}

namespace console
{
    class ModeExecution
    {
    public:
        virtual ~ModeExecution() = default;
        
        virtual void lancer(model::Jeu& jeu) = 0;
    };
}