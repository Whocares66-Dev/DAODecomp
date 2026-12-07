#pragma once

#include "CVirtualMachineStack.h"

class ScriptStackValue
{
  public:
    ScriptStackValue();
    void Init(int tag, const CVirtualMachineStack::Cell *source, CVirtualMachineStack *ownerStack);
    ~ScriptStackValue();
    int tag;                     // +0x0
    CVirtualMachineStack::Cell value; // +0x4
    CVirtualMachineStack *owner; // +0x8
};
