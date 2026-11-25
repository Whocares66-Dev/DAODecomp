// ECDynArray<Elem148>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem> 0x00479930).
#include "ECBase/ECDynArray.h"

// The address library's Elem148: no header yet; 0x94 bytes, the stride this divides by.
struct Elem148 {
    char pad[0x94];
};
template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

// FUNCTION: 0x00474F50 ECBase::ECDynArray<Elem148>::GetCount
template unsigned int ECBase::ECDynArray<Elem148>::GetCount();
