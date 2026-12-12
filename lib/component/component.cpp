#include "component.h"

void Component::registerParent(StateMachine* parent)
{

    this->parent = parent;

}