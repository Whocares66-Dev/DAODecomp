// The original translation unit of the object 0x005C5F70..0x005C81D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SmartData/TokenManager.h"
#include "SmartData/Attribute.h"
#include "SmartData/MemberIterator.h"
#include <limits>
#include <vector>
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenPath.h"
#include "SmartData/IAttribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <string.h>
#include "SmartData/TokenStringObserver.h"
#include "Messages/Observer.h"
#include <sstream>
#include "SmartData/AttributeFormatters.h"
#include "AbilityInstance.h"

ECBase::ECString SmartData::TokenManager::s_openBracket(L"[");
ECBase::ECString SmartData::TokenManager::s_closeBracket(L"]");
ECBase::ECString SmartData::TokenManager::s_name(L"TokenManager");

float DAT_00c32620 = std::numeric_limits<float>::infinity();
double DAT_00c32618 = std::numeric_limits<double>::infinity();

SmartData::TokenManager *g_tokenManager;

template __declspec(noinline) void ECBase::PoolString::reserve(ECBase::PoolString::size_type);

typedef std::vector<SmartData::IAttribute *> AttributePointers;

typedef std::vector<SmartData::TokenPath> TokenPaths;

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *> TokenRoots;

typedef SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup> ObjectAttribute;

typedef SmartData::Attribute<TokenRoots, SmartData::NamedMemberLookup> RootAttribute;

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x005C5F70
void SmartData::TokenManager::SetRoot(unsigned int key, IAttribute *attribute)
{
    tokens.AddMember(key, attribute);
}

// FUNCTION: 0x005C5F80
void SmartData::TokenManager::RemoveRoot(unsigned int key)
{
    tokens.RemoveMember(key);
}

// FUNCTION: 0x005C5F90
SmartData::IAttribute *SmartData::TokenManager::FindRoot(unsigned int key)
{
    return static_cast<IAttribute *>(static_cast<IAttribute &>(tokens).CallVirtualSlot0(key));
}

// FUNCTION: 0x005C5FA0 std::vector<SmartData::TokenPath>::size

// FUNCTION: 0x005C6030
SmartData::TokenPath &SmartData::TokenPath::operator=(const TokenPath &other)
{
    text = other.text;
    for (int i = 0; i < 9; ++i)
    {
        segs[i] = other.segs[i];
    }
    for (int i = 0; i < 9; ++i)
    {
        hashes[i] = other.hashes[i];
    }
    count = other.count;
    return *this;
}

// FUNCTION: 0x005C6230
SmartData::SmartObject *SmartData::TokenManager::GetObject(unsigned int key)
{
    return static_cast<Attribute<SmartObject *, PointerMemberLookup> *>(FindRoot(key))->Get();
}

// FUNCTION: 0x005C6250 SmartData::Attribute<SmartData::SmartObject*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005C6280 SmartData::Attribute<SmartData::SmartObject*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTypeTag

// FUNCTION: 0x005C6290 [thunk]:SmartData::Attribute<SmartData::SmartObject*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'

// FUNCTION: 0x005C62A0 SmartData::Attribute<SmartData::SmartObject*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x005C6300 SmartData::Attribute<SmartData::SmartObject*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'

// FUNCTION: 0x005C63F0
ECBase::ECString SmartData::TokenPath::GetSegment(unsigned index) const
{
    return ECBase::ECString(text.c_str() + segs[index].offset, segs[index].length);
}

static inline SmartData::TokenStringObserver **GetObserverSlot(std::vector<SmartData::TokenStringObserver *> &observers,
                                                               unsigned index)
{
    if (index < observers.size())
    {
        return &observers[index];
    }
    return 0;
}

// FUNCTION: 0x005C6430
void SmartData::TokenManager::UpdateAll(float dt)
{
    if (TokenStringObserver::s_updateEnabled)
    {
        for (unsigned index = 0; index < TokenStringObserver::s_all.size(); ++index)
        {
            (*GetObserverSlot(TokenStringObserver::s_all, index))->Update(dt);
        }
    }
}

inline __declspec(noinline) TokenRoots *RootAttribute::GetValueAddress()
{
    return &this->value;
}

// FUNCTION: 0x005C6550
unsigned int SmartData::TokenManager::FindKeyOfObject(SmartObject *object)
{
    TokenRoots *roots = tokens.GetValueAddress();
    TokenRoots::Cursor pos = roots->First();
    while (pos.second)
    {
        if (static_cast<ObjectAttribute *>(roots->GetValue(pos))->Get() == object)
            return roots->GetKey(pos);
        tokens.GetValueAddress()->Next(pos);
    }
    return 0xffffffffu;
}

// FUNCTION: 0x005C6650
void SmartData::TokenManager::SetObject(unsigned int hash, SmartObject *object)
{
    typedef ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > Roots;
    Roots *roots = tokens.GetValueAddress();
    bool present = false;
    if (!roots->empty())
    {
        Roots::iterator last = roots->end();
        // VC8 stdext::_Hash::lower_bound(hash) searches only `hash`'s bucket and returns end() when absent.
        Roots::iterator found = roots->lower_bound(hash);
        if (found != last)
            present = true;
    }
    if (present)
    {
        ObjectAttribute *root = static_cast<ObjectAttribute *>(*tokens.GetValueAddressForChange()->Find(hash));
        root->Set(object);
        return;
    }
    SetRoot(hash, new Attribute<SmartObject *, PointerMemberLookup>(object));
}

