// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004385C0.h"

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant>::Map ErrorMap;
typedef ErrorMap::base_type::base_type ErrorTree;

// From src/ThirdParty_Fesl/0x00439520_FUN_00439520.cpp
// Inserts a node into the tree, taking storage from its free list when
// available.
// FUNCTION: 0x00439520 eastl::rbtree<Fesl::AchievementGrant *,eastl::pair<Fesl::AchievementGrant * const,int>,eastl::less<Fesl::AchievementGrant *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator>,eastl::use_first<eastl::pair<Fesl::AchievementGrant * const,int> >,1,1>::DoInsertValueImpl
template ErrorTree::iterator ErrorTree::DoInsertValueImpl(ErrorTree::node_type *pNodeParent,
                                                          const ErrorTree::value_type &value, bool bForceToLeft);
