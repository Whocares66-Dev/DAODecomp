#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"

// FUNCTION: 0x004FA180
template<> Multithreading::SynchSafePointer<void>*& ECBase::ECDynArray<Multithreading::SynchSafePointer<void>*>::Back()
{
    return this->size() ? this->back() : s_default;
}
