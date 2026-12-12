#pragma once
#ifndef STATE_MACHINE
#define STATE_MACHINE

#include <StandardCplusplus.h>
#include <string>
#include "cyclicfb.h"

enum class modeType {
    Mode1,
    Mode2,
    Mode3,
    Mode4
};

enum class stateType {
    STOP,
    RESETTING,
    READY,
    STARTING,
    EXECUTE
};

class Mode 
{
    private:
        modeType type;

    public:

        Mode(modeType type);

        Mode(modeType type, std::string name);

        std::string name;
};

class State 
{
    public:

        stateType type;

        State(stateType type);

        State(stateType type, std::string name);

        std::string name;
};

class StateMachine : public CyclicFB
{
    private:

        // Modes
        modeType currentMode = modeType::Mode1;
        modeType requestedMode = modeType::Mode1;

        // States
        // TODO: Use State class instead of stateType enum for
        // more generalization
        stateType currentState = stateType::STOP;
        stateType requestedState = stateType::STOP;

        // Other
        void updateState();
        
    protected:

        bool _TaskComplete = false;

        virtual void Stopped();
        virtual void Resetting();
        virtual void Ready();
        virtual void Starting();
        virtual void Execute();

    public:

        virtual ~StateMachine() = default;

        // Initialize
        bool initComplete = false;

        // Change State
        void changeState(stateType state);

        // Override
        void CyclicLogic() override;
        void Initialize() override;

};

#endif