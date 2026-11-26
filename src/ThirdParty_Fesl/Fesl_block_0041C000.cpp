#include "Physics/IPhysicsTriggerReport.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include <stddef.h>
#include <intrin.h>
#include <stdlib.h>
#include <stdio.h>

void operator delete(void*);
extern const char* DAT_00BF1084;
extern char DAT_00ADFF52;
typedef void (__cdecl *Callback)(int, int);
extern "C" void* __cdecl malloc(size_t size);

void __cdecl operator delete(void*);

namespace Physics {

}

struct FUN_0041CCF0 {
    int unk0;
    int unk4;
    FUN_0041CCF0(int value);
};

// Initializes the two fields from an argument and zero.

struct FeslInterface { virtual void unk00(); virtual void unk04(__int64, int); };
struct FeslObject { int unk00; FeslInterface* unk04; unsigned short unk08; int FUN_0041CD10(class FeslHolder*); void FUN_00436AA0(unsigned short); };
struct FeslStream { virtual int vfn0(); virtual int Read(void*, int, int); int pad[0x104]; int unk414; };
struct FeslHolder { int unk0; FeslStream* stream; int FUN_00436AC0(void*); };
// Copies the holder's buffer and 16-bit value, then returns its stream state.

extern struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18();
    virtual void* Alloc(unsigned, int);
} *DAT_00C1D9E0;
struct FESL { static void* Alloc(unsigned); };

namespace ECMemory {
    void __cdecl Free(void* p);
}

namespace Fesl {
class FeslDate {
public:
    virtual ~FeslDate() {}
    FeslDate* DeletingDestructor(unsigned char flags);
};
}

// From src/ThirdParty_Fesl/0x0041CAD0_FUN_0041CAD0.cpp
// FUNCTION: 0x0041CAD0
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041CB50_FUN_0041CB50.cpp
// FUNCTION: 0x0041CB50
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041CC90_FUN_0041CC90.cpp
// FUNCTION: 0x0041CC90
unsigned char* __fastcall FUN_0041CC90(unsigned char* p) {
    *(unsigned int*)(p + 0x50) = 0;
    *(unsigned int*)(p + 0x54) = 0;
    *p = 0;
    p[0x40] = 0;
    *(unsigned int*)(p + 0x60) = 0;
    *(unsigned int*)(p + 0x64) = 0;
    *(unsigned int*)(p + 0x58) = 0;
    *(unsigned int*)(p + 0x5c) = 0;
    return p;
}

// From src/ThirdParty_Fesl/0x0041CCB0_FUN_0041CCB0.cpp
// FUNCTION: 0x0041CCB0
char* __fastcall FUN_0041CCB0(char* dst)
{
    if (!DAT_00BF1084)
        *dst = 0;
    else
        strncpy(dst, DAT_00BF1084, 32);
    *(int*)(dst + 0x20) = 0;
    *(int*)(dst + 0x24) = 0;
    return dst;
}

// From src/ThirdParty_Fesl/0x0041CCF0_FUN_0041CCF0.cpp
// FUNCTION: 0x0041CCF0
FUN_0041CCF0::FUN_0041CCF0(int value) : unk0(value), unk4(0) {}

// From src/ThirdParty_Fesl/0x0041CD10_FUN_0041CD10.cpp
// FUNCTION: 0x0041CD10
int FeslObject::FUN_0041CD10(FeslHolder* holder) {
    holder->FUN_00436AC0((void*)unk04);
    ((FeslObject*)holder)->FUN_00436AA0(unk08);
    return holder->stream->unk414;
}

// From src/ThirdParty_Fesl/0x0041CD80_FUN_0041CD80.cpp
// FUNCTION: 0x0041CD80
int __fastcall FUN_0041CD80(void **self, int, int arg1, int arg2)
{
    typedef int (__cdecl *Callback)(int, const void*, int);
    Callback callback = (Callback)self[1];
    if (!callback) return 0;
    return callback(arg1, &DAT_00ADFF52, arg2);
}

// From src/ThirdParty_Fesl/0x0041CDB0_FUN_0041CDB0.cpp
// FUNCTION: 0x0041CDB0
void __fastcall FUN_0041CDB0(Callback* self, void*, int a, int b)
{
    if (self[2] && a)
        self[2](a, b);
}

// From src/ThirdParty_Fesl/0x0041CDD0_FUN_0041CDD0.cpp
// FUNCTION: 0x0041CDD0
void __cdecl FUN_0041CDD0(size_t size)
{
    malloc(size);
    _ReadWriteBarrier();
}

// From src/ThirdParty_Fesl/0x0041CDE0_FUN_0041CDE0.cpp
// FUNCTION: 0x0041CDE0
void FUN_0041CDE0(void* p, void* unused)
{
    free(p);
}

// From src/ThirdParty_Fesl/0x0041CDF0_FESL_Alloc.cpp
// FUNCTION: 0x0041CDF0
void* FESL::Alloc(unsigned size)
{
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0) return DAT_00C1D9E0->Alloc(size, 0);
    void* result = malloc(size);
    _ReadWriteBarrier();
    return result;
}

// From src/ThirdParty_Fesl/0x0041CF00_FUN_0041CF00.cpp
// FUNCTION: 0x0041CF00
Fesl::FeslDate* Fesl::FeslDate::DeletingDestructor(unsigned char flags) {
    this->FeslDate::~FeslDate();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}
