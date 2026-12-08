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
    virtual ~ConsoleFunc()
    {
    }
    virtual const ECBase::ECString &GetName()
    {
        return name;
    }
    ECBase::ECString name; // the command name, as registered
};
} // namespace Console
