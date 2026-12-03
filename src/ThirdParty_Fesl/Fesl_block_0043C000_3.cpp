// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/AchievementRecordReader.h"
#include "Fesl/ExceptionListReader.h"
#include "Fesl/ListenerList.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_004385C0.h"
#include "Fesl/AllocatorImpl.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "Stub.h"

typedef Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_00436F30> AwardResults;
typedef AwardResults::Map ErrorMap;
typedef ErrorMap::base_type ErrorMapBase;
typedef ErrorMapBase::base_type ErrorTree;

template <> ErrorTree::rbtree(const allocator_type &);
template <> ErrorMap::fixed_map();
template <> int &ErrorMapBase::operator[](Fesl::FeslUnknown_00436F30 *const &);
template <> void ErrorTree::DoNukeSubtree(ErrorTree::node_type *);
template <> inline ErrorMap::fixed_map() : base_type(fixed_allocator_type(mBuffer))
{
}

template <> eastl::string &eastl::string::assign(const char *, const char *);

int FUN_0041E7B0(int type, int key, const char *text);
extern int(__cdecl *DAT_00BF1E04)(void *, void *);

struct FeslCopyObject
{
    int pad0[15];
    char text[0x20];
    int flags, index, count;
    Fesl::FeslDateTime dateTime;
    unsigned char active;
    void CopyBase(const FeslCopyObject &);
    FeslCopyObject &operator=(const FeslCopyObject &rhs);
    __forceinline void CopyFrom(const FeslCopyObject &rhs)
    {
        CopyBase(rhs);
        strcpy(text, rhs.text);
        flags = rhs.flags;
        index = rhs.index;
        count = rhs.count;
        dateTime = rhs.dateTime;
        active = rhs.active;
    }
};
struct FeslRecord
{
    eastl::string storage;
    FeslCopyObject rest;
    FeslRecord(const FeslRecord &other); // 0x0043CB30
};
struct FeslIter
{
    FeslRecord *p;
    __forceinline FeslIter()
    {
    }
    __forceinline FeslIter(FeslRecord *x) : p(x)
    {
    }
    __forceinline FeslRecord *base() const
    {
        return p;
    }
};
struct FeslFalseType
{
    __forceinline FeslFalseType()
    {
    }
};
inline __declspec(noinline) FeslIter FUN_0043CB70(FeslIter first, FeslIter last, FeslIter dest, FeslFalseType)
{
    FeslIter cur = dest;
    for (; first.p != last.p; ++first.p, ++cur.p)
        ::new ((void *)cur.p) FeslRecord(*first.p);
    return cur;
}
static __forceinline FeslIter ucopy(FeslIter f, FeslIter l, FeslIter d)
{
    return FUN_0043CB70(f, l, d, FeslFalseType());
}
FeslRecord *FUN_0043CC90(FeslRecord *first, FeslRecord *last, FeslRecord *dest);
struct FeslVector
{
    FeslRecord *mpBegin;
    FeslRecord *mpEnd;
    FeslRecord *mpCapacity;
    Fesl::ContainerAllocator mAllocator;
    void FUN_0043B2C0(FeslRecord *first, FeslRecord *last);
    void FUN_0043FEE0(FeslIter position, const FeslRecord &value);
};

// FUNCTION: 0x0043CC90
FeslRecord *FUN_0043CC90(FeslRecord *first, FeslRecord *last, FeslRecord *dest)
{
    while (last != first)
    {
        --last;
        --dest;
        dest->storage = last->storage;
        dest->rest.CopyFrom(last->rest);
    }
    return dest;
}

