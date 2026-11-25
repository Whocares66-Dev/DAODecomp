// ECDynArray<OnlineRec84>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem> 0x00479930).
#include "ECBase/ECDynArray.h"

// The address library's OnlineRec84 (OnlineFeatures' game records): no header yet; 0x84 bytes, the stride this divides by.
struct OnlineRec84 {
    char pad[0x84];
};
template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

// FUNCTION: 0x00474F30 ECBase::ECDynArray<OnlineRec84>::GetCount
template unsigned int ECBase::ECDynArray<OnlineRec84>::GetCount();
