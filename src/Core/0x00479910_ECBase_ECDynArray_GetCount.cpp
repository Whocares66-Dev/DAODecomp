// ECDynArray<OnlineRec24>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem> 0x00479930).
#include "HttpManager.h"
template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

// FUNCTION: 0x00479910 ECBase::ECDynArray<OnlineRec24>::GetCount
template unsigned int ECBase::ECDynArray<OnlineRec24>::GetCount();