// From src/ThirdParty_Fesl/0x0043C940_FUN_0043C940.cpp
// Reads achievement values and dispatches the resulting status.
// FUNCTION: 0x0043C940
void Fesl::AchievementManagerImpl::FUN_0043C940(TxnPacket *input, FeslUnknown_0043AED0 *handler)
{
    AwardResults results;
    int status;
    if (!input->HasError())
    {
        ExceptionListReader it;
        it.index = 0;
        struct
        {
            int data[8];
        } namebuf;
        char *name = (char *)&namebuf;
        name[0] = 0;
        int value = 0;
        it.owner = input;
        while (it.ReadNext(name, 32, &value))
        {
            FeslUnknown_00436F30 *key = handler->Find(name);
            int saved = value;
            results.errors[key] = saved;
            name[0] = 0;
            value = 0;
        }
        AchievementRecordReader iter(input);
        int achBuf[sizeof(AchievementRecord) / sizeof(int)];
        AchievementRecord &achievement = *reinterpret_cast<AchievementRecord *>(achBuf);
        new (&achievement) AchievementRecord();

        while (iter.ReadNextAchievement(&achievement))
            handler->Find(achievement.name)->count = achievement.count;
        FUN_0041E7B0(0x41434849, 0x45564e52, 0);
        unsigned code = input->GetStatus();
        AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        status = service->FUN_00437650(code);
        callbacks.FUN_004380E0((ListenerList::Callback3)Fesl::ListenerSlot(&AchievementManagerListener::OnClientError),
                               (int)handler, status, (int)&results);
    }
    else
    {
        unsigned code = input->GetStatus();
        if (code == 0x4a4d)
        {
            AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
            status = service->FUN_00437650(-711);
        }
        else
        {
            code = input->GetStatus();
            AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
            status = service->FUN_00437650(code);
        }
        callbacks.FUN_004380E0((ListenerList::Callback3)Fesl::ListenerSlot(&AchievementManagerListener::OnClientError),
                               (int)handler, status, (int)&results);
    }
    handler->~FeslUnknown_0043AED0();
    Allocator::GetInstance()->vf08_Free(handler, 2);
}

// From src/ThirdParty_Fesl/0x0043CD40_FUN_0043CD40.cpp
// Compares two achievement groups through the configured comparator.
// FUNCTION: 0x0043CD40
bool FUN_0043CD40(Fesl::FeslUnknown_00437050 a, Fesl::FeslUnknown_00437050 b) throw()
{
    return DAT_00BF1E04(&a, &b) < 0;
}

// FUNCTION: 0x0043CE30 Fesl::FeslUnknown_00437050::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x0043FEE0_FUN_0043FEE0.cpp
// Inserts a record at the requested position, growing the buffer when full.
// FUNCTION: 0x0043FEE0
void FeslVector::FUN_0043FEE0(FeslIter position, const FeslRecord &value)
{
    if (mpEnd != mpCapacity)
    {
        const FeslRecord *pValue = &value;
        FeslRecord *pPosition = position.base();
        if (pValue >= pPosition && pValue < mpEnd)
            ++pValue;
        ::new ((void *)mpEnd) FeslRecord(*(mpEnd - 1));
        FUN_0043CC90(pPosition, mpEnd - 1, mpEnd);
        pPosition->storage = pValue->storage;
        pPosition->rest = pValue->rest;
        ++mpEnd;
    }
    else
    {
        unsigned nPrevSize = unsigned(mpEnd - mpBegin);
        unsigned nNewSize = nPrevSize ? (2 * nPrevSize) : 1;
        FeslRecord *pNewData =
            nNewSize ? static_cast<FeslRecord *>(mAllocator.Allocate(nNewSize * sizeof(FeslRecord), 0)) : 0;
        FeslRecord *pNewEnd = ucopy(FeslIter(mpBegin), position, FeslIter(pNewData)).base();
        ::new ((void *)pNewEnd) FeslRecord(value);
        pNewEnd = ucopy(position, FeslIter(mpEnd), FeslIter(++pNewEnd)).base();
        FUN_0043B2C0(mpBegin, mpEnd);
        if (mpBegin)
            mAllocator.Free(mpBegin, (mpCapacity - mpBegin) * sizeof(FeslRecord));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}
