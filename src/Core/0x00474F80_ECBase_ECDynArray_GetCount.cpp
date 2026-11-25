// ECDynArray<Achievement>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem> 0x00479930).
#include "Achievement.h"
#include "ECBase/ECDynArray.h"
template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

// FUNCTION: 0x00474F80 ECBase::ECDynArray<Achievement>::GetCount
template unsigned int ECBase::ECDynArray<Achievement>::GetCount();
