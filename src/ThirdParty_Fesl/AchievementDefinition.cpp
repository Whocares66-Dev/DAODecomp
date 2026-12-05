// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementDefinition.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00439950.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/FeslUnknown_0043C3A0.h"
#include "Fesl/FeslUnknown_00440040.h"
#include <EASTL/algorithm.h>
#include <EASTL/memory.h>
#include <EASTL/string.h>
#include <EASTL/vector_map.h>
#include <new>
#include <stdio.h>
#include <string.h>

typedef eastl::vector_map<eastl::string, eastl::string> AttributeMap;

typedef AttributeMap::base_type AttributeVector;

typedef AttributeVector::value_type AttributePair;

typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry> DefinitionMap;

typedef DefinitionMap::base_type EntryVector;

typedef EntryVector::value_type EntryPair;

typedef Fesl::GroupMap::base_type GroupVector;

typedef GroupVector::value_type GroupPair;

template <> void eastl::string::RangeInitialize(const char *, const char *);

template <> eastl::string &eastl::string::assign(const char *, const char *);

template <> bool eastl::operator<(const eastl::string &, const eastl::string &);

template <>
AttributeMap::iterator eastl::lower_bound(AttributeMap::iterator, AttributeMap::iterator, const eastl::string &,
                                          AttributeMap::value_compare);

template <>
DefinitionMap::iterator eastl::lower_bound(DefinitionMap::iterator, DefinitionMap::iterator, const eastl::string &,
                                           DefinitionMap::value_compare);

template <> AttributeMap::insert_return_type AttributeMap::insert(const AttributePair &);

template <> void AttributeVector::reserve(AttributeVector::size_type);

template <>
template <>
void AttributeVector::DoAssignFromIterator<const AttributeVector::value_type *>(
    const AttributeVector::value_type *, const AttributeVector::value_type *, EASTL_ITC_NS::random_access_iterator_tag);

template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

template <> void EntryVector::DoDestroyValues(EntryVector::pointer, EntryVector::pointer);

template <> EntryVector &EntryVector::operator=(const EntryVector &);

template <>
template <>
EntryPair *eastl::copy_impl<false, std::random_access_iterator_tag>::do_copy(EntryPair *, EntryPair *, EntryPair *);

template <> inline AttributeMap::iterator AttributeMap::find(const eastl::string &key)
{
    const iterator last = mpEnd;
    const iterator lower = eastl::lower_bound(mpBegin, last, key, mValueCompare);
    iterator upper(lower);
    if (lower != last && !mValueCompare(key, *lower))
        ++upper;
    return lower != upper ? lower : last;
}

template <> inline DefinitionMap::iterator DefinitionMap::find(const eastl::string &key)
{
    const iterator last = mpEnd;
    const iterator lower = eastl::lower_bound(mpBegin, last, key, mValueCompare);
    iterator upper(lower);
    if (lower != last && !mValueCompare(key, *lower))
        ++upper;
    return lower != upper ? lower : last;
}

static __forceinline void copyAwardString(char *dst, const char *src)
{
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 32);
}

struct FeslData
{
    char pad0[0x18];
    char firstText[0x24];
    char secondText[0x28];
    int numericValue;
    char pad68[0xc];
    bool hasValue;
    void SetField(int, char *);
};

struct FeslRecord
{
    eastl::string key;
    Fesl::AchievementDefinitionEntry value;
    void FUN_0043A510();
};

struct GroupPairCopy : GroupPair
{
    GroupPairCopy(const GroupPairCopy &other);
    GroupPairCopy &operator=(const GroupPairCopy &other);
};

// FUNCTION: 0x00437540
void Fesl::AchievementDefinition::SetName(const char *source)
{
    if (source == 0)
    {
        name[0] = 0;
        return;
    }
    strncpy(name, source, sizeof(name));
}

// FUNCTION: 0x00437560
void Fesl::AchievementDefinition::SetDescription(const char *s)
{
    copyAwardString(description, s);
}

// FUNCTION: 0x00437580
void FeslData::SetField(int type, char *value)
{
    if (type == 2 || type == 3)
    {
        char *p = strstr(value, ";");
        *p = 0;
        sscanf(value, "%32s", secondText);
        char *q = strstr(p + 1, ";");
        *q = 0;
        sscanf(p + 1, "%32s", firstText);
        sscanf(q + 1, "%d", &numericValue);
        hasValue = true;
    }
}

// FUNCTION: 0x00437BF0
Fesl::AchievementDefinitionEntry *Fesl::AchievementGroupEntry::GetEntryByIndex(int index)
{
    eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator it = entries.begin();
    eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator end = entries.end();
    while (it != end)
    {
        AchievementDefinitionEntry *result = &it->second;
        if (it->second.awardIndex == index)
            return result;
        ++it;
    }
    return 0;
}

