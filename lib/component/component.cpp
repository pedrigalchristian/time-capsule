/**
 * @file component.cpp
 * @brief Implementation of Component.
 */
#include "component.h"

void Component::registerParent(StateMachine* parent)
{

    this->parent = parent;

}