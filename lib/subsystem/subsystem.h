/**
 * @file subsystem.h
 * @brief A state machine that owns and scans a set of components.
 *
 * @author Christian Pedrigal
 */
#pragma once
#ifndef SUBSYSTEM
#define SUBSYSTEM

#include "state_machine.h"
#include "component.h"

/// Fixed capacity of a Subsystem's component list.
constexpr int MAX_NUMBER_OF_COMPONENTS = 10;

/**
 * @brief Groups up to MAX_NUMBER_OF_COMPONENTS components under one state
 *        machine and runs them every cycle.
 */
class Subsystem: public StateMachine
{
    private:
        // TODO: Convert this to a vector instead
        Component* components[MAX_NUMBER_OF_COMPONENTS];
        int numberOfComponents = 0;

    public:
        /**
         * @brief Add a component and make this subsystem its parent.
         * @return false if the list is already full
         */
        bool registerComponent(Component&);

        /** @brief Run each component's cycle, then this state machine's. */
        void CyclicLogic() override;
        void Initialize() override;
};

#endif