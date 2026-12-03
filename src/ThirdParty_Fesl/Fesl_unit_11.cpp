// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DEASTL_USER_DEFINED_ALLOCATOR
#include "ECFileAccess/ImageTextInfo.h"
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

extern template void TransactorImpl::QueueMemberError<Fesl::FeslUnknown_004371B0>(
    int, Fesl::FeslUnknown_004371B0 *, void (Fesl::FeslUnknown_004371B0::*)(Fesl::TxnPacket *, int), unsigned);
extern template void TransactorImpl::SendToMember<Fesl::FeslUnknown_004371B0>(
    Fesl::TxnPacket *, Fesl::FeslUnknown_004371B0 *, void (Fesl::FeslUnknown_004371B0::*)(Fesl::TxnPacket *, int),
    void *, unsigned);

struct NoThrowPlacement
{
};
inline void *operator new(size_t, void *p, NoThrowPlacement) throw()
{
    return p;
}

typedef void(__thiscall *ServiceCall)(Fesl::AchievementService *, Fesl::TxnPacket *,
                                      const Fesl::AchievementService::Owner *, const char **, unsigned,
                                      const Fesl::AchievementService::Source *);

static __forceinline int TranslateError(int code)
{
    Fesl::AchievementManagerImpl *lookup = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    return lookup->TranslateError(code);
}

static __forceinline void QueueAwardFailure(Fesl::FeslUnknown_004371B0 *self, int code)
{
    TransactorImpl *p = reinterpret_cast<TransactorImpl *>(
        static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
    p->QueueMemberError(TranslateError(code), self, &Fesl::FeslUnknown_004371B0::FUN_0043E640, 0);
}

template <class T> static __forceinline bool SendAwardEntry(Fesl::FeslUnknown_004371B0 *self, T *item)
{
    if (!item)
        return false;
    int buffer[64];
    int fieldsRaw[sizeof(Fesl::TxnPacket) / sizeof(int)];
    new (fieldsRaw, NoThrowPlacement()) Fesl::TxnPacket((unsigned char *)buffer, 256);
    const char *value = item->key;
    Fesl::AchievementManagerImpl *lookup = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    Fesl::AchievementService *service = static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1());
    // Preserve the slot address across GetClient(), then read the function.
    ServiceCall &operation = (*reinterpret_cast<ServiceCall **>(service))[11];
    operation(service, reinterpret_cast<Fesl::TxnPacket *>(fieldsRaw), &self->owner, &value, 1,
              reinterpret_cast<const Fesl::AchievementService::Source *>(lookup->GetClient()));
    reinterpret_cast<TransactorImpl *>(static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
        ->SendToMember(reinterpret_cast<Fesl::TxnPacket *>(fieldsRaw), self, &Fesl::FeslUnknown_004371B0::FUN_0043E640,
                       0, 10000);
    reinterpret_cast<Fesl::TxnPacket *>(fieldsRaw)->~TxnPacket();
    return true;
}

// Starts the operation and reports lookup or initialization failures.
// From src/ThirdParty_Fesl/0x0043F8F0_FUN_0043F8F0.cpp
// FUNCTION: 0x0043F8F0
void Fesl::FeslUnknown_004371B0::vf28()
{
    int result = vf0C();
    index = result;
    if (!result)
    {
        TransactorImpl *p =
            reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
        int status = TranslateError(-713);
        void (FeslUnknown_004371B0::*method)(TxnPacket *, int) = &FeslUnknown_004371B0::FUN_0043E640;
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

namespace Online
{
class __declspec(novtable) FeslU11DatedRecord : public Fesl::FeslDateTime
{
  public:
    ECBase::ECString first;
    ECBase::ECString second;
    int pad44[3];
    ECFileAccess::ImageTextInfo image;
    ~FeslU11DatedRecord();
};
// Destroys the record's image and strings, then its date base.
// From src/ThirdParty_Fesl/0x00486B10_FUN_00486B10.cpp
// FUNCTION: 0x00486B10
FeslU11DatedRecord::~FeslU11DatedRecord()
{
}
} // namespace Online
