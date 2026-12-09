#pragma once

#include "Multithreading/SynchSafePointerListBase.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/ScopedLock.h"

namespace Multithreading
{
template <class T> class SynchSafePointerList : public virtual SynchSafePointerListBase
{
  public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};

template <class T> SynchSafePointerList<T>::SynchSafePointerList()
{
    strongCount = 0;
}

// Clears every holder still registered (each nulls itself and leaves the list). Out of line per T (0x004FA7A0,
// 0x005036C0, 0x0053C110, ... one body each).
template <class T> SynchSafePointerList<T>::~SynchSafePointerList()
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    while (!holders.IsEmpty())
    {
        holders.Back()->operator=(0);
    }
}
} // namespace Multithreading
