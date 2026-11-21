#include "../../include/Pathfinding/FineSearchBase.h"
namespace ECMemory { void operator_delete(void* p) throw(); }
void __cdecl _invalid_parameter_noinfo();
// FUNCTION: 0x00A54A60
Pathfinding::FineSearchBase::FineSearchBase()
{
    pops = 0;
    heapCount = 0;
}
// FUNCTION: 0x00A54AB0
Pathfinding::FineSearchBase::~FineSearchBase() {
    if (heap.first != 0) {
        ECMemory::operator_delete(heap.first);
    }
    heap.first = 0;
    heap.last = 0;
    heap.end = 0;
}
// FUNCTION: 0x00A54AE0
void Pathfinding::FineSearchBase::Clear()
{
    NodeWordTable::Clear();
    std::vector<unsigned int>* h = &this->heap;
    unsigned int* last = h->last;
    if (this->heap.first > last) {
        _invalid_parameter_noinfo();
    }
    unsigned int* first = h->first;
    if (first > h->last) {
        _invalid_parameter_noinfo();
    }
    h->erase(std::vector<unsigned int>::_Iter(h, first), std::vector<unsigned int>::_Iter(h, last));
    this->pops = 0;
    this->heapCount = 0;
}