// FUNCTION: 0x005C6710
void SmartData::TokenManager::ClearObject(unsigned int hash)
{
    IAttribute *object = *tokens.GetValueAddress()->Find(hash);
    if (object != 0)
    {
        RemoveRoot(hash);
        delete object;
    }
}

// FUNCTION: 0x005C6750
void SmartData::TokenManager::SetPlaceholderObject(unsigned int key)
{
    SetObject(key, &placeholder);
}

// FUNCTION: 0x005C6BD0 std::vector<SmartData::TokenPath>::push_back

// FUNCTION: 0x005C6C80
SmartData::IAttribute *SmartData::TokenManager::ResolvePath(const TokenPath &path, std::vector<IAttribute *> *trail)
{
    IAttribute *current = 0;
    if (path.count > 0)
    {
        for (unsigned int i = 0; i < lookups.InlineSize(); ++i)
        {
            unsigned int key = path.hashes[0];
            current = static_cast<IAttribute *>(lookups[i]->CallVirtualSlot0(key));
            if (current && current != &g_nullAttribute)
                break;
        }
        if (current && current != &g_nullAttribute)
        {
            for (int i = 1; i < path.count; ++i)
            {
                if (!current || current == &g_nullAttribute)
                    break;
                if (trail)
                    trail->push_back(current);
                if (current->vf20())
                {
                    const unsigned int *keys = path.hashes;
                    unsigned int key = keys[i];
                    current = static_cast<IAttribute *>(current->CallVirtualSlot0(key));
                }
                else
                {
                    current = current->FindMemberByName(path.GetSegment(i));
                }
            }
        }
        else
        {
            SetPlaceholderObject(path.hashes[0]);
            unsigned int rootKey = path.hashes[0];
            IAttribute *root = FindRoot(rootKey);
            if (trail)
                trail->push_back(root);
        }
        if (trail)
        {
            trail->push_back(current);
        }
    }
    return current;
}

// FUNCTION: 0x005C6E80
SmartData::IAttribute *SmartData::TokenManager::Find(const ECBase::ECString &path, std::vector<IAttribute *> *trail)
{
    return ResolvePath(TokenPath(path, 0x2e), trail);
}

// FUNCTION: 0x005C6F10
SmartData::IAttribute *SmartData::TokenManager::Resolve(const TokenPath &path, std::vector<IAttribute *> *trail)
{
    return ResolvePath(path, trail);
}

// FUNCTION: 0x005C6F20
void SmartData::TokenManager::ListRootMemberNames(ECBase::ECDynArray<ECBase::ECString> &names)
{
    for (unsigned int i = 0; i < lookups.size(); ++i)
    {
        for (MemberIterator it(lookups[i]); it.IsValid(); it.MoveNext())
        {
            ECBase::ECString *name = it.GetName();
            names.push_back(*name);
        }
    }
}

// FUNCTION: 0x005C7000
ECBase::ECString SmartData::TokenManager::GetTokenText(const TokenPath &tokenPath)
{
    IAttribute *attribute = ResolvePath(tokenPath, 0);
    if (attribute != 0 && attribute != &g_nullAttribute)
    {
        return attribute->GetText();
    }
    return tokenPath.text + L'?';
}

// FUNCTION: 0x005C7050
ECBase::ECString SmartData::TokenManager::ReplaceTokens(const ECBase::ECString &text,
                                                        std::vector<TokenPath> *outTokenPaths)
{
    ECBase::ECString s(text);
    unsigned searchPos = 0;
    unsigned pos;
    while ((pos = s.find(s_openBracket, searchPos)) != 0xffffffff)
    {
        unsigned start = pos + s_openBracket.size();
        unsigned close = s.find(s_closeBracket, start);
        if (close == 0xffffffff)
            return s;
        unsigned after = close + s_closeBracket.size();
        ECBase::ECString name = s.CheckedSubstring(start, close - start);
        ECBase::ECString value = GetTokenText(TokenPath(name, 0x2e));
        ECBase::ECString result;
        result.reserve(s.size());
        result.append(s.Left(pos));
        result.append(value);
        result.append(s.Right(s.size() - after));
        if (outTokenPaths != 0)
        {
            outTokenPaths->push_back(TokenPath(name, 0x2e));
        }
        s = result;
        searchPos = pos + value.size();
    }
    return s;
}

// FUNCTION: 0x005C7350 IntegerToECString<SmartData::SmartObject *>

// FUNCTION: 0x005C7440
const ECBase::ECString *SmartData::TokenManager::GetName()
{
    return &s_name;
}

// FUNCTION: 0x005C7450 SmartData::Attribute<SmartData::SmartObject *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x005C7470
SmartData::TokenManager::TokenManager()
    : tokens(ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >()), lookups(0)
{
    lookups.push_back(&tokens);
}

// FUNCTION: 0x00AD0040 `dynamic initializer for 'SmartData::TokenManager::s_openBracket''
// FUNCTION: 0x00AD0060 `dynamic initializer for 'SmartData::TokenManager::s_closeBracket''
// FUNCTION: 0x00AD0080 `dynamic initializer for 'SmartData::TokenManager::s_name''
// FUNCTION: 0x00AD00A0 `dynamic initializer for 'DAT_00c32620''
// FUNCTION: 0x00AD00B0 `dynamic initializer for 'DAT_00c32618''
// FUNCTION: 0x00AD62D0 `dynamic atexit destructor for 'SmartData::TokenManager::s_openBracket''
// FUNCTION: 0x00AD62E0 `dynamic atexit destructor for 'SmartData::TokenManager::s_closeBracket''
// FUNCTION: 0x00AD62F0 `dynamic atexit destructor for 'SmartData::TokenManager::s_name''
