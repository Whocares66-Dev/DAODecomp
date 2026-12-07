#pragma once

#include "Multithreading/SynchSafePointerListBase.h"
#include "Multithreading/SynchSafePointer.h"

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
} // namespace Multithreading
