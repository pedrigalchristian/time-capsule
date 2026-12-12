#pragma once
#ifndef STATE_NODE
#define STATE_NODE
#include <StandardCplusplus.h>
#include <string>

class StateNode 
{
    private:
        std::string name;
    public:
        StateNode();
        StateNode(std::string name);
        std::string getName();
        void setName(std::string newName);
        bool operator==(const StateNode& rhs);
        bool operator!=(const StateNode& rhs);
};

#endif