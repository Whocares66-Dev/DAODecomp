#pragma once

#include "Fesl/FeslUnknown_00422490.h"

namespace Fesl
{

class UserInfo;

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59D0.
class CallbackPoolNode : public PoolNode
{
  public:
    struct Callback
    {
        typedef void(__cdecl *Dispatch)(Callback *, int, UserInfo **, unsigned);
        typedef void(__cdecl *Plain)(int, UserInfo **, unsigned);
        Dispatch dispatch;
        void *receiver;
        union {
            Plain plain;
            void(__thiscall *method)(void *, int, UserInfo **, unsigned);
        };
        unsigned word3, word4, word5;
        unsigned id;
    };
    virtual __forceinline void *GetValue()
    {
        return &value;
    }
    virtual void SetValue(const void *input); // 0x00442DA0
    virtual void ReleaseValue();              // 0x00442940

  private:
    Callback value;
};

typedef char FeslUnknown_00442940_size[sizeof(CallbackPoolNode) == 0x24 ? 1 : -1];

} // namespace Fesl
