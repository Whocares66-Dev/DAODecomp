// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/list.h>
#include <EASTL/string.h>
#include <EASTL/vector_map.h>
#include <new>

template <> void eastl::ListBase<Fesl::AchievementGrant, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::AchievementGroup, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::AchievementAward, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::FeslDateTime, eastl::allocator>::DoClear();
template <> void eastl::ListBase<eastl::string, eastl::allocator>::DoClear();

template <>
void eastl::vector<eastl::pair<eastl::string, Fesl::AchievementGroupEntry>, eastl::allocator>::DoDestroyValues(
    value_type *first, value_type *last);

template <>
eastl::vector<eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry>, eastl::allocator> &eastl::
    vector<eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry>, eastl::allocator>::operator=(
        const eastl::vector<eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry>, eastl::allocator> &x);

template <> eastl::string &eastl::string::assign(const char *pBegin, const char *pEnd);
template <> void eastl::string::RangeInitialize(const char *, const char *);

typedef Fesl::GroupMap::value_type GroupEntry;
typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry> DefinitionMap;

template <> eastl::pair<DefinitionMap::iterator, bool> DefinitionMap::insert(const DefinitionMap::value_type &);

void __fastcall FUN_00441010(Fesl::AchievementManagerImpl *);

// From src/ThirdParty_Fesl/0x00440450_FUN_00440450.cpp
// FUNCTION: 0x00440450
Fesl::AchievementManagerImpl::~AchievementManagerImpl()
{
    DAT_00C1D9E4->RemoveListener(this);
    DAT_00C1DA20->RemoveStateListener(this);
    lastStatus = 0;
    unk3C = 0;
    unk40 = 0;
}

// From src/ThirdParty_Fesl/0x00440760_FUN_00440760.cpp
// Copies the base and the embedded vector map.
// FUNCTION: 0x00440760
inline __declspec(noinline) Fesl::AchievementGroupEntry::AchievementGroupEntry(const AchievementGroupEntry &other)
    : AttributedRecord(other)
{
    indexed = other.indexed;
    entries = other.entries;
}

void EmitAchievementGroupEntryCopyCtor(void *p, const Fesl::AchievementGroupEntry &other)
{
    new (p) Fesl::AchievementGroupEntry(other);
}

// From src/ThirdParty_Fesl/0x00440AD0_FUN_00440AD0.cpp
// FUNCTION: 0x00440AD0 eastl::copy_backward_impl<0,std::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *,eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *>
template GroupEntry *eastl::copy_backward_impl<false, std::random_access_iterator_tag>::do_copy<
    GroupEntry *, GroupEntry *>(GroupEntry *, GroupEntry *, GroupEntry *);

// From src/ThirdParty_Fesl/0x00440D80_FUN_00440D80.cpp
// FUNCTION: 0x00440D80
void Fesl::AchievementGroupEntry::InsertEntry(const AchievementDefinitionEntry &value)
{
    eastl::string key(value.key);
    entries.insert(DefinitionMap::value_type(key, value));
}

// From src/ThirdParty_Fesl/0x004411A0_FUN_004411A0.cpp
// FUNCTION: 0x004411A0
void Fesl::AchievementManagerImpl::vf18()
{
    ownedGrants.values.clear();
    ownedAwards.values.clear();
    groupList.values.clear();
    granted.values.clear();
    awards.values.clear();
    names.clear();
    dates.clear();
    TransactorImpl *ctx = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
    if (ctx)
        ctx->CancelByOwner(this);
    FUN_00441010(this);
    state = 2;
}
