void __cdecl operator delete(void *) throw();
#pragma once
#include <vector>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include <Pathfinding/SearchEnvironment.h>
#include <EC/ITimer.h>
#include "ECBase/ECHashMap.h"
namespace Pathfinding
{
struct Quad
{
    float priority;
    float costSoFar;
    unsigned id;
    unsigned parent;
};
class AStarSearch
{
  public:
    AStarSearch();
    ~AStarSearch() throw();
    Quad *HeapFront(Quad *result);
    void HeapPop();
    void HeapPush(const Quad &node);
    void HeapPush(void *node);
    void HeapSiftUp(unsigned short index);
    void HeapSiftDown(unsigned short index); // 0x00A52DA0
    void HeapUpdate(void *node);
    void Clear();
    int NodeState(Quad *node);
    void BuildPath(const Quad *node, std::vector<unsigned> *route);
    // the map's value, 0x14 bytes (structs.csv: the default Node stored from
    // 0x00A53083 to 0x00A5309A in the constructor 0x00A53020; HeapPush 0x00A53200
    // stores +0, +4, +8, +0xC and the word at +0x10)
    struct Node
    {
        float priority;           // +0x00
        float costSoFar;          // +0x04
        unsigned int id;          // +0x08
        unsigned int parent;      // +0x0C
        unsigned short heapIndex; // +0x10
        // the map's default value (operator[] 0x00A52B20) leaves the other words
        // as they are and stores 0 here; the constructor 0x00A53020 stores 0xFFFE
        Node() : heapIndex(0)
        {
        }
    };
    struct IsWorse
    {
        IsWorse()
        {
        }
        bool operator()(const Node &a, const Node &b) const;
    };
    std::vector<unsigned> heap; // +0x00
    // +0x10: the constructor builds it (0x00A53065 lea esi,[edi+0x10]; call
    // 0x00A52620, the hash map's constructor) and stores the default key (+0x38)
    // and Node (+0x3C); NodeState 0x00A52470 calls ECHashMap<unsigned
    // int,?>::Find on it; the destructor 0x00A4AB30 frees its bucket vector, then
    // its list
    ECBase::ECHashMap<unsigned int, Node> nodes;
};
typedef char AStarSearch_size_must_be_0x50[sizeof(AStarSearch) == 0x50 ? 1 : -1];
class AbstractSearch : public AStarSearch
{
  public:
    AbstractSearch();
    void PushOpenNode(void *cur, float *node, void *env, unsigned goal);
    void RelaxOpenNode(void *cur, float *node, void *env, unsigned goal);
    void Search(SearchEnvironment *env, unsigned start, unsigned goal, std::vector<unsigned> *route, EC::ITimer *timer,
                float timeLimit);
    unsigned expanded;
    std::vector<unsigned> neighbours;
};
} // namespace Pathfinding
