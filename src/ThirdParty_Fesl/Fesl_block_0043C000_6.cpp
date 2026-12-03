// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include <EASTL/algorithm.h>
#include <EASTL/string.h>
#include <EASTL/utility.h>
#include <string.h>

typedef eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> DefinitionPair;

template <> eastl::string &eastl::string::assign(const char *, const char *);

static __forceinline void CopyDefinition(Fesl::AchievementDefinitionEntry *output,
                                         const Fesl::AchievementDefinitionEntry *input)
{
    *static_cast<Fesl::AttributedRecord *>(output) = *input;
    strcpy(output->key, input->key);
    output->points = input->points;
    output->awardIndex = input->awardIndex;
    output->count = input->count;
    output->date = input->date;
    output->binary = input->binary;
}

static __forceinline TransactorImpl *Transactions()
{
    Fesl::AchievementService *service = static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<TransactorImpl *>(service->vf00()) : 0;
}

// From src/ThirdParty_Fesl/0x0043CBE0_FUN_0043CBE0.cpp
// Copies a range of Fesl records to the destination.
// FUNCTION: 0x0043CBE0 eastl::copy_impl<0,std::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementDefinitionEntry> *,eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementDefinitionEntry> *>
template <>
template <>
DefinitionPair *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(DefinitionPair *first,
                                                                                           DefinitionPair *last,
                                                                                           DefinitionPair *dest)
{
    if (first != last)
    {
        do
        {
            if (first != dest)
                dest->first.assign(first->first.begin(), first->first.end());
            CopyDefinition(&dest->second, &first->second);
            ++dest;
            ++first;
        } while (first != last);
    }
    return dest;
}

// From src/ThirdParty_Fesl/0x0043CDA0_FUN_0043CDA0.cpp
// FUNCTION: 0x0043CDA0
Fesl::AchievementGroup::AchievementGroup()
{
    if (Transactions())
    {
        Transactions()->CancelByOwner(this);
    }
    name[0] = 0;
}
