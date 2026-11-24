// ECDynArray<AddInItem>::GetCount: VC8's size() (start tested first, the start returned when it is null), out of
// line, one COMDAT per element type (e.g. <unsigned char> 0x00474F20, <AddInRecord> 0x00474FB0).
#include "AddInItem.h"

template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

// FUNCTION: 0x00479930 ECBase::ECDynArray<AddInItem>::GetCount
template unsigned int ECBase::ECDynArray<AddInItem>::GetCount();
