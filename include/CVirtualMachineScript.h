#pragma once

#include "ECBase/ECString.h"

// The VM's script record holds a resource handle; Resources.h's private support
// declarations are not needed here.
#pragma push_macro("DAO_ADOPT_AREA_LOAD_TYPES")
#ifndef DAO_ADOPT_AREA_LOAD_TYPES
#define DAO_ADOPT_AREA_LOAD_TYPES
#endif
#include "Resources.h"
#pragma pop_macro("DAO_ADOPT_AREA_LOAD_TYPES")

#include "CVirtualMachineStack.h"

class CVirtualMachineScript
{
  public:
    CVirtualMachineScript();
    bool ParseHeader(Resources *resource);
    void Clear();
    ~CVirtualMachineScript();
    CVirtualMachineStack *savedStack; // +0x0
    int savedSp;                      // +0x4
    int startAddress;                 // +0x8
    int savedReturnDepth;             // +0xC
    int savedReturnAddresses[128];    // +0x10
    int savedLevelBaseDepth;          // +0x210
    int scriptFlags;                  // +0x214
    unsigned char *code;              // +0x218
    int codeSize;                     // +0x21C
    ECBase::ECString name;            // +0x220
    Resources resourceHandle;         // +0x23C
};
typedef char CVirtualMachineScript_size[sizeof(CVirtualMachineScript) == 0x240 ? 1 : -1];
