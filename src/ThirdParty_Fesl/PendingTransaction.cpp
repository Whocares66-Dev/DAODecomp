// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Physics/IPhysicsTriggerReport.h" // verified class header (tools/adopt.py)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/PendingTransaction.h"

void __cdecl operator delete(void *) throw();

// Copies two fields into the supplied Fesl object and returns its result state.

extern Fesl::AllocatorImpl *DAT_00C1D9E0;

// The connection state words tested by 0x0041D460.

// Initializes the two 32-byte strings and counts the entries by enumeration.

namespace DirtySDK
{
char *TagFieldSplit(char *, char *, int);

}

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/FeslUnknown_00431180.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/CoreServicesRegistration.h"
// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/MemberCallback.h"

namespace DirtySDK
{
void TagFieldGetString(int field, char *out, int size, const char *name);

}

extern int sprintf(char *, const char *, ...);

extern const char DAT_00AE2AAC[];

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

#include "Fesl/DebugImpl.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/SystemService.h"

// From src/ThirdParty_Fesl/0x0041D460_FUN_0041D460.cpp
// FUNCTION: 0x0041D460
bool Fesl::PendingTransaction::HasCallback() const
{
    return callback.dispatch != 0 || callback.storage.words[0] != 0 ? 1 : 0;
}

// From src/ThirdParty_Fesl/0x0041D480_FUN_0041D480.cpp
// FUNCTION: 0x0041D480
bool Fesl::PendingTransaction::HasStatusCallback() const
{
    return statusCallback.dispatch != 0 || statusCallback.storage.words[0] != 0;
}

// From src/ThirdParty_Fesl/0x00422640_FUN_00422640.cpp
// FUNCTION: 0x00422640
void Fesl::PendingTransaction::Invoke(TxnPacket *response)
{
    Dispatch(&callback, reinterpret_cast<int>(response), reinterpret_cast<int>(context));
}

// FUNCTION: 0x00426F60
Fesl::PendingTransaction::~PendingTransaction()
{
    Reset();
}
