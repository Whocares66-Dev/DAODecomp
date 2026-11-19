namespace Pathfinding {
struct AreaGridEntry {
    ~AreaGridEntry();
};
}

namespace ECMemory {
void __cdecl Free(void* p);
}

namespace ECBase {
template <class T>
struct ECStaticArray {
    T* data;
    unsigned int count;
    void DeleteElements();
};
}

// FUNCTION: 0x0074D470
void ECBase::ECStaticArray<Pathfinding::AreaGridEntry*>::DeleteElements()
{
    for (unsigned int i = 0; i < count; ++i) {
        Pathfinding::AreaGridEntry* e = data[i];
        if (e != 0) {
            e->~AreaGridEntry();
            ECMemory::Free(e);
        }
        data[i] = 0;
    }
}
