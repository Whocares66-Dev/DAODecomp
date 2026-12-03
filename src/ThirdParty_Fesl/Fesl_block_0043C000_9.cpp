// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <new>
#include <stdio.h>
#include <string.h>

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

namespace Fesl
{
__forceinline FeslUnknown_00439950::~FeslUnknown_00439950()
{
}
__forceinline FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0()
{
}
} // namespace Fesl

struct FeslData
{
    void FUN_00437580(int, char *);
};
__int64 FUN_00420BC0(short *, unsigned int);

// From src/ThirdParty_Fesl/0x0043E780_FUN_0043E780.cpp
// Parses and verifies records separated by at signs.
// FUNCTION: 0x0043E780
int Fesl::AchievementManagerImpl::PrimarySlot14(char *data, int size)
{
    if (state == 3)
        return -105;
    PrimarySlot10();
    if (!data)
        return 0;
    int type;
    __int64 hash;
    sscanf(data, "%d;%I64d", &type, &hash);
    if (type == 3)
    {
        char *s = data + 0x80;
        if (FUN_00420BC0((short *)s, strlen(s)) != hash && type == 3)
            return -703;
        data[size - 1] = 0;
        char *p = strstr(s, "@");
        while (p)
        {
            *p = 0;
            int raw[30];
            Fesl::FeslUnknown_0043C3A0 *d = (Fesl::FeslUnknown_0043C3A0 *)raw;
            new (d) Fesl::FeslUnknown_0043C3A0();
            reinterpret_cast<FeslData *>(d)->FUN_00437580(type, s);
            FUN_0043D000(*d);
            s = p + 1;
            p = strstr(s, "@");
            d->Fesl::FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0();
        }
        return 0;
    }
    return -716;
}

// From src/ThirdParty_Fesl/0x0043F720_FUN_0043F720.cpp
// Advances to the next entry and schedules its completion callback.
// FUNCTION: 0x0043F720
void Fesl::FeslUnknown_004371B0::vf24()
{
    index = vf0C();
    AchievementManagerImpl *mgr = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    FeslUnknown_0043C330 *c = mgr->FindGroup(name);
    if (c)
    {
        if (index >= static_cast<int>(c->entries.size()) - 1)
        {
            TransactorImpl *p = reinterpret_cast<TransactorImpl *>(
                static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
            AchievementManagerImpl *l = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
            p->FUN_00438420(l->FUN_00437650(-0x2c8), this, &FeslUnknown_004371B0::FUN_0043E500, 0);
            return;
        }
        FeslUnknown_0043C3A0 *entry = c->FUN_00437BF0(index + 1);
        if (entry)
        {
            int buffer[64];
            TxnPacket fields(reinterpret_cast<unsigned char *>(buffer), 256);
            const char *value = entry->key;
            AchievementManagerImpl *lookup = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
            AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
            typedef void(__thiscall * Submit)(AchievementService *, TxnPacket *, const AchievementService::Owner *,
                                              const char **, unsigned, const AchievementService::Source *);
            Submit *submit = reinterpret_cast<Submit *>(*reinterpret_cast<void **>(service)) + 10;
            (*submit)(service, &fields, &owner, &value, 1,
                      reinterpret_cast<const AchievementService::Source *>(lookup->GetClient()));
            reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
                ->FUN_00438470(&fields, this, &FeslUnknown_004371B0::FUN_0043E500, 0, 10000);
            return;
        }
    }
    TransactorImpl *p =
        reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
    AchievementManagerImpl *l = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    int status = l->FUN_00437650(-0x2ca);
    void (FeslUnknown_004371B0::*method)(TxnPacket *, int) = &FeslUnknown_004371B0::FUN_0043E500;
    TransactorImpl::QueueStatus queue = reinterpret_cast<TransactorImpl::QueueStatus>(&ErrorQueue::FUN_00420FF0);
    (p->errors.*queue)(status, MemberCallback(FUN_00437B40, this, &method, sizeof(method)), 0);
}
