#include "Pathfinding/MapAbstractionBuilder.h"
void __cdecl _invalid_parameter_noinfo();

struct Entry {
    unsigned short a;
    unsigned short b;
};

struct EntryVec {
    int proxy;
    Entry* first;
    Entry* last;
    Entry* end;
    const Entry& operator[](unsigned int i) const {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
};



using namespace Pathfinding;

// FUNCTION: 0x00A4ECA0
void MapAbstractionBuilder::SetParentEntrance(const EntryVec& offsets, void* bytes, unsigned int block, int k, int unused, unsigned char value)
{
    MapAbstractionBuilder* self = this;
    unsigned int idx = offsets[block].a - k - 1;
    self->WriteByte(idx, value, bytes);
}
