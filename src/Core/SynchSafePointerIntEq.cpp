#include "PCH/CorePCH.h"
#include "Multithreading/SynchSafePointer.h"

// FUNCTION: 0x00569130
template <> bool Multithreading::SynchSafePointer<int>::operator==(const SynchSafePointer &other) const
{
    return target == other.target;
}
