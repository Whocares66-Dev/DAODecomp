// ECDynArray<AddInRecord>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem> 0x00479930).
#include "AddInRecord.h"
template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

// FUNCTION: 0x00474FB0 ECBase::ECDynArray<AddInRecord>::GetCount
template unsigned int ECBase::ECDynArray<AddInRecord>::GetCount();
