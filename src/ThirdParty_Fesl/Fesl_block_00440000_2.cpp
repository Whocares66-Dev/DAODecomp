// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#pragma pointers_to_members(full_generality, multiple_inheritance)
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <string.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TxnPacket.h"
#include <EASTL/algorithm.h>

typedef Fesl::GroupMap::value_type GroupPair;
typedef Fesl::GroupMap::iterator GroupIterator;
typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry> EntryMap;
typedef EntryMap::value_type EntryPair;
typedef EntryMap::iterator EntryIterator;

template <> void eastl::ListBase<Fesl::FeslUnknown_004371B0, eastl::allocator>::DoClear();
template <> eastl::string &eastl::string::assign(const char *, const char *);
template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <>
GroupIterator eastl::lower_bound(GroupIterator, GroupIterator, const eastl::string &, Fesl::GroupMap::value_compare);
template <> GroupIterator Fesl::GroupMap::base_type::insert(GroupIterator, const GroupPair &);
template <>
EntryIterator eastl::lower_bound(EntryIterator, EntryIterator, const eastl::string &, EntryMap::value_compare);
template <> EntryIterator EntryMap::base_type::insert(EntryIterator, const EntryPair &);
template <> EntryMap::base_type &EntryMap::base_type::operator=(const EntryMap::base_type &);

// From src/ThirdParty_Fesl/0x00440430_FUN_00440430.cpp
// FUNCTION: 0x00440430
void Fesl::AchievementManagerImpl::PrimarySlot50()
{
    ownedAwards.values.clear();
}

// From src/ThirdParty_Fesl/0x00440600_FUN_00440600.cpp
// FUNCTION: 0x00440600
void Fesl::AchievementManagerImpl::FUN_00440600(const char ***out, int *count)
{
    RebuildGroupList();
    FUN_0043B6F0();
    *count = static_cast<int>(groups.size());
    const char **result =
        static_cast<const char **>(Allocator::GetInstance()->vf07_Allocate(*count * sizeof(const char *), 2));
    int i = 0;
    for (; i < static_cast<int>(groupList.Count()); ++i)
        result[i] = groupList.At(i)->GetName();
    int j = 0;
    for (; j < static_cast<int>(awards.Count()); ++j)
        result[i + j] = awards.At(j)->GetName();
    *out = result;
}

// From src/ThirdParty_Fesl/0x004408B0_FUN_004408B0.cpp
// FUNCTION: 0x004408B0 eastl::vector_map<eastl::basic_string<char>, Fesl::AchievementGroupEntry>::insert
template <> eastl::pair<GroupIterator, bool> Fesl::GroupMap::insert(const GroupPair &value)
{
    const GroupIterator last = mpEnd;
    const GroupIterator it = eastl::lower_bound(mpBegin, last, value.first, mValueCompare);
    if (it != last && !mValueCompare(value.first, *it))
        return eastl::pair<GroupIterator, bool>(it, false);
    return eastl::pair<GroupIterator, bool>(base_type::insert(it, value), true);
}

template <> eastl::pair<EntryIterator, bool> EntryMap::insert(const EntryPair &value)
{
    const EntryIterator last = mpEnd;
    const EntryIterator it = eastl::lower_bound(mpBegin, last, value.first, mValueCompare);
    if (it != last && !mValueCompare(value.first, *it))
        return eastl::pair<EntryIterator, bool>(it, false);
    return eastl::pair<EntryIterator, bool>(base_type::insert(it, value), true);
}

// From src/ThirdParty_Fesl/0x00440A60_FUN_00440A60.cpp
// FUNCTION: 0x00440A60 eastl::copy_impl<0,std::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *,eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *>
template <>
template <>
GroupPair *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(GroupPair *src, GroupPair *srcEnd,
                                                                                      GroupPair *dst)
{
    if (src != srcEnd)
    {
        int *d = &dst->second.indexed;
        int *s = &src->second.indexed;
        do
        {
            if (src != dst)
                dst->first.assign(src->first.begin(), reinterpret_cast<const char *>(s[-0x12]));
            *reinterpret_cast<Fesl::AttributedRecord *>(d - 15) =
                *reinterpret_cast<const Fesl::AttributedRecord *>(s - 15);
            *d = *s;
            *reinterpret_cast<EntryMap::base_type *>(d + 1) = *reinterpret_cast<const EntryMap::base_type *>(s + 1);
            *reinterpret_cast<char *>(d + 5) = *reinterpret_cast<const char *>(s + 5);
            ++dst;
            ++src;
            d += 25;
            s += 25;
        } while (src != srcEnd);
    }
    return dst;
}

// From src/ThirdParty_Fesl/0x00441FE0_FUN_00441FE0.cpp
// FUNCTION: 0x00441FE0
void Fesl::AchievementManagerImpl::FUN_00441FE0()
{
    int buffer[32];
    TxnPacket fields(reinterpret_cast<unsigned char *>(buffer), 128);
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->GetAchievementGroupDefinitions(&fields, 0, 0, 0);
    void (AchievementManagerImpl::*m)(TxnPacket *, int) = &AchievementManagerImpl::FUN_00441B90;
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    TransactorImpl *req = reinterpret_cast<TransactorImpl *>(service->vf00());
    req->SendWithCallback(&fields, MemberCallback(this, m), 0, 10000);
}
