#include "Pathfinding/MapAbstraction.h"  // verified class header (tools/adopt.py)
struct ECMemory {
    static void operator_delete(void* p);
};

// FUNCTION: 0x00A497C0
void Pathfinding::Grid::SetAbstraction(void* mapAbstraction)
{
    MapAbstraction* old = this->abstraction;
    if (old != 0) {
        old->Free();
        ECMemory::operator_delete(old);
        this->abstraction = 0;
    }
    this->abstraction = (MapAbstraction*)mapAbstraction;
}
