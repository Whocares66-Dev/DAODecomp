// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004385C0.h"

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant>::Map ErrorMap;
typedef ErrorMap::base_type::base_type ErrorTree;

template <>
eastl::pair<ErrorTree::iterator, bool> ErrorTree::DoInsertValue(const ErrorTree::value_type &value, eastl::true_type);
template <>
ErrorTree::iterator ErrorTree::DoInsertValueImpl(ErrorTree::node_type *pNodeParent, const ErrorTree::value_type &value,
                                                 bool bForceToLeft);

// From src/ThirdParty_Fesl/0x0043ABA0_FUN_0043ABA0.cpp
// Inserts a value using a hint when it lies between neighboring tree nodes.
// FUNCTION: 0x0043ABA0 eastl::rbtree<Fesl::AchievementGrant *,eastl::pair<Fesl::AchievementGrant * const,int>,eastl::less<Fesl::AchievementGrant *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator>,eastl::use_first<eastl::pair<Fesl::AchievementGrant * const,int> >,1,1>::DoInsertValue
template ErrorTree::iterator ErrorTree::DoInsertValue(ErrorTree::iterator position, const ErrorTree::value_type &value,
                                                      eastl::true_type);
