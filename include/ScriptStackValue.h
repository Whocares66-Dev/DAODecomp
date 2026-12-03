#pragma once

#include "CVirtualMachineStack.h"

class ScriptStackValue
{
  public:
    ScriptStackValue();
    void Init(int tag, void *source, CVirtualMachineStack *ownerStack);
    ~ScriptStackValue();
    int tag;                     // +0x0 own, 1 files; also: ? tag (own, 3 files)
    void *value;                 // +0x4 own, 3 files; also: void * value (own, 1 files)
    CVirtualMachineStack *owner; // +0x8 own, 1 files; also: CVirtualMachineStack * owner (own, 1
                                 // files), int unk8 (used, 2 files)
};