// FUNCTION: 0x00439950
bool Fesl::AttributedRecord::GetAttribute(const char *key, char *output, unsigned size)
{
    eastl::string str(key);
    AttributeMap::iterator result = attributes.find(str);
    if (result == attributes.end())
    {
        strncpy(output, "", size);
        return false;
    }
    if (!result->second.begin())
        *output = 0;
    else
        strncpy(output, result->second.begin(), size);
    return true;
}

// FUNCTION: 0x00439A80
bool Fesl::AchievementGroupEntry::GetEntryAttribute(int index, const char *key, char *out, unsigned size)
{
    for (eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator it = entries.begin();
         it != entries.end(); ++it)
    {
        AchievementDefinitionEntry &entry = it->second;
        if (entry.awardIndex == index)
            return entry.GetAttribute(key, out, size);
    }
    return false;
}

// FUNCTION: 0x00439AD0
Fesl::AchievementDefinitionEntry *Fesl::AchievementGroupEntry::FindEntry(const char *key)
{
    eastl::string str(key);
    DefinitionMap::iterator result = entries.find(str);
    if (result == entries.end())
        return 0;
    return &result->second;
}

// FUNCTION: 0x0043A510
void FeslRecord::FUN_0043A510()
{
    value.Fesl::AchievementDefinitionEntry::~AchievementDefinitionEntry();
    key.~basic_string();
}

// FUNCTION: 0x0043A570
inline __declspec(noinline) Fesl::AchievementDefinitionEntry::AchievementDefinitionEntry()
{
    *key = 0;
    points = -1;
    awardIndex = -1;
    count = 0;
    binary = false;
}

// FUNCTION: 0x0043B2C0
void __stdcall FUN_0043B2C0(FeslRecord *first, FeslRecord *last)
{
    for (; first < last; ++first)
        first->~FeslRecord();
}

__forceinline Fesl::AttributedRecord::AttributedRecord()
{
    *name = 0;
    displayName = 0;
}

// FUNCTION: 0x0043C100
Fesl::AttributedRecord::AttributedRecord(const AttributedRecord &other) : displayName(other.displayName)
{
    attributes.reserve(other.attributes.size());
    attributes.assign(other.attributes.begin(), other.attributes.end());
    strcpy(name, other.name);
}

void EmitAchievementDefinitionEntryCtor(void *p)
{
    new (p) Fesl::AchievementDefinitionEntry();
}

// FUNCTION: 0x0043C190
Fesl::AttributedRecord &Fesl::AttributedRecord::operator=(const AttributedRecord &other)
{
    attributes.reserve(other.attributes.size());
    attributes.assign(other.attributes.begin(), other.attributes.end());
    strcpy(name, other.name);
    displayName = other.displayName;
    return *this;
}

// FUNCTION: 0x0043C1F0
void Fesl::AttributedRecord::SetAttribute(const char *a, const char *b)
{
    eastl::string first(a);
    eastl::string second(b);
    attributes.insert(AttributePair(first, second));
}

// FUNCTION: 0x0043C3A0
Fesl::AchievementDefinitionEntry::AchievementDefinitionEntry(const AchievementDefinitionEntry &other)
    : AttributedRecord(other), points(other.points), awardIndex(other.awardIndex), count(other.count), date(other.date),
      binary(other.binary)
{
    strcpy(key, other.key);
}

// FUNCTION: 0x0043C430
Fesl::AchievementDefinitionEntry &Fesl::AchievementDefinitionEntry::operator=(const AchievementDefinitionEntry &rhs)
{
    AttributedRecord::operator=(rhs);
    strcpy(key, rhs.key);
    points = rhs.points;
    awardIndex = rhs.awardIndex;
    count = rhs.count;
    date = rhs.date;
    binary = rhs.binary;
    return *this;
}

// FUNCTION: 0x0043CE70
Fesl::AchievementGroupEntry::~AchievementGroupEntry()
{
}

// FUNCTION: 0x0043CF10
void Fesl::AchievementGroupEntry::UpdateEntry(const Fesl::AchievementDefinitionEntry *input)
{
    eastl::string key(input->key);
    DefinitionMap::iterator it = entries.find(key);
    if (it != entries.end())
    {
        Fesl::AchievementDefinitionEntry *owner = &it->second;
        *static_cast<Fesl::AttributedRecord *>(owner) = *input;
        owner->awardIndex = input->awardIndex;
        owner->count = input->count;
        owner->date = input->date;
    }
}

// FUNCTION: 0x004407C0
void Fesl::AchievementGroupEntry::PruneInactiveEntries()
{
    EntryPair *p = entries.begin();
    while (p != entries.end())
    {
        if (!p->second.binary)
        {
            entries.EntryVector::erase(p);
        }
        else
            ++p;
    }
}

// FUNCTION: 0x00440910
GroupPairCopy::GroupPairCopy(const GroupPairCopy &other) : GroupPair(other.first, other.second)
{
}

// FUNCTION: 0x00440950
GroupPairCopy &GroupPairCopy::operator=(const GroupPairCopy &other)
{
    first = other.first;
    second = other.second;
    return *this;
}
