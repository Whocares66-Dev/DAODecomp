#pragma once

#include "Multithreading/ThreadManager.h"

namespace Eclipse
{
class DAThreadManager : public Multithreading::ThreadManager
{
  public:
    DAThreadManager();
    virtual ~DAThreadManager();
    virtual void Initialize(bool singleThreaded);
    virtual bool IsMultithreaded();
    bool multithreaded; // +0x68: 0 on a single core or without workers (Initialize), returned by IsMultithreaded
};
} // namespace Eclipse
