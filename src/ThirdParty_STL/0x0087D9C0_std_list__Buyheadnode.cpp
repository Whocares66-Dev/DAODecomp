#include "Elem16.h"  // verified class header (tools/adopt.py)

void* __cdecl operator_new(unsigned int size);

// Allocates a 0x18-byte head node (its value is unused) and makes both links point at itself.
// FUNCTION: 0x0087D9C0 std::list<Elem16>::_Buynode
template<> std::list<Elem16>::_Nodeptr std::list<Elem16>::_Buynode() {
    _Nodeptr p = (_Nodeptr)operator_new(0x18);
    if (p != 0) p->_Next = p;
    if ((char*)p + 4 != 0) p->_Prev = p;
    return p;
}
std::list<Elem16>* MakeElem16List() { return new std::list<Elem16>; }
