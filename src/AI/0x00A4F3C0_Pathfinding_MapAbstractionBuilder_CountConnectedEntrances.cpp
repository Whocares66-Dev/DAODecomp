#include <windows.h>

void __cdecl operator_delete(void* p) throw();

void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    T* first;
    T* last;
    T* end;
    __forceinline unsigned int size() const { if (!first) return 0; return (unsigned int)(last-first); }
    __forceinline T& operator[](unsigned int i) { if (!first || i >= (unsigned int)(last-first)) _invalid_parameter_noinfo(); return first[i]; }
    vector() : first(0), last(0), end(0) {}
    ~vector() { if (first != 0) operator_delete(first); }
};
}

void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding {

struct EdgeRef {
    unsigned short block;
    unsigned short entrance;
};

class EntryList {
public:
    int unk0;
    std::vector<EdgeRef> items;
};

class MapAbstraction {
public:
    void Neighbours(unsigned int block, unsigned int entrance, EntryList* out);
};

class VisitedSet {
public:
    int unk0;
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
    if ((set->bits.first[block] >> entrance) & 1) return 0;
    {
        if (block >= (set->bits.first == 0 ? 0 : (unsigned int)(set->bits.last - set->bits.first)))
            _invalid_parameter_noinfo();
        visited = (VisitedSet*)1;
        set->bits.first[block] |= 1u << entrance;
        EntryList local;

        abstraction->Neighbours(block, entrance, &local);

        i = 0;
        while (i < local.items.size()) {
            int sub = CountConnectedEntrances(abstraction, local.items[i].block, local.items[i].entrance, set);
            visited = (VisitedSet*)((int)visited + sub);
            i++;
        }
    }
    return (int)visited;
}


