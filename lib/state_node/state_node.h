/**
 * @file state_node.h
 * @brief A named state, compared by name (copied from 3d-pacman).
 */
#pragma once
#ifndef STATE_NODE
#define STATE_NODE
#include <StandardCplusplus.h>
#include <string>

/** @brief A state identified by its name. */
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