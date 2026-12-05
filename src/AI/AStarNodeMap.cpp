#include "PCH/AIPCH.h"
#include "Pathfinding/AbstractSearch.h"

// The hash map members AStarSearch.cpp calls out of line (declared there without a body).
typedef ECBase::ECHashMap<unsigned, Pathfinding::AStarSearch::Node> AStarNodeMap;

typedef AStarNodeMap::Base::_Mybase AStarHash;

// FUNCTION: 0x0082BD10 clear
template void AStarHash::clear();

// FUNCTION: 0x00A52B20 stdext::hash_map<unsigned int,Pathfinding::AStarSearch::Node>::operator[]
template Pathfinding::AStarSearch::Node &AStarNodeMap::Base::operator[](const unsigned &);
