/**
 * @file component.h
 * @brief A low-level device (LED, button, ...) owned by a Subsystem.
 *
 * @author Christian Pedrigal
 */
#pragma once
#ifndef COMPONENT
#define COMPONENT

#include "cyclicfb.h"
#include "state_machine.h"

/**
 * @brief A cyclic block that reports to a parent state machine.
 */
class Component: public CyclicFB {
    private:
        StateMachine* parent = nullptr; ///< Owning state machine, if registered.
    public:
        // TODO: Add abort functions and parent collector 
        /** @brief Record the state machine that owns this component. */
        void registerParent(StateMachine* parent);
};

#endif