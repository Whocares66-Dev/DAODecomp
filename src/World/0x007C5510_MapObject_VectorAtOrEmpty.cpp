#include "MapTrail.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

template <class T> class VectorAtOrEmpty {
public:
    static char s_empty;
};

class MapObject {
public:
    template <class T> void* VectorAtOrEmpty(unsigned int index);
};

// FUNCTION: 0x007C5510
template <> void* MapObject::VectorAtOrEmpty<MapTrail>(unsigned int index)
{
    ECBase::ECDynArray<MapTrail>* self = (ECBase::ECDynArray<MapTrail>*)this;
    if (index < (unsigned int)self->size()) {
        if (!(index < (unsigned int)self->size())) _invalid_parameter_noinfo();
        return self->RawFirst() + index;
    }
    return &::VectorAtOrEmpty<MapTrail>::s_empty;
}
