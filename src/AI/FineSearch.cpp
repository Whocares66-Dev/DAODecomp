#include "Pathfinding/FineSearch.h"
#include <vector>
#include "Pathfinding/NodeWordTable.h"

using namespace Pathfinding;

void __cdecl _invalid_parameter_noinfo();

// From src/AI/0x00A536A0_Pathfinding_FineSearch_NodeF.cpp
// FUNCTION: 0x00A536A0
float FineSearch::NodeF()
{
    unsigned v = *(unsigned*)this;
    unsigned hi = (v >> 13) & 0x1fff;
    unsigned lo = v & 0x1fff;
    float a = (float)hi * 0.5;
    float b = (float)lo * 0.5;
    return a + b;
}

// From src/AI/0x00A53700_Pathfinding_FineSearch_HeapNodeWorse.cpp
// FUNCTION: 0x00A53700
__declspec(noinline) bool FineSearch::IsWorse::operator()(const unsigned int& a, const unsigned int& b) const
{
    float fVar1 = (float)(a & 0x1fff) * 0.5;
    float fVar2 = (float)(b & 0x1fff) * 0.5;
    float ha = (float)(a >> 13 & 0x1fff) * 0.5;
    float fVar5 = ha + fVar1;
    float hb = (float)(b >> 13 & 0x1fff) * 0.5;
    float fVar3 = hb + fVar2;
    if (fVar5 > fVar3 + 0.0010000000474974513)
        return true;
    fVar5 = ((FineSearch*)&a)->NodeF();
    fVar3 = ((FineSearch*)&b)->NodeF();
    if (!(fVar5 + 9.999999974752427e-07 < fVar3)) {
        if (fVar5 - 9.999999974752427e-07 <= fVar3) {
            return fVar1 < fVar2 - 0.0010000000474974513;
        }
    }
    return false;
}

// From src/AI/0x00A54B80_Pathfinding_FineSearch_HeapSiftUp.cpp
// FUNCTION: 0x00A54B80
void FineSearch::HeapSiftUp(unsigned int index)
{
    IsWorse worse;
    while (index != 0) {
        unsigned int parent = (index - 1) >> 1;
        if (!worse(NodeWordRef(heap[parent]), NodeWordRef(heap[index])))
            break;

        unsigned int childNode = heap[index];
        heap[index] = heap[parent];
        heap[parent] = childNode;
        index = parent;
    }
}

// From src/AI/0x00A54CD0_Pathfinding_FineSearch_HeapSiftDown.cpp
// FUNCTION: 0x00A54CD0
void FineSearch::HeapSiftDown(unsigned index)
{
    IsWorse worse;
    unsigned left = 2 * index + 1;
    unsigned right = 2 * index + 2;
    if (left >= heap.size())
        return;
    unsigned child;
    if (right >= heap.size())
        child = left;
    else
        child = worse(NodeWordRef(heap[left]), NodeWordRef(heap[right])) ? right : left;
    if (worse(NodeWordRef(heap[index]), NodeWordRef(heap[child]))) {
        unsigned saved = heap[index];
        heap[index] = heap[child];
        heap[child] = saved;
        HeapSiftDown(child);
    }
}

// From src/AI/0x00A55160_Pathfinding_FineSearch_HeapPop.cpp
// FUNCTION: 0x00A55160
void Pathfinding::FineSearch::HeapPop()
{
    heapCount = heapCount - 1;
    pops = pops + 1;
    unsigned* w = &NodeWordRef(heap[0]);
    *w = *w & 0xbfffffff;
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) {
        HeapSiftDown(0);
    }
}
