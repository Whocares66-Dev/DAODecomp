#pragma once

#if defined(Resources) && !defined(CVirtualMachineStack)
// LoadScript also uses the full resource and string interfaces directly.
#pragma push_macro("Resources")
#pragma push_macro("wstring")
#undef Resources
#undef wstring
#define ECString ResourceHeaderECString
#include "Resources.h"
#undef ECString
#define DAO_VM_RESTORE_RESOURCE_NAMES
#else
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

// Keep the VM string layout and the handle field spelling used by Clear().
#pragma push_macro("DAO_ADOPT_AREA_LOAD_TYPES")
#ifndef DAO_ADOPT_AREA_LOAD_TYPES
#define DAO_ADOPT_AREA_LOAD_TYPES
#endif
#pragma push_macro("resource")
#define resource unk0
#include "Resources.h"
#pragma pop_macro("resource")
#pragma pop_macro("DAO_ADOPT_AREA_LOAD_TYPES")
#endif

class CVirtualMachineStack {
public:
    void Clear();
};

class CVirtualMachineScript {
public:
    CVirtualMachineScript();
    bool ParseHeader(void* resource);
    void Clear();
    ~CVirtualMachineScript();
    CVirtualMachineStack* savedStack;  // +0x0 own, 2 files; also: ? savedStack (own, 3 files)
    int savedSp;  // +0x4 own, 5 files
    int startAddress;  // +0x8 own, 5 files
    int savedReturnDepth;  // +0xC own, 6 files
    int savedReturnAddresses[128];  // +0x10 own, 6 files
    int savedLevelBaseDepth;  // +0x210 own, 6 files
    int unk214;  // +0x214 own, 4 files; also: int field_0x214 (used, 1 files)
    unsigned char* code;  // +0x218 own, 5 files; also: void* code (used, 2 files), uint8_t* code (structs.csv, 1 files)
    int codeSize;  // +0x21C own, 7 files
    std::wstring name;  // +0x220 own, 7 files; also: int[7] namePad (own, 1 files)
    Resources resourceHandle;  // +0x23C own, 3 files; also: Resources resourceHandle (own, 1 files)
};

#ifdef DAO_VM_RESTORE_RESOURCE_NAMES
#pragma pop_macro("wstring")
#pragma pop_macro("Resources")
#undef DAO_VM_RESTORE_RESOURCE_NAMES
#endif
