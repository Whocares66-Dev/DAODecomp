// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>

extern template void TransactorImpl::QueueMemberError<Fesl::AchievementAward>(
    int, Fesl::AchievementAward *, void (Fesl::AchievementAward::*)(Fesl::TxnPacket *, int), unsigned);
extern template void TransactorImpl::SendToMember<Fesl::AchievementAward>(
    Fesl::TxnPacket *, Fesl::AchievementAward *, void (Fesl::AchievementAward::*)(Fesl::TxnPacket *, int), void *,
    unsigned);

typedef void(__thiscall *ServiceCall)(Fesl::AchievementService *, Fesl::TxnPacket *,
                                      const Fesl::AchievementService::Owner *, const char **, unsigned,
                                      const Fesl::AchievementService::Source *);

static __forceinline int TranslateError(int code)
{
    Fesl::AchievementManagerImpl *lookup = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    return lookup->TranslateError(code);
}

static __forceinline void QueueAwardFailure(Fesl::AchievementAward *self, int code)
{
    TransactorImpl *p = static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
    p->QueueMemberError(TranslateError(code), self, &Fesl::AchievementAward::FUN_0043E640, 0);
}

template <class T> static __forceinline bool SendAwardEntry(Fesl::AchievementAward *self, T *item)
{
    if (!item)
        return false;
    char buffer[256];
    Fesl::TxnPacket fields(buffer, 256);
    const char *value = item->key;
    Fesl::AchievementManagerImpl *lookup = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    Fesl::AchievementService *service = static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1());
    // Preserve the slot address across GetClient(), then read the function.
    ServiceCall &operation = (*reinterpret_cast<ServiceCall **>(service))[11];
    operation(service, &fields, &self->owner, &value, 1, lookup->GetClient());
    static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1())
        ->vf00()
        ->SendToMember(&fields, self, &Fesl::AchievementAward::FUN_0043E640, 0, 10000);
    return true;
}

// Starts the operation and reports lookup or initialization failures.
// From src/ThirdParty_Fesl/0x0043F8F0_FUN_0043F8F0.cpp
// FUNCTION: 0x0043F8F0
void Fesl::AchievementAward::vf28()
{
    int result = vf0C();
    index = result;
    if (!result)
    {
        TransactorImpl *p = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
        int status = TranslateError(-713);
        void (AchievementAward::*method)(TxnPacket *, int) = &AchievementAward::FUN_0043E640;
        TransactorImpl::QueueStatus queue = reinterpret_cast<TransactorImpl::QueueStatus>(&ErrorQueue::FUN_00420FF0);
        (p->errors.*queue)(status, MemberCallback(FUN_00437B40, this, &method, sizeof(method)), 0);
        return;
    }
    if (result == -1)
    {
        QueueAwardFailure(this, -717);
        return;
    }
    AchievementManagerImpl *lookup0 = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    GroupMap::mapped_type *container = lookup0->FindGroup(name);
    if (container && SendAwardEntry(this, container->GetEntryByIndex(index)))
        return;
    QueueAwardFailure(this, -715);
}
