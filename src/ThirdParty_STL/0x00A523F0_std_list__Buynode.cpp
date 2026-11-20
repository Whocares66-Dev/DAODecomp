#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace Pathfinding {
struct AStarSearch {
    struct Node { int unk0, unk4, unk8, unkC, unk10; bool operator==(const Node& n) const { return unk0 == n.unk0; } bool operator<(const Node& n) const { return unk0 < n.unk0; } };
};
}

// FUNCTION: 0x00A523F0 std::list<std::pair<unsigned int const,Pathfinding::AStarSearch::Node>>::_Buynode
template class std::list<std::pair<const unsigned int, Pathfinding::AStarSearch::Node> >;

