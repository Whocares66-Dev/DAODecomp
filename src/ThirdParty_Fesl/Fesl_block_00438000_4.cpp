// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00437630.h"
#include "Fesl/FeslUnknown_004385C0.h"
#include "ServiceHubImpl.h"
#include <EASTL/sort.h>
#include <EASTL/string.h>
#include <EASTL/vector_map.h>
#include <string.h>

struct Callback;
struct __single_inheritance FUN_0043E110_Class;
typedef void (FUN_0043E110_Class::*Method)(int, int);
void FUN_00437B40(Callback *, int, int);

struct MethodBinding
{
    FUN_0043E110_Class *object;
    Method method;

    __forceinline MethodBinding(FUN_0043E110_Class *target, Method member)
    {
        method = member;
        object = target;
    }
};

struct Callback
{
    void (*invoke)(Callback *, int, int);
    struct
    {
        FUN_0043E110_Class *object;
        unsigned methodWords[4];
    } storage;

    __forceinline Callback(FUN_0043E110_Class *target, Method method) : invoke(FUN_00437B40)
    {
        memset(storage.methodWords, 0, sizeof(storage.methodWords));
        MethodBinding binding(target, method);
        memcpy(&storage, &binding, sizeof(binding));
    }
};

struct FUN_00420FF0
{
    bool Add(int status, Callback callback, unsigned context);
};

struct FUN_00438420_Class
{
    char pad0[0x33d4];
    FUN_00420FF0 callbacks;
    void FUN_00438420(int status, FUN_0043E110_Class *target, Method method, unsigned context);
};

// From src/ThirdParty_Fesl/0x00438420_FUN_00438420.cpp
// FUNCTION: 0x00438420
void FUN_00438420_Class::FUN_00438420(int status, FUN_0043E110_Class *target, Method method, unsigned context)
{
    callbacks.Add(status, Callback(target, method), context);
}

typedef Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_00436F30> AwardResults;
typedef AwardResults::Map::base_type::base_type ErrorTree;

// The award-result trees (both instantiations fold to this body) return their nodes to the fixed pool.
// FUNCTION: 0x00438600 eastl::rbtree<Fesl::FeslUnknown_00436F30 *, ...>::DoNukeSubtree
template void ErrorTree::DoNukeSubtree(ErrorTree::node_type *);

typedef eastl::vector_map<eastl::string, eastl::string> AttributeMap;
typedef AttributeMap::base_type AttributeVector;
typedef AttributeVector::value_type Attribute;
typedef eastl::generic_iterator<eastl::string *, void> StringIterator;

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> eastl::string &eastl::string::assign(const char *, const char *);

// Copy-constructs a range of strings into raw storage.
// FUNCTION: 0x00438AC0 eastl::uninitialized_copy_impl<eastl::generic_iterator<eastl::basic_string<char> *>>
template StringIterator eastl::uninitialized_copy_impl(StringIterator, StringIterator, StringIterator,
                                                       eastl::false_type);

// Assigns a range of attribute pairs forward.
// FUNCTION: 0x00438BD0 eastl::copy_impl<0, eastl::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>> *>
template Attribute *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(Attribute *, Attribute *,
                                                                                               Attribute *);

template <> void eastl::ListBase<Fesl::FeslUnknown_00437920, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::FeslUnknown_00436F30, eastl::allocator>::DoClear();

int FUN_004372D0(Fesl::FeslUnknown_00436F10 *left, Fesl::FeslUnknown_00436F10 *right); // 0x004372D0

typedef bool(__cdecl *GrantOrder)(Fesl::FeslUnknown_00436F30, Fesl::FeslUnknown_00436F30);
template <>
void eastl::insertion_sort(eastl::list<Fesl::FeslUnknown_00436F30>::iterator,
                           eastl::list<Fesl::FeslUnknown_00436F30>::iterator, GrantOrder);

namespace Fesl
{
static __forceinline FeslUnknown_00429F00 *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<FeslUnknown_00429F00 *>(service->vf00()) : 0;
}

__forceinline FeslUnknown_004384C0::~FeslUnknown_004384C0()
{
}

// Cancels the award's pending transactions, then destroys its history and date.
// FUNCTION: 0x00438FB0
FeslUnknown_00436F30::~FeslUnknown_00436F30()
{
    if (Transactions())
        Transactions()->FUN_0042E390(this);
}

// FUNCTION: 0x00439620 Fesl::FeslUnknown_00436F30::`scalar deleting destructor'

// Copies the award's texts, owner, index and history.
// FUNCTION: 0x00439EF0
FeslUnknown_004371B0 &FeslUnknown_004371B0::operator=(const FeslUnknown_004371B0 &other)
{
    for (int i = 0; i < 32; ++i)
        name[i] = other.name[i];
    for (int i = 0; i < 32; ++i)
        text24[i] = other.text24[i];
    for (int i = 0; i < 32; ++i)
        text44[i] = other.text44[i];
    owner = other.owner;
    index = other.index;
    history.history = other.history.history;
    return *this;
}

bool __cdecl FUN_004395A0(FeslUnknown_00436F30 a, FeslUnknown_00436F30 b);
extern FeslUnknown_0043AED0::Compare PTR_FUN_00BF1E00;

// Sorts the awards with the given comparator, which the by-value adaptor reads from a global.
// FUNCTION: 0x0043AED0
void FeslUnknown_0043AED0::Sort(Compare compare)
{
    if (compare)
        PTR_FUN_00BF1E00 = compare;
    eastl::insertion_sort(values.begin(), values.end(), FUN_004395A0);
    PTR_FUN_00BF1E00 = reinterpret_cast<Compare>(::FUN_004372D0);
}
} // namespace Fesl

typedef eastl::list<Fesl::FeslUnknown_00436F30> AwardList;

// FUNCTION: 0x0043B340 eastl::list<Fesl::FeslUnknown_00436F30>::erase
template AwardList::iterator AwardList::erase(AwardList::iterator, AwardList::iterator);

namespace Fesl
{
// Returns the available awards, rebuilding them when empty while the client is connected.
// FUNCTION: 0x0043B8F0
void *FeslUnknown_00437630::PrimarySlot30()
{
    if (!FUN_0041E260())
        goto fail;
    if (FUN_0041E260()->GetConnectionState() == 5)
        goto success;
    if (FUN_0041E260()->GetConnectionState() != 4)
    {
    fail:
        return 0;
    }
success:
    if ((int)awards.Count() <= 0)
        FUN_0043B6F0();
    return &awards;
}
} // namespace Fesl

template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <>
AttributeVector::iterator eastl::lower_bound(AttributeVector::iterator, AttributeVector::iterator,
                                             const eastl::string &, AttributeMap::value_compare);
template <> AttributeVector::iterator AttributeVector::insert(AttributeVector::iterator, const Attribute &);

// Inserts an attribute only when its key is absent.
// FUNCTION: 0x0043BFD0 eastl::vector_map<eastl::basic_string<char>, eastl::basic_string<char>>::insert
template <> AttributeMap::insert_return_type AttributeMap::insert(const value_type &value)
{
    iterator last;
    iterator node;
    {
        AttributeMap *__restrict range = this;
        last = range->end();
        node = eastl::lower_bound(range->begin(), last, value.first, mValueCompare);
    }
    if (node != last && !mValueCompare(value, *node))
        return insert_return_type(node, false);
    return insert_return_type(base_type::insert(node, value), true);
}
