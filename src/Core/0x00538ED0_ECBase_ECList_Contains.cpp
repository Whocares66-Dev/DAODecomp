// ECList<CooldownEntry*>::Contains (one folded body for 4-byte elements: CooldownManager's lists, the scene's object
// queue, the cameras' followed objects): whether the element at value is in the list (std::find 0x0071C210, out of line).
#include "CooldownEntry.h"
#include "ECBase/ECList.h"
#include <algorithm>

template<class T> bool ECBase::ECList<T>::Contains(void* value)
{
    if (this->empty()) {
        return false;
    }
    return std::find(this->begin(), this->end(), *(const T*)value) != this->end();
}

// FUNCTION: 0x00538ED0 ECBase::ECList<CooldownEntry*>::Contains
template bool ECBase::ECList<CooldownEntry*>::Contains(void*);
