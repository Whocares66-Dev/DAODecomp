#include "Physics/IPhysicsTriggerReport.h"  // verified class header (tools/adopt.py)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void __cdecl operator delete(void*);

namespace Physics {

}

struct FeslResultState { int pad[0x105]; int result; };
struct FeslObject {
    int unk0;
    FeslResultState* unk4;
    int unk8;
    void FUN_00436B80(void* value);
    void FUN_00436AE0(void* value);
    int FUN_0041CD40(FeslObject* arg);
};

// Copies two fields into the supplied Fesl object and returns its result state.

extern struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void Free(void*, int);
} *DAT_00C1D9E0;
struct FESL { static void Free(void*, unsigned, unsigned); };

struct FeslEnum {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11();
    virtual int First();
    virtual bool Next(int* id, char* buf, int size);

    int count;
    char name[0x20];
    char text[0x20];
    int unk48;

    void Init(int a, const char* s1, const char* s2);
};

// Initializes the two 32-byte strings and counts the entries by enumeration.

namespace DirtySDK { char* TagFieldSplit(char*, char*, int); }
struct FeslFilter {
    char pad[8];
    char unk8[32];
    char unk28[1];
    bool FUN_0041D2C0(char** input, char* output, unsigned size);
};
// Finds a matching field and copies its value into the output buffer.

// From src/ThirdParty_Fesl/0x0041CD40_FUN_0041CD40.cpp
// FUNCTION: 0x0041CD40
int FeslObject::FUN_0041CD40(FeslObject* arg) {
    arg->FUN_00436B80((char*)this + 4);
    arg->FUN_00436AE0((char*)this + 8);
    return arg->unk4->result;
}

// From src/ThirdParty_Fesl/0x0041D460_FUN_0041D460.cpp
// FUNCTION: 0x0041D460
int __fastcall FUN_0041D460(void* self)
{
    if (*(int*)((char*)self + 0x20) == 0 && *(int*)((char*)self + 0x28) == 0)
        return 0;
    return 1;
}
