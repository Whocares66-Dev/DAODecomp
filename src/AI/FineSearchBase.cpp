#include "Pathfinding/FineSearch.h"
#include "Pathfinding/FineSearchBase.h"
// FUNCTION: 0x00A53850
int Pathfinding::FineSearch::HeapFront()
{
    return heap[0];
}

// FUNCTION: 0x00A54A60
Pathfinding::FineSearchBase::FineSearchBase()
{
    pops = 0;
    heapCount = 0;
}
// FUNCTION: 0x00A54AB0
Pathfinding::FineSearchBase::~FineSearchBase() {
}
// FUNCTION: 0x00A54AE0
void Pathfinding::FineSearchBase::Clear()
{
    NodeWordTable::Clear();
    heap.erase(heap.begin(), heap.end());
    this->pops = 0;
    this->heapCount = 0;
}
