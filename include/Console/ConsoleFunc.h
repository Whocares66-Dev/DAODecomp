#pragma once

#include "ECBase/ECString.h"

namespace Console
{
class ConsoleFunc
{
  public:
    ConsoleFunc(const ECBase::ECString &name);
    virtual ECBase::ECString *ExecuteNoArguments() = 0;
    virtual ECBase::ECString *Execute(ECBase::ECString *args) = 0;
    virtual ~ConsoleFunc();
    virtual const ECBase::ECString &vf0C()
    {
        return unk4;
    }
    ECBase::ECString unk4;
};
} // namespace Console
