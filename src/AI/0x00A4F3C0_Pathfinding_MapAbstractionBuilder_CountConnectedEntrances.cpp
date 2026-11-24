void __cdecl operator delete(void*) throw();
#include "Pathfinding/MapAbstraction.h"  // verified class header (tools/adopt.py)


namespace Pathfinding {

struct EdgeRef {
    unsigned short block;
    unsigned short entrance;
};

}

namespace Pathfinding {

struct EdgeList {
    EdgeRef* first;
    EdgeRef* last;
    EdgeRef* end;
    __forceinline unsigned int size() const { if (!first) return 0; return (unsigned int)(last-first); }
    __forceinline EdgeRef& operator[](unsigned int i) { if (!first || i >= (unsigned int)(last-first)) _invalid_parameter_noinfo(); return first[i]; }
    EdgeList() : first(0), last(0), end(0) {}
    ~EdgeList() { if (first != 0) ::operator delete(first); }
};
class EntryList {
public:
    int unk0;
    EdgeList items;
};

class VisitedSet {
public:
    std::vector<unsigned int> bits;
};

class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int CountConnectedEntrances(MapAbstraction* abstraction, unsigned int block, unsigned int entrance, VisitedSet* volatile visited);
};

}

using namespace Pathfinding;

// FUNCTION: 0x00A4F3C0
int MapAbstractionBuilder::CountConnectedEntrances(MapAbstraction* abstraction, unsigned int block, unsigned int entrance, VisitedSet* volatile visited)
{
    VisitedSet* set = visited;
    unsigned int i = 0;
    if (block >= set->bits.size())
        _invalid_parameter_noinfo();
    if ((Storage(set->bits).first[block] >> entrance) & 1) return 0;
    {
        if (block >= (Storage(set->bits).first == 0 ? 0 : (unsigned int)(Storage(set->bits).last - Storage(set->bits).first)))
            _invalid_parameter_noinfo();
        visited = (VisitedSet*)1;
        Storage(set->bits).first[block] |= 1u << entrance;
        EntryList local;

        abstraction->Neighbours(block, entrance, (std::vector<unsigned int>*)&local);

        i = 0;
        while (i < local.items.size()) {
            int sub = CountConnectedEntrances(abstraction, local.items[i].block, local.items[i].entrance, set);
            visited = (VisitedSet*)((int)visited + sub);
            i++;
        }
    }
    return (int)visited;
}

