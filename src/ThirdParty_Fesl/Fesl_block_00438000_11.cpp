// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "ServiceHubImpl.h"
#include <EASTL/list.h>
#include <EASTL/string.h>
#include <EASTL/utility.h>
#include <EASTL/vector.h>

typedef eastl::list<Fesl::FeslUnknown_00437A50> RecordList;
template <> RecordList::iterator RecordList::erase(iterator, iterator);
template <>
template <>
void RecordList::DoInsert(eastl::ListNodeBase *, const_iterator, const_iterator, eastl::false_type);

// From src/ThirdParty_Fesl/0x00438E60_FUN_00438E60.cpp
// Copies linked records from another list and adjusts the destination length.
// FUNCTION: 0x00438E60 eastl::list<Fesl::FeslUnknown_00437A50>::operator=
template RecordList &RecordList::operator=(const RecordList &);

template <class T> static __forceinline void CopyEntryCount(int &out, T *entry)
{
    if (entry)
        out = entry->unk64;
}

// From src/ThirdParty_Fesl/0x0043A0D0_FUN_0043A0D0.cpp
// Resolves the named group and entry and copies its value.
// FUNCTION: 0x0043A0D0
void Fesl::FeslUnknown_00436F30::FUN_0043A0D0()
{
    if (!FUN_00436F30() && FUN_0041E260())
    {
        if (FUN_0041E260()->GetConnectionState() == 5)
            return;
        if (FUN_0041E260()->GetConnectionState() == 4)
            return;
    }
    AchievementManagerImpl *manager = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    GroupMap::mapped_type *group = manager->FindGroup(key);
    if (group)
        CopyEntryCount(count, group->FUN_00439AD0(name));
}

typedef eastl::pair<eastl::string, eastl::string> AttributePair;
typedef eastl::vector<AttributePair> AttributeVector;
typedef eastl::generic_iterator<AttributePair *, void> AttributeCursor;

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> eastl::string &eastl::string::assign(const char *, const char *);
template <>
inline __declspec(noinline) AttributeCursor eastl::uninitialized_copy_impl(AttributeCursor first, AttributeCursor last,
                                                                           AttributeCursor dest, eastl::false_type)
{
    AttributeCursor cur(dest);
    for (; first != last; ++first, ++cur)
        ::new (static_cast<void *>(&*cur)) AttributePair(*first);
    return cur;
}
template <>
template <>
AttributePair *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(AttributePair *,
                                                                                                   AttributePair *,
                                                                                                   AttributePair *);
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

// From src/ThirdParty_Fesl/0x0043AC60_FUN_0043AC60.cpp
// Inserts a pair at pos, shifting the suffix and growing the allocation when
// full.
// FUNCTION: 0x0043AC60 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::DoInsertValue
template void AttributeVector::DoInsertValue(AttributeVector::iterator, const AttributePair &);
