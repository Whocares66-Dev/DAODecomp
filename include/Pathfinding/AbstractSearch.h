void __cdecl operator delete(void*) throw();
#pragma once
#include <vector>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include <Pathfinding/SearchEnvironment.h>
#include <EC/ITimer.h>
namespace Pathfinding {
struct Quad { float priority; float costSoFar; unsigned id; unsigned parent; };
class AStarSearch {
public:
    AStarSearch();
    ~AStarSearch() throw();
    Quad* HeapFront(Quad* result);
    void HeapPop();
    void HeapPush(const Quad& node);
    void HeapPush(void* node);
    void HeapUpdate(void* node);
    void Clear();
    int NodeState(Quad* node);
    void BuildPath(const Quad* node, std::vector<unsigned>* route);
    std::vector<unsigned> heap;
    char pad10[0x40];
};
class AbstractSearch : public AStarSearch {
public:
    AbstractSearch();
    void PushOpenNode(void* cur, float* node, void* env, unsigned goal);
    void RelaxOpenNode(void* cur, float* node, void* env, unsigned goal);
    void Search(SearchEnvironment* env, unsigned start, unsigned goal, std::vector<unsigned>* route, EC::ITimer* timer, float timeLimit);
    unsigned expanded;
    std::vector<unsigned> neighbours;
};
}
