#include <hash_map>
namespace Pathfinding { struct AStarSearch { struct Node { unsigned int fields[5]; bool operator==(const Node&) const { return false; } bool operator<(const Node&) const { return false; } }; }; }
struct Hash : stdext::hash_compare<unsigned int> { size_t operator()(unsigned int x) const { return x; } bool operator()(unsigned int a, unsigned int b) const { return a < b; } };
// FUNCTION: 0x00A526A0 stdext::_Hash::insert
template class stdext::hash_map<unsigned int, Pathfinding::AStarSearch::Node, Hash>;
