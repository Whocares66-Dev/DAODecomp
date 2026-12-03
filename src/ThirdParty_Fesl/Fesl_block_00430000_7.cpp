// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/Debug.h"
#include "ServiceHubImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/DebugImpl.h"
#include <stdlib.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DefaultConnectionManager.h"
#include "Fesl/ConnectionState10.h"
#include "Fesl/StateMachine.h"
#include "Fesl/TextList.h"
#include <new>
struct FeslObject;
struct FeslResult;
struct FeslResultVtable
{
    void *pad;
    int(__thiscall *get)(FeslResult *);
};
struct FeslResult
{
    FeslResultVtable *vtable;
};
struct FeslObjectVtable
{
    void *pad[4];
    FeslResult *(__thiscall *get)(FeslObject *);
};
struct FeslObject
{
    FeslObjectVtable *vtable;
};
extern bool DAT_00C1D9FC, DAT_00C1D9FD;
void *__cdecl FUN_0041CDD0(unsigned, const char *, int);
void __cdecl FUN_0041CDE0(void *, int);

void FUN_00427E20();
ServiceHubImpl *FUN_00430B10();

struct FeslData
{
    int a, b, c, d;
    bool e;
};

// From src/ThirdParty_Fesl/0x004310B0_FUN_004310B0.cpp
// Initializes Fesl services and checks the supplied object's configuration.
// FUNCTION: 0x004310B0
int FUN_004310B0(FeslObject *p)
{
    int status;
    if (!p || p != reinterpret_cast<FeslObject *>(DAT_00C1DA08))
        status = -114;
    else
    {
        if (!DAT_00C1D9E0)
        {
            void *mem = malloc(sizeof(Fesl::AllocatorImpl));
            DAT_00C1D9E0 = mem ? ::new (mem) Fesl::AllocatorImpl(FUN_0041CDD0, FUN_0041CDE0) : 0;
            DAT_00C1D9FC = 1;
        }
        if (!DAT_00C1D9E8)
        {
            Fesl::Debug::Init();
            DAT_00C1D9FD = 1;
        }
        FUN_00430B10();
        FeslResult *result = p->vtable->get(p);
        ServiceHubImpl *x = DAT_00C1D9E4;
        status = Fesl::DefaultConnectionManager::FUN_00435AA0(x, result->vtable->get(result));
        if (status)
        {
            FUN_00427E20();
            status = -115;
        }
    }
    return status;
}

// From src/ThirdParty_Fesl/0x00432B00_FUN_00432B00.cpp
// Dispatches a callback with the current value when enabled.
// FUNCTION: 0x00432B00
void Fesl::ConnectionState10::vf50()
{
    if (record.optInFlag)
    {
        FeslData data = {0, 0, 0, record.countryFlags, true};
        dispatcher->EnterState(0x12, reinterpret_cast<int>(&data));
    }
    else
    {
        dispatcher->EnterState(7, 0);
    }
}

// From src/ThirdParty_Fesl/0x00433890_FUN_00433890.cpp
// Releases each entry, its backing storage, and the containing list.
// FUNCTION: 0x00433890
void Fesl::TextStore::Clear()
{
    if (strings)
    {
        Strings::iterator end = strings->end();
        for (Strings::iterator p = strings->begin(); p != end; ++p)
        {
            (*p)->~basic_string();
            Fesl::Allocator::GetInstance()->vf08_Free(*p, 0);
        }
        strings->~Strings();
        Fesl::Allocator::GetInstance()->vf08_Free(strings, 0);
        strings = 0;
    }
}
