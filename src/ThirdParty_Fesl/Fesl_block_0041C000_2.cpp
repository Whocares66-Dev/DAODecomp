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

// From src/ThirdParty_Fesl/0x0041CB30_FUN_0041CB30.cpp
// FUNCTION: 0x0041CB30
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041CD40_FUN_0041CD40.cpp
// FUNCTION: 0x0041CD40
int FeslObject::FUN_0041CD40(FeslObject* arg) {
    arg->FUN_00436B80((char*)this + 4);
    arg->FUN_00436AE0((char*)this + 8);
    return arg->unk4->result;
}

// From src/ThirdParty_Fesl/0x0041CE30_FESL_Free.cpp
// FUNCTION: 0x0041CE30
void FESL::Free(void* p, unsigned tag, unsigned value)
{
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0) DAT_00C1D9E0->Free(p, 0);
    else free(p);
}

// From src/ThirdParty_Fesl/0x0041D1D0_FUN_0041D1D0.cpp
// FUNCTION: 0x0041D1D0
int __stdcall FUN_0041D1D0(int, int)
{
    return -901;
}

// From src/ThirdParty_Fesl/0x0041D1E0_FUN_0041D1E0.cpp
// FUNCTION: 0x0041D1E0
int __stdcall FUN_0041D1E0(int a, int b, int c)
{
    return -901;
}

// From src/ThirdParty_Fesl/0x0041D1F0_FUN_0041D1F0.cpp
// FUNCTION: 0x0041D1F0
int __stdcall FUN_0041D1F0(int)
{
    return -901;
}

// From src/ThirdParty_Fesl/0x0041D200_FUN_0041D200.cpp
// FUNCTION: 0x0041D200
void FeslEnum::Init(int a, const char* s1, const char* s2)
{
    int id;
    int buf[0x20];
    unk48 = a;
    char* d = text;
    if (s1 == 0) *d = 0; else strncpy(d, s1, 0x20);
    d = name;
    if (s2 == 0) *d = 0; else strncpy(d, s2, 0x20);
    count = 0;
    id = First();
    while (Next(&id, (char*)buf, 0x80))
        count++;
}

// From src/ThirdParty_Fesl/0x0041D2C0_FUN_0041D2C0.cpp
// FUNCTION: 0x0041D2C0
bool FeslFilter::FUN_0041D2C0(char** input, char* output, unsigned size) {
    int storage[64];
    char* buffer = (char*)storage;
    bool result = false;
    unsigned len = strlen(unk28);
    *input = DirtySDK::TagFieldSplit(*input, buffer, 256);

    while (*input) {
        char* end = 0;
        if (!len || strstr(buffer, unk28) == buffer) {
            if (*unk8) {
                end = strstr(buffer + strlen(unk28), unk8);
                if (!end) goto next;
            }
            char* start = buffer + len;
            unsigned count; if (!*unk8) count = strlen(start); else count = end - start;
            if (count > 0) {
                result = true;
                memset((char* volatile&)output, 0, size);
                if (!start) *((char* volatile&)output) = 0;
                else {
                    if (size < count) count = size;
                    strncpy((char* volatile&)output, start, count);
                }
                break;
            }
        }
    next:
        *input = DirtySDK::TagFieldSplit(*input, buffer, 256);
    }
    return result;
}

// From src/ThirdParty_Fesl/0x0041D460_FUN_0041D460.cpp
// FUNCTION: 0x0041D460
int __fastcall FUN_0041D460(void* self)
{
    if (*(int*)((char*)self + 0x20) == 0 && *(int*)((char*)self + 0x28) == 0)
        return 0;
    return 1;
}

// From src/ThirdParty_Fesl/0x0041D4A0_FUN_0041D4A0.cpp
// FUNCTION: 0x0041D4A0
bool __fastcall FUN_0041D4A0(int year) {
    if (((year % 4) == 0 && (year % 100) != 0) || ((year % 400) == 0)) {
        return true;
    }
    return false;
}
