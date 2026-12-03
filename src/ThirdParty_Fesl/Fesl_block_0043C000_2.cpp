// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/ListenerList.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/TxnPacket.h"
#include "TransactorImpl.h"
#include <string.h>
#include <intrin.h>

typedef eastl::vector_map<eastl::string, eastl::string> AttributeMap;
typedef AttributeMap::base_type AttributeVector;
typedef eastl::pair<eastl::string, eastl::string> AttributePair;
template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> AttributePair::pair(const eastl::string &, const eastl::string &);
template <> AttributeMap::insert_return_type AttributeMap::insert(const AttributePair &);
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::base_type EntryVector;
typedef EntryVector::value_type EntryPair;
template <> void EntryVector::DoDestroyValues(EntryVector::pointer, EntryVector::pointer);
template <> template <> EntryPair *EntryVector::DoRealloc(EntryVector::size_type, EntryPair *, EntryPair *);
template <>
template <>
EntryPair *eastl::copy_impl<false, std::random_access_iterator_tag>::do_copy(EntryPair *, EntryPair *, EntryPair *);
template <>
eastl::generic_iterator<EntryPair *, void> eastl::uninitialized_copy_impl(eastl::generic_iterator<EntryPair *, void>,
                                                                          eastl::generic_iterator<EntryPair *, void>,
                                                                          eastl::generic_iterator<EntryPair *, void>,
                                                                          eastl::false_type);

__forceinline Fesl::AttributedRecord::~AttributedRecord()
{
}

#pragma pointers_to_members(full_generality, multiple_inheritance)

struct AchievementManagerCallbacks : Fesl::AchievementManagerImpl
{
    void FUN_0043BBD0(Fesl::TxnPacket *, int);
    void RebuildGroupList();
};

// From src/ThirdParty_Fesl/0x0043C1F0_FUN_0043C1F0.cpp
// Builds a pair of strings and inserts it into the collection.
// FUNCTION: 0x0043C1F0
void Fesl::AttributedRecord::SetAttribute(const char *a, const char *b)
{
    eastl::string first(a);
    eastl::string second(b);
    attributes.insert(AttributePair(first, second));
}

// From src/ThirdParty_Fesl/0x0043C3A0_FUN_0043C3A0.cpp
// Copies the object and its embedded date and time.
// FUNCTION: 0x0043C3A0
Fesl::AchievementDefinitionEntry::AchievementDefinitionEntry(const AchievementDefinitionEntry &other)
    : AttributedRecord(other), points(other.points), awardIndex(other.awardIndex), count(other.count), date(other.date),
      binary(other.binary)
{
    strcpy(key, other.key);
}

// From src/ThirdParty_Fesl/0x0043C840_FUN_0043C840.cpp
// Clears the pending list and dispatches an online request or an error callback.
// FUNCTION: 0x0043C840
void Fesl::AchievementManagerImpl::PrimarySlot3C(const void *owners, unsigned count, const char **names,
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
        AchievementManagerImpl *errors = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int e = errors->TranslateError(-0x2c3);
        callbacks.Notify1((ListenerList::Callback1)Fesl::ListenerSlot(&AchievementManagerListener::OnAwardsRetrieved),
                          e);
        return;
    }
    {
        TxnPacket fields;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->GetOwnerAchievements(&fields, static_cast<const AchievementService::Owner *>(owners), count, names,
                                   nameCount, 0);
        reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
            ->FUN_00433700(&fields, this,
                           static_cast<TransactorImpl::DefinitionCallback>(&AchievementManagerCallbacks::FUN_0043BBD0),
                           0, 10000);
    }
}

// From src/ThirdParty_Fesl/0x0043CE70_FUN_0043CE70.cpp
// Releases the two embedded collections and resets their vtables.
// FUNCTION: 0x0043CE70
Fesl::AchievementGroupEntry::~AchievementGroupEntry()
{
}

// From src/ThirdParty_Fesl/0x0043FD30_FUN_0043FD30.cpp
// Looks up a nonempty string, initializing the object if needed.
// FUNCTION: 0x0043FD30
void *Fesl::AchievementManagerImpl::PrimarySlot28(const char *s)
{
    if (s && *s)
    {
        if (static_cast<int>(groupList.Count()) <= 0)
            static_cast<AchievementManagerCallbacks *>(this)->RebuildGroupList();
        return groupList.Find(s);
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x0043FD80_FUN_0043FD80.cpp
// Copy-assigns the records, reusing the existing allocation when they fit.
// FUNCTION: 0x0043FD80 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::operator=
template EntryVector &EntryVector::operator=(const EntryVector &);
