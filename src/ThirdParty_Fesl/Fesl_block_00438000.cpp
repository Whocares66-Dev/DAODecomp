// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00437630.h"
#include "Fesl/FeslUnknown_004385C0.h"
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/MemberCallback.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/list.h>
#include <EASTL/string.h>
#include <EASTL/vector.h>
#include <EASTL/vector_map.h>
#include <string.h>

#pragma function(memcmp)

typedef Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_00436F30> AwardResults;
typedef AwardResults::Map::base_type::base_type ErrorTree;

// FUNCTION: 0x00438140 eastl::rbtree<Fesl::FeslUnknown_00436F30 *>::rbtree
template ErrorTree::rbtree(const ErrorTree::allocator_type &);

// The tree's iterator construction is expanded inline in the search.
typedef ErrorTree::value_type ErrorValue;
template <>
inline eastl::rbtree_iterator<ErrorValue, ErrorValue *, ErrorValue &>::rbtree_iterator(const node_type *pNode)
    : mpNode(static_cast<node_type *>(const_cast<node_type *>(pNode)))
{
}

// FUNCTION: 0x004381C0 eastl::rbtree<Fesl::FeslUnknown_00436F30 *>::find
template ErrorTree::iterator ErrorTree::find(Fesl::FeslUnknown_00436F30 *const &);

// Orders two strings by their bytes, then by length; the comparison is expanded inline.
// FUNCTION: 0x00438210
template <> bool eastl::operator<(const eastl::string &a, const eastl::string &b)
{
    const char *right = b.begin();
    const char *left = a.begin();
    int leftLength = a.end() - left;
    int rightLength = b.end() - right;
    unsigned result = (unsigned)memcmp(left, right, eastl::min_alt(leftLength, rightLength));
    if (result == 0)
    {
        if (leftLength < rightLength)
            result = 0xffffffffu;
        else
            result = (unsigned)(leftLength > rightLength);
    }
    return (int)result < 0;
}

namespace Fesl
{
// Finds the award with the given text.
// FUNCTION: 0x00438280
FeslUnknown_00436F30 *FeslUnknown_0043AED0::Find(const char *name)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<FeslUnknown_00436F30>::iterator it = values.begin(); it != values.end(); ++it)
    {
        if (strcmp(name, it->GetText()) == 0)
            return &*it;
    }
    return 0;
}
} // namespace Fesl

// FUNCTION: 0x00438500 eastl::ListBase<Fesl::FeslUnknown_00437A50>::DoClear
template void eastl::ListBase<Fesl::FeslUnknown_00437A50, eastl::allocator>::DoClear();

namespace Fesl
{
// Returns the error recorded for the key, or zero.
// FUNCTION: 0x004385C0
template <class T> int FeslUnknown_004385C0<T>::GetError(T *key)
{
    T *wanted = key;
    typename Map::node_type *node = errors.find(wanted).mpNode;
    if (node == errors.end().mpNode)
        return 0;
    return node->mValue.second;
}
} // namespace Fesl

// The award-result table (0x00AE56FC) and its scalar deleting destructor; both instantiations fold.
template class Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_00436F30>;

typedef eastl::vector<eastl::string> StringVector;

// FUNCTION: 0x00438650 eastl::vector<eastl::basic_string<char>>::DoDestroyValues
template void StringVector::DoDestroyValues(StringVector::pointer, StringVector::pointer);

typedef eastl::vector_map<eastl::string, Fesl::FeslUnknown_0043C3A0> DefinitionMap;
typedef DefinitionMap::base_type::iterator DefinitionIterator;

// Finds the first definition whose key is not less than the given key; the key comparison is expanded inline.
// FUNCTION: 0x004388A0
template <>
DefinitionIterator eastl::lower_bound(DefinitionIterator first, DefinitionIterator last, const eastl::string &value,
                                      DefinitionMap::value_compare)
{
    int count = last - first;
    if (count > 0)
    {
        const char *key = value.begin();
        int keyLength = value.end() - key;
        do
        {
            int half = count >> 1;
            DefinitionIterator middle = first + half;
            const char *name = middle->first.begin();
            int nameLength = middle->first.end() - name;
            int result = memcmp(name, key, eastl::min_alt(nameLength, keyLength));
            if (result == 0)
                result = nameLength < keyLength ? -1 : (nameLength > keyLength ? 1 : 0);
            if (result < 0)
            {
                first = middle + 1;
                count = count - 1 - half;
            }
            else
            {
                count = half;
            }
        } while (count > 0);
    }
    return first;
}

template <> eastl::string &eastl::string::assign(const char *, const char *);

// FUNCTION: 0x00438B20 eastl::copy_backward_impl<0, eastl::random_access_iterator_tag>::do_copy<eastl::basic_string<char> *>
template eastl::string *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(
    eastl::string *, eastl::string *, eastl::string *);

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
typedef AttributeVector::value_type Attribute;

// FUNCTION: 0x00438B60 eastl::copy_backward_impl<0, eastl::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>> *>
template Attribute *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(Attribute *,
                                                                                                        Attribute *,
                                                                                                        Attribute *);

// FUNCTION: 0x00438ED0 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::DoDestroyValues
template void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

namespace Fesl
{
typedef void (FeslUnknown_00436F30::*AwardCompletion)(FeslUnknown_0041F960 *, int);
static __forceinline MemberCallback AwardCallback(FeslUnknown_00436F30 *award, AwardCompletion method)
{
    MemberCallback callback;
    callback.Init(FUN_00437B40, award, &method, sizeof(method));
    return callback;
}

// ErrorQueue::FUN_00420FF0 receives the six-word callback by value; ErrorQueue.h spells those words as six
// parameters, which share the by-value layout.
typedef bool (ErrorQueue::*QueueCallback)(int code, MemberCallback callback, unsigned context);

// Clears the history, then requests it for the award's owner, or queues the offline error when disconnected.
// FUNCTION: 0x00439640
void FeslUnknown_00436F30::vf24(int value)
{
    history.history.clear();
    if (!FUN_0041E260())
        goto offline;
    if (FUN_0041E260()->GetConnectionState() != 5 && FUN_0041E260()->GetConnectionState() != 4)
        goto offline;
    goto online;
offline: {
    TransactorImpl *transactor =
        reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
    FeslUnknown_00437630 *manager = static_cast<FeslUnknown_00437630 *>(DAT_00C1D9E4->GetManager0());
    int code = manager->FUN_00437650(-707);
    AwardCompletion method = &FeslUnknown_00436F30::FUN_00439050;
    QueueCallback queue = reinterpret_cast<QueueCallback>(&ErrorQueue::FUN_00420FF0);
    (transactor->errors.*queue)(code, MemberCallback(FUN_00437B40, this, &method, sizeof(method)), 0);
    return;
}
online: {
    int buffer[64];
    FeslUnknown_0041F960 request((unsigned char *)buffer, 256);
    const char *names = name;
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->FUN_0042BC70(&request, &owner, &names, 1, reinterpret_cast<AchievementService::DateRange *>(value), 0);
    TransactorImpl *dispatcher =
        reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
    dispatcher->FUN_004305B0(&request, AwardCallback(this, &FeslUnknown_00436F30::FUN_00439050), 0, 10000);
}
}
} // namespace Fesl

// FUNCTION: 0x0043A010 Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_00436F30>::`scalar deleting destructor'
