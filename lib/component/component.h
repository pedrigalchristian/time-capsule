#pragma once
#ifndef COMPONENT
#define COMPONENT

#include "cyclicfb.h"
#include "state_machine.h"

class Component: public CyclicFB {
    private:
        StateMachine* parent = nullptr;
    public:
        // TODO: Add abort functions and parent collector 
        void registerParent(StateMachine* parent);
};

#endif