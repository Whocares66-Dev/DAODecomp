// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <string.h>
#include "Fesl/Allocator.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00428460.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00431E30.h"
#include "Fesl/FeslUnknown_004337B0.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00437540.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

// Defined before the pragma below: ConnectionListener callbacks keep the one-word form, while the
// handler callbacks after it use two words.
static __forceinline void NotifyAuthFailed(Fesl::FeslUnknown_00431AA0 *owner, int code)
{
    (owner->overrideListeners ? owner->overrideListeners : &owner->listeners)
        ->FUN_004380E0(&Fesl::ConnectionListener::OnAuthFailed, code, 0, 0);
}

#pragma pointers_to_members(full_generality, multiple_inheritance)

using namespace Fesl;

namespace Physics
{
class MemoryReadStream
{
  public:
    void vfunction8(const char *);
};
} // namespace Physics
struct FeslStorage
{
    char *begin;
    char *end;
    char *capacity;
    Physics::MemoryReadStream alloc;
    FeslStorage *FUN_0042A250(char *, char *);
};
struct List
{
    FeslStorage **first;
    FeslStorage **last;
    FeslStorage **end;
    Physics::MemoryReadStream alloc;
    void FUN_00434ED0(FeslStorage **, FeslStorage **);
};
void __fastcall FUN_00433890(List **);
extern char DAT_00C1DA14[];
extern char DAT_00C1DA15[];

// From src/ThirdParty_Fesl/0x00435480_FUN_00435480.cpp
// Builds and schedules a request, or reports a missing argument.
// FUNCTION: 0x00435480
void FeslUnknown_00431E30::vf3C(int value)
{
    if (value)
    {
        FeslUnknown_0041F960 request;
        if (data.textA4[0])
            static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])
                ->vf90(&request, 0, 0, data.textA4, reinterpret_cast<const char *>(value), 0);
        else
            static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])
                ->vf90(&request, data.text04, data.text84, 0, reinterpret_cast<const char *>(value), 0);
        void (FeslUnknown_00431E30::*method)(FeslUnknown_0041F960 *, int) = &FeslUnknown_00431E30::FUN_00434480;
        int zero = 0;
        FeslUnknown_00428460 *account =
            static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->GetService0());
        reinterpret_cast<TransactorImpl *>(account->vf00())->FUN_00433700(&request, this, method, zero, 10000);
    }
    else
    {
        NotifyAuthFailed(static_cast<FeslUnknown_00431AA0 *>(dispatcher), 0x15);
    }
}

// From src/ThirdParty_Fesl/0x004358F0_FUN_004358F0.cpp
// Initializes request fields, dispatches the request, and saves its handle.
// FUNCTION: 0x004358F0
void FeslUnknown_004337B0::vf48(int value)
{
    if (valueTransaction == 0)
    {
        int buffer[64];
        FeslUnknown_0041F960 request((unsigned char *)buffer, 0x100);
        static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])
            ->vf58(&request, reinterpret_cast<char *>(value));
        void (FeslUnknown_004337B0::*method)(FeslUnknown_0041F960 *, int) = &FeslUnknown_004337B0::FUN_00434A70;
        int zero = 0;
        FeslUnknown_00428460 *account =
            static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->GetService0());
        reinterpret_cast<TransactorImpl *>(account->vf00())->FUN_00433700(&request, this, method, zero, 10000);
        valueTransaction = request.GetUnk24();
    }
}

// From src/ThirdParty_Fesl/0x004361C0_FUN_004361C0.cpp
// Copies a string into a newly allocated entry and appends it to the list.
// FUNCTION: 0x004361C0
void __fastcall FUN_004361C0(List **self, int unused, FeslStorage *source)
{
    if (!*self)
    {
        FUN_00433890(self);
        if (!*self)
        {
            List *newList = (List *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
            *self = newList;
            if (newList)
            {
                newList->first = 0;
                newList->last = 0;
                newList->end = 0;
                newList->alloc.vfunction8("EASTL vector");
            }
        }
    }
    FeslStorage *entry = (FeslStorage *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
    FeslStorage *volatile copy = entry;
    if (entry)
    {
        entry->begin = 0;
        entry->end = 0;
        entry->capacity = 0;
        entry->alloc.vfunction8("EASTL basic_string");
        entry->begin = DAT_00C1DA14;
        entry->end = DAT_00C1DA14;
        entry->capacity = DAT_00C1DA15;
    }
    if (source != entry)
        entry->FUN_0042A250(source->begin, source->end);
    List *list = *self;
    if (list->last < list->end)
    {
        FeslStorage **p = list->last++;
        if (p)
            *p = entry;
    }
    else
    {
        list->FUN_00434ED0(list->last, (FeslStorage **)&copy);
    }
}

// From src/ThirdParty_Fesl/0x00436AA0_FUN_00436AA0.cpp
// Writes a 16-bit value to the stream.
// FUNCTION: 0x00436AA0
void FeslUnknown_00436AA0::FUN_00436AA0(unsigned short value)
{
    stream->Write(value, 2);
}

// From src/ThirdParty_Fesl/0x00437540_FUN_00437540.cpp
// FUNCTION: 0x00437540
void FeslUnknown_00437540::FUN_00437540(const char *source)
{
    if (source == 0)
    {
        name[0] = 0;
        return;
    }
    strncpy(name, source, sizeof(name));
}

// From src/ThirdParty_Fesl/0x00437A50_FUN_00437A50.cpp
// Copies the owner, the date and time, the count and both names.
// FUNCTION: 0x00437A50
FeslUnknown_00437A50::FeslUnknown_00437A50(const FeslUnknown_00437A50 &src)
    : owner(src.owner), date(src.date), unk1C(src.unk1C)
{
    memcpy(name, src.name, sizeof(name));
    memcpy(group, src.group, sizeof(group));
}
