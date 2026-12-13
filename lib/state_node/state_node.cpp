/**
 * @file state_node.cpp
 * @brief Implementation of StateNode.
 */
#include <state_node.h> // #include "state_node.h"

/**
 * Default constructor for State class. Assigns string member to ""
 */
StateNode::StateNode() 
{
    this->name = "";
}

/**
 * Parametrized constructor for State class.
 * 
 * @param name string to assign to class member name
 */
StateNode::StateNode(std::string name)
{
    this->name = name;
}

/**
 * Accesses the name string class member variable.
 * 
 * @return string of name of State Node
 */
std::string StateNode::getName()
{
    return this->name;
}

/**
 * Modifies the name string class member variable.
 * 
 * @param string of new name of State Node
 */
void StateNode::setName(std::string newName)
{
    this->name = newName;
}

/**
 * Overloads the equals (==) comparison boolean operator.
 * Determined by the name string class member.
 * 
 * @param rhs address of the StateNode member on the RHS to compare to.
 * @return true (1) if "this" StateNode and RHS StateNode have same name string. Else, false (0)
 */
bool StateNode::operator==(const StateNode& rhs)
{
    return (this->name).compare(rhs.name) == 0;
}

/**
 * Overloads the not equals (!=) comparison boolean operator.
 * Determined by the name string class member.
 * 
 * @param rhs address of the StateNode member on the RHS to compare to.
 * @return true (1) if "this" StateNode and RHS StateNode have different name string. Else, false (0)
 */
bool StateNode::operator!=(const StateNode& rhs)
{
    return (this->name).compare(rhs.name) != 0;
}
