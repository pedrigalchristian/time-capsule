/**
 * @file subsystem.cpp
 * @brief Implementation of Subsystem.
 *
 * @warning CyclicLogic() loops with `i <= numberOfComponents`, which reads
 *          one slot past the last registered component.
 */
#include "subsystem.h"

bool Subsystem::registerComponent(Component& component)
{
    // Silently return if max number of components is exceeded
    if (numberOfComponents >= MAX_NUMBER_OF_COMPONENTS)
        return false;

    // Add to list and increment number of components
    components[numberOfComponents] = &component;
    component.registerParent(this);

    numberOfComponents++;

    return true;
}

void Subsystem::CyclicLogic(){

    // Call components' CyclicLogic()
    for (int i = 0; i <= numberOfComponents; i++)
    {
        components[i]->CyclicLogic();

        // Call parent CyclicLogic
        StateMachine::CyclicLogic();
    }
};