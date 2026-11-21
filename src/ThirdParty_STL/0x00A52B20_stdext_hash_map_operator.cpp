#include <hash_map>
namespace Pathfinding { class AStarSearch { public: struct Node { int a,b,c,d; short e; Node() : e(0) {} }; }; }
// FUNCTION: 0x00A52B20 stdext::hash_map<unsigned int,Pathfinding::AStarSearch::Node>::operator[]
template class stdext::hash_map<unsigned int,Pathfinding::AStarSearch::Node>;
