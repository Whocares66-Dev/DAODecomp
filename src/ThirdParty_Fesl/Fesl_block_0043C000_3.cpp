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

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant> AwardResults;
typedef AwardResults::Map ErrorMap;
typedef ErrorMap::base_type ErrorMapBase;
typedef ErrorMapBase::base_type ErrorTree;

template <> ErrorTree::rbtree(const allocator_type &);
template <> ErrorMap::fixed_map();
template <> int &ErrorMapBase::operator[](Fesl::AchievementGrant *const &);
template <> void ErrorTree::DoNukeSubtree(ErrorTree::node_type *);
template <> inline ErrorMap::fixed_map() : base_type(fixed_allocator_type(mBuffer))
{
}

template <> eastl::string &eastl::string::assign(const char *, const char *);

int FUN_0041E7B0(int type, int key, const char *text);
extern int(__cdecl *DAT_00BF1E04)(const Fesl::AchievementGroup *, const Fesl::AchievementGroup *);

typedef eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> FeslRecord;
typedef eastl::vector<FeslRecord> DefVector;
typedef eastl::generic_iterator<FeslRecord *, void> FeslIter;
template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> eastl::string &eastl::string::assign(const char *, const char *);
template <>
inline __declspec(noinline) FeslIter eastl::uninitialized_copy_impl(FeslIter first, FeslIter last, FeslIter dest,
                                                                    eastl::false_type)
{
    FeslIter cur(dest);
    for (; first != last; ++first, ++cur)
        ::new (static_cast<void *>(&*cur)) FeslRecord(*first);
    return cur;
}
template <> void DefVector::DoDestroyValues(DefVector::pointer, DefVector::pointer);
template <>
template <>
FeslRecord *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(FeslRecord *,
                                                                                                FeslRecord *,
                                                                                                FeslRecord *);

static __forceinline void CopyDefinition(Fesl::AchievementDefinitionEntry &dst,
                                         const Fesl::AchievementDefinitionEntry &rhs)
{
    *static_cast<Fesl::AttributedRecord *>(&dst) = rhs;
    strcpy(dst.key, rhs.key);
    dst.points = rhs.points;
    dst.awardIndex = rhs.awardIndex;
    dst.count = rhs.count;
    dst.date = rhs.date;
    dst.binary = rhs.binary;
}

// FUNCTION: 0x0043CC90 eastl::copy_backward_impl<0,std::random_access_iterator_tag>::do_copy
template <>
template <>
FeslRecord *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(FeslRecord *first,
                                                                                                FeslRecord *last,
                                                                                                FeslRecord *dest)
{
    while (last != first)
    {
        --last;
        --dest;
        dest->first = last->first;
        CopyDefinition(dest->second, last->second);
    }
    return dest;
}

// From src/ThirdParty_Fesl/0x0043C940_FUN_0043C940.cpp
// Reads achievement values and dispatches the resulting status.
// FUNCTION: 0x0043C940
void Fesl::AchievementManagerImpl::FUN_0043C940(TxnPacket *input, AchievementGrantList *handler)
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
            AchievementGrant *key = handler->Find(name);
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
        status = service->TranslateError(code);
        callbacks.Notify3((ListenerList::Callback3)Fesl::ListenerSlot(&AchievementManagerListener::OnClientError),
                          (int)handler, status, (int)&results);
    }
    else
    {
        unsigned code = input->GetStatus();
        if (code == 0x4a4d)
        {
            AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
            status = service->TranslateError(-711);
        }
        else
        {
            code = input->GetStatus();
            AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
            status = service->TranslateError(code);
        }
        callbacks.Notify3((ListenerList::Callback3)Fesl::ListenerSlot(&AchievementManagerListener::OnClientError),
                          (int)handler, status, (int)&results);
    }
    handler->~AchievementGrantList();
    Allocator::GetInstance()->vf08_Free(handler, 2);
}

// From src/ThirdParty_Fesl/0x0043CD40_FUN_0043CD40.cpp
// Compares two achievement groups through the configured comparator.
// FUNCTION: 0x0043CD40
bool FUN_0043CD40(Fesl::AchievementGroup a, Fesl::AchievementGroup b) throw()
{
    return DAT_00BF1E04(&a, &b) < 0;
}

// FUNCTION: 0x0043CE30 Fesl::AchievementGroup::`scalar deleting destructor'

const char *Fesl::AchievementGroup::GetName() const
{
    return name;
}

// From src/ThirdParty_Fesl/0x0043FEE0_FUN_0043FEE0.cpp
// Inserts a record at the requested position, growing the buffer when full.
// FUNCTION: 0x0043FEE0 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::DoInsertValue
template void DefVector::DoInsertValue(DefVector::iterator, const FeslRecord &);
