#pragma once
#ifndef SUBSYSTEM
#define SUBSYSTEM

#include "state_machine.h"
#include "component.h"

constexpr int MAX_NUMBER_OF_COMPONENTS = 10;

class Subsystem: public StateMachine
{
    private:
        // TODO: Convert this to a vector instead
        Component* components[MAX_NUMBER_OF_COMPONENTS];
        int numberOfComponents = 0;

    public:
        bool registerComponent(Component&);

        void CyclicLogic() override;
        void Initialize() override;
};

#endif