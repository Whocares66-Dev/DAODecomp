// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_0043C330.h"

typedef Fesl::GroupMap::base_type Records;
typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::base_type Definitions;
typedef Definitions::value_type Def;

template <>
template <>
Def *eastl::copy_backward_impl<false, std::random_access_iterator_tag>::do_copy(Def *, Def *, Def *);

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> eastl::string &eastl::string::assign(const char *, const char *);
template <> void Definitions::DoDestroyValues(Definitions::pointer, Definitions::pointer);
template <> template <> Def *eastl::copy_impl<false, std::random_access_iterator_tag>::do_copy(Def *, Def *, Def *);

template <> Definitions &Definitions::operator=(const Definitions &);
inline Fesl::AchievementGroupEntry::AchievementGroupEntry(const AchievementGroupEntry &other) : AttributedRecord(other)
{
    indexed = other.indexed;
    entries = other.entries;
}

// FUNCTION: 0x00440E60 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementGroupEntry>>::DoInsertValue
template void Records::DoInsertValue(Records::iterator, const Records::value_type &);

// FUNCTION: 0x004406F0 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::insert
template Definitions::iterator Definitions::insert(Definitions::iterator, const Definitions::value_type &);

// FUNCTION: 0x00440FA0 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementGroupEntry>>::insert
template Records::iterator Records::insert(Records::iterator, const Records::value_type &);
