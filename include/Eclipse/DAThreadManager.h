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
    union {
        bool unk68;
        bool f;
    };
};
} // namespace Eclipse
