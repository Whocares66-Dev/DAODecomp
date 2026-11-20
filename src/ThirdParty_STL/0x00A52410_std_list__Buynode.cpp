#include <list>
#include <utility>

namespace Pathfinding {
struct AStarSearch {
    struct Node {
        unsigned int fields[5];
        bool operator==(const Node&) const { return false; }
        bool operator<(const Node&) const { return false; }
    };
};
}

// FUNCTION: 0x00A52410 std::list<std::pair<unsigned int const,Pathfinding::AStarSearch::Node>>::_Buynode
template class std::list<std::pair<const unsigned int, Pathfinding::AStarSearch::Node> >;
