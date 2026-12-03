// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004385C0.h"
#include "Fesl/FeslUnknown_0043C3A0.h"
#include "ServiceHubImpl.h"

typedef Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_00436F30>::Map ErrorMap;
typedef ErrorMap::base_type::base_type ErrorTree;

template <>
ErrorTree::iterator ErrorTree::DoInsertValueImpl(ErrorTree::node_type *pNodeParent, const ErrorTree::value_type &value,
                                                 bool bForceToLeft);

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

namespace Fesl
{
__forceinline AttributedRecord::~AttributedRecord()
{
}
__forceinline AchievementDefinitionEntry::~AchievementDefinitionEntry()
{
}
} // namespace Fesl

struct FeslRecord
{
    eastl::string key;
    Fesl::AchievementDefinitionEntry value;
    void FUN_0043A510();
};

// From src/ThirdParty_Fesl/0x00439F80_FUN_00439F80.cpp
// Searches the tree and inserts the value if it is absent.
// FUNCTION: 0x00439F80 eastl::rbtree<Fesl::FeslUnknown_00436F30 *,eastl::pair<Fesl::FeslUnknown_00436F30 * const,int>,eastl::less<Fesl::FeslUnknown_00436F30 *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator>,eastl::use_first<eastl::pair<Fesl::FeslUnknown_00436F30 * const,int> >,1,1>::DoInsertValue
template eastl::pair<ErrorTree::iterator, bool> ErrorTree::DoInsertValue(const ErrorTree::value_type &value,
                                                                         eastl::true_type);

// From src/ThirdParty_Fesl/0x0043A510_FUN_0043A510.cpp
// Destroys an embedded date and releases the record's buffers.
// FUNCTION: 0x0043A510
void FeslRecord::FUN_0043A510()
{
    value.Fesl::AchievementDefinitionEntry::~AchievementDefinitionEntry();
    key.~basic_string();
}
