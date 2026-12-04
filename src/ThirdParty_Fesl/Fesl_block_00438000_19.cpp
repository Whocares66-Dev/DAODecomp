// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004385C0.h"

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant>::Map ErrorMap;
typedef ErrorMap::base_type ErrorMapBase;
typedef ErrorMapBase::base_type ErrorTree;

template <>
ErrorTree::iterator ErrorTree::DoInsertValue(ErrorTree::iterator position, const ErrorTree::value_type &value,
                                             eastl::true_type);

static __forceinline ErrorMapBase *InitMapped(ErrorMapBase *self, int *v)
{
    *v = 0;
    return self;
}

// From src/ThirdParty_Fesl/0x0043BF50_FUN_0043BF50.cpp
// Finds or inserts the value associated with a key.
// FUNCTION: 0x0043BF50 eastl::map<Fesl::AchievementGrant *,int,eastl::less<Fesl::AchievementGrant *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator> >::operator[]
template <> int &ErrorMapBase::operator[](Fesl::AchievementGrant *const &key)
{
    ErrorTree::iterator itLower(lower_bound(key));
    if (itLower == end() || mCompare(key, (*itLower).first))
    {
        eastl::pair<Fesl::AchievementGrant *, int> value;
        value.first = key;
        ErrorTree::iterator out =
            InitMapped(this, &value.second)
                ->DoInsertValue(itLower, *reinterpret_cast<const ErrorTree::value_type *>(&value), eastl::true_type());
        itLower.mpNode = out.mpNode;
    }
    return (*itLower).second;
}
