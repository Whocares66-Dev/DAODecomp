// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00437920.h"
#include <EASTL/list.h>
#include <EASTL/string.h>
#include <EASTL/utility.h>
#include <EASTL/vector.h>

typedef eastl::list<Fesl::AchievementHistoryEntry> HistoryList;
typedef eastl::pair<eastl::string, eastl::string> AttributePair;
typedef eastl::vector<AttributePair> AttributeVector;
typedef eastl::generic_iterator<AttributePair *, void> AttributeIterator;

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> eastl::string &eastl::string::assign(const char *, const char *);
template <>
AttributeIterator eastl::uninitialized_copy_impl(AttributeIterator, AttributeIterator, AttributeIterator,
                                                 eastl::false_type);
template <>
template <>
AttributePair *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(AttributePair *,
                                                                                          AttributePair *,
                                                                                          AttributePair *);
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

// From src/ThirdParty_Fesl/0x004386F0_FUN_004386F0.cpp
// FUNCTION: 0x004386F0 eastl::list<Fesl::AchievementHistoryEntry>::erase
template HistoryList::iterator HistoryList::erase(HistoryList::iterator, HistoryList::iterator);

// From src/ThirdParty_Fesl/0x00438D90_FUN_00438D90.cpp
// FUNCTION: 0x00438D90 eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>::pair
template AttributePair::pair(const eastl::string &, const eastl::string &);

// From src/ThirdParty_Fesl/0x0043ADA0_FUN_0043ADA0.cpp
// FUNCTION: 0x0043ADA0 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::DoAssignFromIterator
template void AttributeVector::DoAssignFromIterator<const AttributePair *>(const AttributePair *, const AttributePair *,
                                                                           EASTL_ITC_NS::random_access_iterator_tag);
