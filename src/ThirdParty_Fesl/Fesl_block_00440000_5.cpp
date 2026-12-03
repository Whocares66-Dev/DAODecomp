// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#pragma pointers_to_members(full_generality, multiple_inheritance)
#include "Fesl/AccountService.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/FeslUnknown_00442940.h"
#include "Fesl/FeslUnknown_00443450.h"
#include "Fesl/FeslUnknown_00443A90.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/algorithm.h>
#include <intrin.h>
#include <new>
#include <string.h>

typedef Fesl::GroupMap::base_type GroupVector;
typedef GroupVector::value_type GroupEntry;
typedef Fesl::GroupMap::mapped_type GroupValue;

template <>
template <>
GroupEntry *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(GroupEntry *, GroupEntry *,
                                                                                       GroupEntry *);

void __fastcall FUN_004407C0(GroupValue *);
void __fastcall FUN_00442970(Fesl::FeslUnknown_00420B10 *, int, const Fesl::FeslUnknown_00420B10 *);
ServiceHubImpl *FUN_0041E250();

// From src/ThirdParty_Fesl/0x00441010_FUN_00441010.cpp
// FUNCTION: 0x00441010
void __fastcall FUN_00441010(Fesl::AchievementManagerImpl *s)
{
    GroupVector::iterator p = s->groups.begin();
    GroupVector::iterator end = s->groups.end();
    for (; p != end; ++p)
        ((void(__thiscall *)(GroupValue *))FUN_004407C0)(&p->second);
    p = s->groups.begin();
    while (p != s->groups.end())
    {
        if (p->second.entries.size() == 0)
            p = static_cast<GroupVector &>(s->groups).erase(p);
        else
            ++p;
    }
}

// From src/ThirdParty_Fesl/0x00443B80_FUN_00443B80.cpp
// FUNCTION: 0x00443B80
void Fesl::UserManagerImpl::FUN_00443B80(TxnPacket *request, const int *values)
{
    int *out = static_cast<int *>(callbacks.FUN_00442CE0(-1, 0));
    void (UserManagerImpl::*method)(TxnPacket *, int) = &UserManagerImpl::FUN_004438B0;
    AccountService *service = static_cast<AccountService *>(FUN_0041E250()->GetService0());
    TransactorImpl *transactor = reinterpret_cast<TransactorImpl *>(service->vf00());
    transactor->FUN_004305B0(request, MemberCallback(this, method), 0, 10000);
    out[6] = request->GetUnk24();
    const int *p = values;
    out[0] = p[0];
    out[1] = p[1];
    out[2] = p[2];
    out[3] = p[3];
    out[4] = p[4];
    out[5] = p[5];
}

// From src/ThirdParty_Fesl/0x00443C30_FUN_00443C30.cpp
// FUNCTION: 0x00443C30
void Fesl::FeslUnknown_00443A90::SetValue(const void *input)
{
    FeslUnknown_00443450 *state = reinterpret_cast<FeslUnknown_00443450 *>(storage);
    new (state) FeslUnknown_00443450();
    if (input)
    {
        const FeslUnknown_00443450 *src = static_cast<const FeslUnknown_00443450 *>(input);
        ((void(__thiscall *)(FeslUnknown_00420B10 *, const FeslUnknown_00420B10 *))FUN_00442970)(&state->user,
                                                                                                 &src->user);
        state->keys = src->keys;
    }
}
