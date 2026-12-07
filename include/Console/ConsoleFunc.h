#pragma once

#include "ECBase/ECString.h"

namespace Console
{
class ConsoleFunc
{
  public:
    ConsoleFunc(const ECBase::ECString &name);
    virtual void *ExecuteNoArguments() = 0;
    virtual void *Execute(void *args) = 0;
    virtual ~ConsoleFunc()
    {
    }
    virtual const ECBase::ECString &vf0C()
    {
        return unk4;
    }
    ECBase::ECString unk4;
};
} // namespace Console
