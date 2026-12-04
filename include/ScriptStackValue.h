#pragma once

#include "CVirtualMachineStack.h"

class ScriptStackValue
{
  public:
    ScriptStackValue();
    void Init(int tag, void *source, CVirtualMachineStack *ownerStack);
    ~ScriptStackValue();
    int tag;                     // +0x0
    void *value;                 // +0x4
    CVirtualMachineStack *owner; // +0x8
};
