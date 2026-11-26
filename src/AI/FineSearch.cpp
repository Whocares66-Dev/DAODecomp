#include "Pathfinding/FineSearch.h"
#include <vector>
#include "Pathfinding/NodeWordTable.h"  // verified class header (tools/adopt.py)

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
bool __stdcall FineSearch::HeapNodeWorse(unsigned int* a, unsigned int* b)
{
    float fVar1 = (float)(*a & 0x1fff) * 0.5;
    float fVar2 = (float)(*b & 0x1fff) * 0.5;
    float ha = (float)(*a >> 13 & 0x1fff) * 0.5;
    float fVar5 = ha + fVar1;
    float hb = (float)(*b >> 13 & 0x1fff) * 0.5;
    float fVar3 = hb + fVar2;
    if (fVar5 > fVar3 + 0.0010000000474974513)
        return true;
    fVar5 = ((FineSearch*)a)->NodeF();
    fVar3 = ((FineSearch*)b)->NodeF();
    if (!(fVar5 + 9.999999974752427e-07 < fVar3)) {
        if (fVar5 - 9.999999974752427e-07 <= fVar3) {
            return fVar1 < fVar2 - 0.0010000000474974513;
        }
    }
    return false;
}

// From src/AI/0x00A55160_Pathfinding_FineSearch_HeapPop.cpp
// FUNCTION: 0x00A55160
void Pathfinding::FineSearch::HeapPop()
{
    unk34 = unk34 - 1;
    unk38 = unk38 + 1;
    unsigned* w = &((NodeWordTable*)this)->NodeWordRef(heap[0]);
    *w = *w & 0xbfffffff;
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) {
        HeapSiftDown(0);
    }
}
