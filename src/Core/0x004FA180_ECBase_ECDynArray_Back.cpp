#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004FA180
template<> void*& ECBase::ECDynArray<void*>::Back()
{
    return this->size() ? this->back() : s_default;
}
