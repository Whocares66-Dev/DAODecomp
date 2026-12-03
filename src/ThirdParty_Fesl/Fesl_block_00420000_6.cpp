// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/MemberCallback.h"
#include "Fesl/PendingTransaction.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "Physics/IPhysicsTriggerReport.h" // verified class header (tools/adopt.py)
#include "Fesl/Allocator.h"

extern Fesl::Allocator *DAT_00C1D9E0;
// Allocates and clears an array with a trailing sentinel.

namespace DirtySDK
{
void TagFieldGetString(int field, char *out, int size, const char *name);
}

extern int sprintf(char *, const char *, ...);

namespace DirtySDK
{
void TagFieldGetString(int field, char *out, int size, const char *name);
}
extern const char DAT_00AE2AAC[];

void __cdecl operator delete(void *) throw();

namespace Physics
{
}

namespace DirtySDK
{
void TagFieldGetString(int, char *, int, const char *);
}

// Looks up a tag by key (optionally prefixed/suffixed) and copies its string
// value to out, or clears out.

__forceinline void Dispatch(Fesl::MemberCallback *callback, int value, int context)
{
    if (callback->dispatch)
        callback->dispatch(callback, value, context);
    else if (callback->storage.plain)
        callback->storage.plain(value, context);
}
// The callback descriptor at +0x20 and its context word at +0x3C.

// Splits a slash-prefixed path into three fixed-size components.

namespace DirtySDK
{
int TagFieldGetNumber(int value, int defaultValue);
}

struct Object48
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual bool f48();
};
struct ObjectGlobal
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual Object48 *f0c();
};
extern ObjectGlobal *DAT_00c1da08;
struct ObjectCallback
{
    virtual void f00();
    virtual void f04();
    virtual void f08(int, int *);
};
struct ObjectOwner
{
    char pad[0x33c0];
    ObjectCallback *unk33c0;
};
struct ObjectConnection
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual int f10(void *, int);
};
typedef struct
{
    char pad[0xdc];
    ObjectConnection *unkDC;
    ObjectOwner *unkE0;
    int unkE4;
    int unkE8;
    short unkEC;
    void FUN_00423460(short, int);
} FeslConnector;
// Stores connection details and reports the connection result.

// From src/ThirdParty_Fesl/0x00422640_FUN_00422640.cpp
// FUNCTION: 0x00422640
void Fesl::PendingTransaction::Invoke(TxnPacket *response)
{
    Dispatch(&callback, reinterpret_cast<int>(response), reinterpret_cast<int>(context));
}

// From src/ThirdParty_Fesl/0x00423460_FUN_00423460.cpp
// FUNCTION: 0x00423460
void FeslConnector::FUN_00423460(short a, int b)
{
    if (b)
    {
        unkE8 = b;
        unkEC = a;
        unkE0->unk33c0->f08(2, 0);
        *(bool *)&b = !DAT_00c1da08->f0c()->f48();
        int result = unkDC->f10(&unkE4, b);
        if (!result)
            return;
        b = result;
    }
    else
        b = -203;
    unkE0->unk33c0->f08(0, &b);
}
