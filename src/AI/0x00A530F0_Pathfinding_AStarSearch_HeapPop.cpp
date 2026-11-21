#include <vector>
namespace stdext { template<class K, class V> class hash_map { public: char pad0[0x40]; V* operator[](const K* key); }; }
namespace Pathfinding {
struct Node { unsigned int f0, f4, f8, fC; unsigned short w10; };
class AStarSearch { public:
 std::vector<unsigned int> heap;
 stdext::hash_map<unsigned int, Node> nodes;
 void HeapSiftDown(unsigned int index);
 void HeapPop();
};
}
// FUNCTION: 0x00A530F0
void Pathfinding::AStarSearch::HeapPop() {
 nodes.operator[](&heap[0])->w10 = 0xffff;
 heap[0] = heap.back();
 heap.pop_back();
 if (!heap.empty()) HeapSiftDown(0);
}
