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
} // namespace Multithreading
