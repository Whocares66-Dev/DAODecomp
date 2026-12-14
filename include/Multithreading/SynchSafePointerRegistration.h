#pragma once
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerListBase.h"

namespace Multithreading
{
// The +4 family calls the const AddHolder (0x004F45B0) and Remove (0x00538C90).
// MaterialShaderPointer.h overloads these operations for the two shader types.
template <class T> static inline void RegisterHolder(const T *object, SynchSafePointer<T> *holder, bool weak)
{
    object->AddHolder(holder, weak);
}

template <class T> static inline void UnregisterHolder(T *object, SynchSafePointer<T> *holder, bool weak)
{
    object->Remove(holder, weak);
}

} // namespace Multithreading
