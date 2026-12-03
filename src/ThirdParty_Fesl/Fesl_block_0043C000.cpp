// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00439950.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/FeslUnknown_00440040.h"
#include "Fesl/ListenerList.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/list.h>
#include <EASTL/memory.h>
#include <EASTL/sort.h>
#include <new>
#include <string.h>

typedef eastl::list<Fesl::FeslUnknown_00436F30> AwardList;
typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
typedef Fesl::GroupMap::base_type GroupVector;
typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::base_type Definitions;
typedef Definitions::value_type Def;
typedef eastl::generic_iterator<Def *, void> DefIterator;

template <> void eastl::ListBase<Fesl::FeslUnknown_00436F30, eastl::allocator>::DoClear();
template <> AwardList::iterator AwardList::erase(AwardList::iterator, AwardList::iterator);
template <>
template <>
void AwardList::DoInsert<AwardList::const_iterator>(eastl::ListNodeBase *, AwardList::const_iterator,
                                                    AwardList::const_iterator, eastl::false_type);

template <> void AttributeVector::reserve(AttributeVector::size_type);
template <>
template <>
void AttributeVector::DoAssignFromIterator<const AttributeVector::value_type *>(
    const AttributeVector::value_type *, const AttributeVector::value_type *, EASTL_ITC_NS::random_access_iterator_tag);

template <> DefIterator eastl::uninitialized_copy_impl(DefIterator, DefIterator, DefIterator, eastl::false_type);

extern template void Fesl::ListenerList::Notify1<Fesl::AchievementManagerListener>(
    void (Fesl::AchievementManagerListener::*)(int), int);

struct FeslCopyObject
{
    int pad0[15];
    char text[0x20];
    int valueA, valueB, valueC;
    Fesl::FeslDateTime dateTime;
    unsigned char enabled;
    void FUN_0043C190(const FeslCopyObject &);
    FeslCopyObject &FUN_0043C430(const FeslCopyObject &);
};

struct FeslHandler : Fesl::AchievementManagerImpl
{
    void FUN_0043B9A0(Fesl::TxnPacket *, int);
};

void __fastcall RebuildGroupList(Fesl::AchievementManagerImpl *);

extern int(__cdecl *DAT_00BF1E04)(void *, void *);
typedef bool(__cdecl *GroupOrder)(Fesl::AchievementGroup, Fesl::AchievementGroup);
template <>
void eastl::insertion_sort(eastl::list<Fesl::AchievementGroup>::iterator, eastl::list<Fesl::AchievementGroup>::iterator,
                           GroupOrder);
int FUN_004373a0(void *, void *);
bool FUN_0043CD40(Fesl::AchievementGroup, Fesl::AchievementGroup);

// From src/ThirdParty_Fesl/0x0043C030_FUN_0043C030.cpp
// FUNCTION: 0x0043C030 eastl::list<Fesl::FeslUnknown_00436F30>::operator=
template AwardList &AwardList::operator=(const AwardList &);

// From src/ThirdParty_Fesl/0x0043C100_FUN_0043C100.cpp
// FUNCTION: 0x0043C100
Fesl::AttributedRecord::AttributedRecord(const AttributedRecord &other) : displayName(other.displayName)
{
    attributes.reserve(other.attributes.size());
    attributes.assign(other.attributes.begin(), other.attributes.end());
    strcpy(name, other.name);
}

// From src/ThirdParty_Fesl/0x0043C190_FUN_0043C190.cpp
// FUNCTION: 0x0043C190
Fesl::AttributedRecord &Fesl::AttributedRecord::operator=(const AttributedRecord &other)
{
    attributes.reserve(other.attributes.size());
    attributes.assign(other.attributes.begin(), other.attributes.end());
    strcpy(name, other.name);
    displayName = other.displayName;
    return *this;
}

// From src/ThirdParty_Fesl/0x0043C430_FUN_0043C430.cpp
// FUNCTION: 0x0043C430
FeslCopyObject &FeslCopyObject::FUN_0043C430(const FeslCopyObject &rhs)
{
    FUN_0043C190(rhs);
    strcpy(text, rhs.text);
    valueA = rhs.valueA;
    valueB = rhs.valueB;
    valueC = rhs.valueC;
    dateTime = rhs.dateTime;
    enabled = rhs.enabled;
    return *this;
}

// From src/ThirdParty_Fesl/0x0043C740_FUN_0043C740.cpp
// FUNCTION: 0x0043C740
void Fesl::AchievementManagerImpl::PrimarySlot38(const void *owners, unsigned count, const char **names,
                                                 unsigned nameCount)
{
    ownedGrants.values.clear();
    bool ready = false;
    if (FUN_0041E260())
    {
        if (FUN_0041E260()->GetConnectionState() == 5)
            ready = true;
        else if (FUN_0041E260()->GetConnectionState() == 4)
            ready = true;
    }
    if (!ready)
    {
        AchievementManagerImpl *mgr = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        callbacks.Notify1(&AchievementManagerListener::OnAwardsRetrieved, mgr->TranslateError(-707));
        return;
    }
    TxnPacket fields;
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->GetOwnerAchievementsByGroup(&fields, static_cast<const AchievementService::Owner *>(owners), count, names,
                                      nameCount, 0);
    reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
        ->FUN_00433700(&fields, reinterpret_cast<FeslHandler *>(this), &FeslHandler::FUN_0043B9A0, 0, 10000);
}

// From src/ThirdParty_Fesl/0x0043F250_FUN_0043F250.cpp
// FUNCTION: 0x0043F250 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementGroupEntry>>::DoDestroyValues
template void GroupVector::DoDestroyValues(GroupVector::pointer, GroupVector::pointer);

// From src/ThirdParty_Fesl/0x0043F290_FUN_0043F290.cpp
// FUNCTION: 0x0043F290 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::DoRealloc
template Definitions::pointer Definitions::DoRealloc<Definitions::pointer>(Definitions::size_type, Definitions::pointer,
                                                                           Definitions::pointer);

// From src/ThirdParty_Fesl/0x0043FAD0_FUN_0043FAD0.cpp
// FUNCTION: 0x0043FAD0
void Fesl::AchievementGroupList::Sort(Compare p)
{
    if (p)
        DAT_00BF1E04 = reinterpret_cast<int(__cdecl *)(void *, void *)>(p);
    eastl::insertion_sort(values.begin(), values.end(), FUN_0043CD40);
    DAT_00BF1E04 = FUN_004373a0;
}

// From src/ThirdParty_Fesl/0x0043FD20_FUN_0043FD20.cpp
// FUNCTION: 0x0043FD20
void *Fesl::AchievementManagerImpl::PrimarySlot24()
{
    RebuildGroupList();
    return &groupList;
}
