// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Physics/IPhysicsTriggerReport.h" // verified class header (tools/adopt.py)
#include "Physics/ISimulatable.h"          // verified class header (tools/adopt.py)
#include <windows.h>
#include <string.h>
#include "Fesl/AllocatorImpl.h"
// The SDK's winnt.h and VC8's intrin.h (through the listener lists) declare these two differently.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include "Fesl/ConnectionManagerImpl.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

void operator delete(void *) throw();
typedef void(__thiscall *Callback)(void *, int, int *);
typedef void(__thiscall *Release)(void *);

void __cdecl operator delete(void *) throw();

namespace Physics
{
}

extern "C" int __cdecl printf(const char *, ...);
struct FeslBuffer
{
    char pad[0x414];
    int error;
};
class FeslBufferOwner
{
  public:
    int unk0;
    FeslBuffer *unk4;
    void FUN_00436AE0(unsigned short *);
    void FUN_00436DE0(char *, int);
};
typedef int(__thiscall *Size)(void *);
typedef void(__thiscall *Insert)(void *, char *, char *);
// Reads pairs of strings and inserts them into the object.

struct FeslInterface
{
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual unsigned int unk24();
};

struct FeslObject
{
    int unk0;
    FeslInterface *unk4;
    unsigned int FUN_0041E2B0();
};

// Returns the wrapped object's virtual result, or zero when absent.

namespace DirtySDK
{
void TelemApiUpdate(int value);
}

namespace DirtySDK
{
void __cdecl TelemApiControl(void *, int, int, int);
}

namespace DirtySDK
{
int TelemApiStatus(int id, unsigned tag, int a, int b);
void TelemApiEvent(int id, int a, int b, int c);
} // namespace DirtySDK

namespace DirtySDK
{
void TelemApiControl(int a, unsigned int b, int c, int d);
}

// Performs a telemetry API control and sets the object's state to 2.

struct Interface
{
    virtual void unused();
    virtual void send(int, int, const void *);
};
extern char *__fastcall FUN_00431850(void *);
// Sends connection and local hardware data through the interface.

// Identifies the Windows release using version and system metrics.

extern struct
{
    char pad0[0xd4];
    struct
    {
        struct
        {
            void *unk00;
            int(__thiscall *unk04)(void *, int, int, int);
        } *vtable;
    } *unkD4;
} *DAT_00C1D9E4;

template <class T> __forceinline int Forward(T *p, int a, int b, int c)
{
    if (p)
        return p->vtable->unk04(p, a, b, c);
    return -1;
}

// Forwards three arguments to the interface at offset 0xd4 when present.

// From src/ThirdParty_Fesl/0x0041D080_FUN_0041D080.cpp
// FUNCTION: 0x0041D080
int __fastcall FUN_0041D080(void *self, void *, FeslBufferOwner *in)
{
    unsigned short count = 0;
    in->FUN_00436AE0(&count);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    Fesl::AllocatorImpl *allocator = DAT_00C1D9E0;
    char *key = (char *)allocator->vf07_Allocate(((Size)(*(void ***)self)[6])(self), 2);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    allocator = DAT_00C1D9E0;
    char *value = (char *)allocator->vf07_Allocate(((Size)(*(void ***)self)[7])(self), 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        in->FUN_00436DE0(key, ((Size)(*(void ***)self)[6])(self));
        in->FUN_00436DE0(value, ((Size)(*(void ***)self)[7])(self));
        ((Insert)(*(void ***)self)[9])(self, key, value);
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(key, 2);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(value, 2);
    return in->unk4->error;
}

// From src/ThirdParty_Fesl/0x0041E2B0_FUN_0041E2B0.cpp
// FUNCTION: 0x0041E2B0
unsigned int FeslObject::FUN_0041E2B0()
{
    if (unk4 != 0)
        return unk4->unk24();
    return 0;
}

// From src/ThirdParty_Fesl/0x0041E430_FUN_0041E430.cpp
// FUNCTION: 0x0041E430
void __fastcall FUN_0041E430(char *self)
{
    int result = -205;
    if (*(char **)(self + 0xe0))
    {
        void *p = *(void **)(*(char **)(self + 0xe0) + 0x33c0);
        (*(Callback **)p)[2](p, 0, &result);
        p = *(void **)(self + 0xdc);
        (*(Release **)p)[5](p);
    }
    if (*(char **)(self + 0xf4))
    {
        void *p = *(void **)(*(char **)(self + 0xf4) + 0x33c0);
        (*(Callback **)p)[2](p, 0, &result);
        p = *(void **)(self + 0xf0);
        (*(Release **)p)[5](p);
    }
}

