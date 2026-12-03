// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004385C0.h"

typedef Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_00436F30>::Map ErrorMap;
typedef ErrorMap::base_type ErrorMapBase;
typedef ErrorMapBase::base_type ErrorTree;

template <>
ErrorTree::iterator ErrorTree::DoInsertValue(ErrorTree::iterator position, const ErrorTree::value_type &value,
                                             eastl::true_type);

static __forceinline ErrorTree::node_type **InitValue(ErrorTree::node_type **p, int *v)
{
    *v = 0;
    return p;
}

// From src/ThirdParty_Fesl/0x0043BF50_FUN_0043BF50.cpp
// Finds or inserts the value associated with a key.
// FUNCTION: 0x0043BF50 eastl::map<Fesl::FeslUnknown_00436F30 *,int,eastl::less<Fesl::FeslUnknown_00436F30 *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator> >::operator[]
template <> int &ErrorMapBase::operator[](Fesl::FeslUnknown_00436F30 *const &key)
{
    ErrorTree::iterator itLower(lower_bound(key));
    if (itLower == end() || mCompare(key, (*itLower).first))
    {
        eastl::pair<Fesl::FeslUnknown_00436F30 *, int> value;
        value.first = key;
        typedef ErrorTree::node_type **(ErrorMapBase::*RawInsert)(ErrorTree::node_type **, ErrorTree::iterator,
                                                                  const ErrorTree::value_type *, eastl::true_type);
        ErrorTree::iterator (ErrorMapBase::*fn)(ErrorTree::iterator, const ErrorTree::value_type &, eastl::true_type) =
            &ErrorMapBase::DoInsertValue;
        ErrorTree::node_type *out;
        (this->*reinterpret_cast<RawInsert>(fn))(InitValue(&out, &value.second), itLower,
                                                 reinterpret_cast<const ErrorTree::value_type *>(&value),
                                                 eastl::true_type());
        itLower.mpNode = out;
    }
    return (*itLower).second;
}
