#pragma once

#include "Fesl/FeslUnknown_00422490.h"

namespace Fesl
{

class FeslUnknown_0041E270;

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59D0.
class FeslUnknown_00442940 : public FeslUnknown_00422490
{
  public:
    struct Callback
    {
        typedef void(__cdecl *Dispatch)(Callback *, int, FeslUnknown_0041E270 **, unsigned);
        typedef void(__cdecl *Plain)(int, FeslUnknown_0041E270 **, unsigned);
        Dispatch dispatch;
        void *receiver;
        union {
            Plain plain;
            void(__thiscall *method)(void *, int, FeslUnknown_0041E270 **, unsigned);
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

typedef char FeslUnknown_00442940_size[sizeof(FeslUnknown_00442940) == 0x24 ? 1 : -1];

} // namespace Fesl
