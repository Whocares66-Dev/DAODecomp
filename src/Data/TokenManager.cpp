// The original translation unit of the object 0x005C5F70..0x005C81D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).
// No project PCH here: inline functions from a precompiled header are listed after this unit's own functions
// and defer every caller by a pass; the exe's order has them at their definitions (dev/compiler_tips.md,
// "Function emission order inside an object").

#include "SmartData/TokenManager.h"
#include "SmartData/Attribute.h"
#include "SmartData/MemberIterator.h"
#include <vector>
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenPath.h"
#include "SmartData/IAttribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

ECBase::ECString SmartData::TokenManager::s_name(L"TokenManager");

SmartData::TokenManager *g_tokenManager;

template __declspec(noinline) void ECBase::PoolString::reserve(ECBase::PoolString::size_type);

#include <string.h>
#include "SmartData/TokenStringObserver.h"
#include "Messages/Observer.h"
#include "SmartData/TokenStringReplacer.h"

extern unsigned char g_tokenStringObserverFlag;

// Removing a pointer element does not throw. VC8 keeps only the base's unwind
// state in the destructor.
template <> void __declspec(nothrow) ECBase::ECDynArray<void *>::RemoveValue(void *const &);

typedef std::vector<SmartData::IAttribute *> AttributePointers;

typedef std::vector<SmartData::TokenPath> TokenPaths;

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *> TokenRoots;

typedef SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup> ObjectAttribute;
template <> ECBase::ECString SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::GetText();

typedef SmartData::Attribute<TokenRoots, SmartData::NamedMemberLookup> RootAttribute;

#include <sstream>
#include "SmartData/AttributeFormatters.h"
#include "AbilityInstance.h"
#include "SmartData/TokenStringNotifier.h"
#include "Messages/Message.h"

namespace Messages
{
bool Send(Message *message, MessageReceiver *receiver);

} // namespace Messages

namespace SmartData
{
class NullAttribute;

extern NullAttribute g_nullAttribute;

} // namespace SmartData
extern ECBase::ECString g_emptyString;

#include <stddef.h>

namespace
{
typedef SmartData::TokenStringReplacer StdLayoutClass0;

typedef char StdOffset0_text[offsetof(StdLayoutClass0, text) == 0x14 ? 1 : -1];

typedef char StdOffset0_resolved[offsetof(StdLayoutClass0, resolved) == 0x30 ? 1 : -1];

typedef char StdOffset0_singlePath[offsetof(StdLayoutClass0, singlePath) == 0x32 ? 1 : -1];

typedef char StdOffset0_pad33[offsetof(StdLayoutClass0, pad_0033) == 0x33 ? 1 : -1];

typedef char StdOffset0_finalAttribute[offsetof(StdLayoutClass0, finalAttribute) == 0x34 ? 1 : -1];

typedef char StdOffset0_reserved38[offsetof(StdLayoutClass0, reserved38) == 0x38 ? 1 : -1];

typedef char StdOffset0_text44[offsetof(StdLayoutClass0, text44) == 0x44 ? 1 : -1];

} // namespace
// From src/Data/0x005C5F70_SmartData_TokenManager_SetRoot.cpp
// FUNCTION: 0x005C5F70
void SmartData::TokenManager::SetRoot(unsigned int key, void *attribute)
{
    tokens.AddMember(key, attribute);
}

// From src/Data/0x005C5F80_SmartData_TokenManager_RemoveRoot.cpp
// FUNCTION: 0x005C5F80
void SmartData::TokenManager::RemoveRoot(unsigned int key)
{
    tokens.RemoveMember(key);
}

// From src/Data/0x005C5F90_SmartData_TokenManager_FindRoot.cpp
// FUNCTION: 0x005C5F90
void *SmartData::TokenManager::FindRoot(unsigned int key)
{
    return static_cast<IAttribute &>(tokens).CallVirtualSlot0(key);
}

// FUNCTION: 0x005C5FA0 std::vector<SmartData::TokenPath>::size

// From src/Data/0x005C6030_SmartData_TokenPath_operator.cpp
// FUNCTION: 0x005C6030
SmartData::TokenPath &SmartData::TokenPath::operator=(const TokenPath &other)
{
    text = other.text;
    for (int i = 0; i < 9; ++i)
    {
        segs[i][0] = other.segs[i][0];
        segs[i][1] = other.segs[i][1];
    }
    for (int i = 0; i < 9; ++i)
    {
        hashes[i] = other.hashes[i];
    }
    count = other.count;
    return *this;
}

// From src/Data/0x005C6230_SmartData_TokenManager_GetObject.cpp
// FUNCTION: 0x005C6230
SmartData::SmartObject *SmartData::TokenManager::GetObject(unsigned int key)
{
    return ((Attribute<SmartObject *, PointerMemberLookup> *)FindRoot(key))->Get();
}

// FUNCTION: 0x005C6250 SmartData::Attribute<SmartData::SmartObject*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005C62A0 SmartData::Attribute<SmartData::SmartObject*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// From src/Data/0x005C63F0_SmartData_TokenPath_GetSegment.cpp
// FUNCTION: 0x005C63F0
ECBase::ECString SmartData::TokenPath::GetSegment(unsigned index)
{
    return ECBase::ECString(text.c_str() + segs[index][0], (unsigned)segs[index][1]);
}

static __forceinline void **GetObserverSlot(std::vector<void *> &observers, unsigned index)
{
    if (index < observers.size())
    {
        return &observers[index];
    }
    return 0;
}

// FUNCTION: 0x005C6430
void SmartData::TokenStringObserver::UpdateAll(float dt)
{
    if (s_updateEnabled)
    {
        for (unsigned index = 0; index < s_all.size(); ++index)
        {
            static_cast<TokenStringObserver *>(*GetObserverSlot(s_all, index))->Update(dt);
        }
    }
}

// FUNCTION: 0x005C6550
unsigned int SmartData::TokenManager::FindKeyOfObject(void *object)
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

// From src/Data/0x005C6650_SmartData_TokenManager_SetObject.cpp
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
        Attribute<SmartObject *, PointerMemberLookup> *root =
            (Attribute<SmartObject *, PointerMemberLookup> *)*tokens.GetValueAddressForChange()->Find(hash);
        root->Set(object);
        return;
    }
    SetRoot(hash, new Attribute<SmartObject *, PointerMemberLookup>(object));
}

// From src/Data/0x005C6710_SmartData_TokenManager_ClearObject.cpp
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

inline __declspec(noinline) TokenRoots *RootAttribute::GetValueAddress()
{
    return &this->value;
}

// From src/Data/0x005C6750_SmartData_TokenManager_SetPlaceholderObject.cpp
// FUNCTION: 0x005C6750
void SmartData::TokenManager::SetPlaceholderObject(unsigned int key)
{
    SetObject(key, &placeholder);
}

ECBase::ECString SmartData::TokenManager::s_openBracket(L"[");

ECBase::ECString SmartData::TokenManager::s_closeBracket(L"]");

// FUNCTION: 0x005C6BD0 std::vector<SmartData::TokenPath>::push_back

// FUNCTION: 0x005C6C80
SmartData::IAttribute *SmartData::TokenManager::ResolvePath(const TokenPath &path, std::vector<IAttribute *> *trail)
{
    IAttribute *current = 0;
    if ((int)path.count > 0)
    {
        for (unsigned int i = 0; i < lookups.InlineSize(); ++i)
        {
            unsigned int key = path.hashes[0];
            current = (IAttribute *)lookups[i]->CallVirtualSlot0(key);
            if (current && current != &g_nullAttribute)
                break;
        }
        if (current && current != &g_nullAttribute)
        {
            for (int i = 1; i < (int)path.count; ++i)
            {
                if (!current || current == &g_nullAttribute)
                    break;
                if (trail)
                    trail->push_back(current);
                if (current->vf20())
                {
                    const unsigned int *keys = path.hashes;
                    unsigned int key = keys[i];
                    current = (IAttribute *)current->CallVirtualSlot0(key);
                }
                else
                {
                    current = (IAttribute *)current->CallVirtualSlot0(
                        current->GetMemberId(&const_cast<TokenPath &>(path).GetSegment(i)));
                }
            }
        }
        else
        {
            SetPlaceholderObject(path.hashes[0]);
            unsigned int rootKey = path.hashes[0];
            IAttribute *root = (IAttribute *)FindRoot(rootKey);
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

// From src/Data/0x005C6E80_SmartData_TokenManager_Find.cpp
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

// From src/Data/0x005C6F20_SmartData_TokenManager_ListRootMemberNames.cpp
// FUNCTION: 0x005C6F20
void SmartData::TokenManager::ListRootMemberNames(ECBase::ECDynArray<ECBase::ECString> &names)
{
    for (unsigned int i = 0; i < lookups.size(); ++i)
    {
        for (MemberIterator it(lookups[i]); it.IsValid(); it.MoveNext())
        {
            ECBase::ECString *name = (ECBase::ECString *)it.GetName();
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

// From src/Data/0x005C7050_SmartData_TokenManager_ReplaceTokens.cpp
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

// The attribute text helper, emitted with its user GetTextInto 0x005C7450 below.
// FUNCTION: 0x005C7350 IntegerToECString

void EmitFreeFunctionAttrGetTexts(void *p);

// From src/Data/0x005C7440_SmartData_TokenManager_GetName.cpp
// FUNCTION: 0x005C7440
const ECBase::ECString *SmartData::TokenManager::GetName()
{
    return &s_name;
}

// FUNCTION: 0x005C7450
template <>
void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetTextInto(void *out)
{
    IntegerToECString((int)Get(), (ECBase::ECString *)out);
    return out;
}

// From src/Data/0x005C7470_SmartData_TokenManager_TokenManager.cpp
// FUNCTION: 0x005C7470
SmartData::TokenManager::TokenManager()
    : tokens(ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >()), lookups(0)
{
    lookups.push_back(&tokens);
}

// FUNCTION: 0x005C7550
void SmartData::TokenStringObserver::OnNotify(void *attribute)
{
    dirty = true;
    if (singlePath && attribute != finalAttribute)
    {
        finalAttribute = 0;
        resolved = false;
        dirty = true;
    }
}

// FUNCTION: 0x005C7580
void SmartData::TokenStringObserver::OnNotifierDestroyed(void *attribute)
{
    StopObservingAll();
    resolved = false;
    dirty = true;
    g_tokenStringObserverFlag = 1;
}

// From src/Data/0x005C75A0_SmartData_TokenStringNotifier_Notify.cpp
// FUNCTION: 0x005C75A0
void SmartData::TokenStringNotifier::UpdateValue()
{
    Messages::Send(notificationMessage, notificationReceiver);
}

// FUNCTION: 0x005C7660
SmartData::TokenStringObserver::~TokenStringObserver()
{
    void *observer = this;
    s_all.RemoveValue(observer);
    g_tokenStringObserverFlag = 1;
}

// From
// src/Data/0x005C76E0_SmartData_TokenStringNotifier_TokenStringNotifier.cpp
// FUNCTION: 0x005C76E0
SmartData::TokenStringNotifier::~TokenStringNotifier()
{
    delete notificationMessage;
}

// FUNCTION: 0x005C7860 ECBase::ECDynArray<SmartData::TokenPath>::~ECDynArray

// FUNCTION: 0x005C7A20
SmartData::TokenStringObserver::TokenStringObserver(void *path, float delayTime)
    : Messages::Observer(), text(*static_cast<const ECBase::ECString *>(path))
{
    delay = delayTime;
    elapsed = 0.0f;
    resolved = false;
    dirty = false;
    finalAttribute = 0;
    reserved38 = -1;
    singlePath = true;
    path = this;
    s_all.push_back(path);
    g_tokenStringObserverFlag = 1;
}

// FUNCTION: 0x005C7AC0
void SmartData::TokenStringObserver::Resolve(Messages::Observable *skipOwner)
{
    if (s_updateEnabled)
    {
        StopObservingAll();
        ECBase::ECDynArray<IAttribute *> trail(0);
        if (singlePath)
        {
            finalAttribute = TokenManager::Get()->ResolvePath(TokenPath(text, '.'), &trail);
        }
        else
        {
            ECBase::ECDynArray<TokenPath> paths(0);
            TokenManager::Get()->ReplaceTokens(text, &paths);
            for (unsigned i = 0; i < paths.size(); ++i)
                TokenManager::Get()->Resolve(paths[i], &trail);
        }

        bool failed = false;
        for (unsigned i = 0; i < trail.size(); ++i)
        {
            if (!trail[i] || trail[i] == &g_nullAttribute)
            {
                failed = true;
                break;
            }
            Messages::Observable *owner = trail[i]->GetObservable();
            if (owner && owner != skipOwner)
                Observe(owner);
        }
        resolved = !failed;
        UpdateValue();
    }
}

// From
// src/Data/0x005C7CB0_SmartData_TokenStringNotifier_TokenStringNotifier.cpp
// FUNCTION: 0x005C7CB0
SmartData::TokenStringNotifier::TokenStringNotifier(void *path, void *message, void *receiver)
    : TokenStringObserver(path, 0.0f)
{
    notificationMessage = static_cast<Messages::Message *>(message);
    notificationReceiver = static_cast<Messages::MessageReceiver *>(receiver);
}

// FUNCTION: 0x005C7CE0
void SmartData::TokenStringObserver::Refresh()
{
    Resolve(0);
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SmartData::TokenStringObserver::UpdateValue()
{
}

// FUNCTION: 0x005C7CF0
void SmartData::TokenStringObserver::Update(float dt)
{
    if (!s_updateEnabled || !dirty)
    {
        return;
    }
    float zero = 0.0f;
    if (delay > zero)
    {
        elapsed = elapsed + dt;
        if (!(delay <= elapsed))
        {
            return;
        }
        elapsed = zero;
    }
    if (!resolved)
    {
        Resolve(0);
        dirty = false;
        return;
    }
    UpdateValue();
    dirty = false;
}

// From src/Data/0x005C7D60_SmartData_MemberIterator_MemberIterator.cpp
// FUNCTION: 0x005C7D60
SmartData::MemberIterator::MemberIterator(void *owner)
{
    this->owner = owner;
    current = owner ? (MemberIteratorNode *)((SmartData::IAttribute *)owner)->CreateMemberIterator() : 0;
}

// From src/Data/0x005C7D90_SmartData_MemberIterator_MemberIterator.cpp
// FUNCTION: 0x005C7D90
SmartData::MemberIterator::~MemberIterator()
{
    delete current;
}

// From src/Data/0x005C7DB0_SmartData_MemberIterator_MoveNext.cpp
// FUNCTION: 0x005C7DB0
void SmartData::MemberIterator::MoveNext()
{
    if (current != 0)
    {
        current->Advance();
    }
}

// From src/Data/0x005C7DD0_SmartData_MemberIterator_IsValid.cpp
// FUNCTION: 0x005C7DD0
bool SmartData::MemberIterator::IsValid()
{
    if (current != 0)
        return current->Slot2();
    return false;
}

// From src/Data/0x005C7DF0_SmartData_MemberIterator_GetKey.cpp
// FUNCTION: 0x005C7DF0
unsigned int SmartData::MemberIterator::GetKey()
{
    if (current != 0)
        return current->GetKey();
    return 0;
}

// From src/Data/0x005C7E10_SmartData_MemberIterator_GetValue.cpp
// FUNCTION: 0x005C7E10
void *SmartData::MemberIterator::GetValue()
{
    if (current != 0)
    {
        void *v = current->GetValue();
        if (v != 0)
        {
            return v;
        }
    }
    return &g_nullAttribute;
}

// From src/Data/0x005C7E50_SmartData_MemberIterator_GetName.cpp
// FUNCTION: 0x005C7E50
void *SmartData::MemberIterator::GetName()
{
    if (owner != 0)
    {
        return static_cast<MemberIteratorNode *>(owner)->GetNameForKey(GetKey());
    }
    return &g_emptyString;
}

// From
// src/Data/0x005C7E80_SmartData_TokenStringReplacer_TokenStringReplacer.cpp
// FUNCTION: 0x005C7E80
SmartData::TokenStringReplacer::TokenStringReplacer(void *path, float period) : TokenStringObserver(path, period)
{
}

// From
// src/Data/0x005C7EF0_SmartData_TokenStringReplacer_TokenStringReplacer.cpp
// FUNCTION: 0x005C7EF0
SmartData::TokenStringReplacer::~TokenStringReplacer()
{
}

// From src/Data/0x005C7F50_SmartData_TokenStringReplacer_RefreshText.cpp
// FUNCTION: 0x005C7F50
void SmartData::TokenStringReplacer::RefreshText()
{
    if (finalAttribute != 0 && finalAttribute != (IAttribute *)&g_nullAttribute)
    {
        finalAttribute->GetTextInto(&text44);
        OnTokenChanged(&text44);
        return;
    }
    text44.Assign(L"");
    OnTokenChanged(&text44);
}

// From
// src/Data/0x005C7FC0_SmartData_TokenStringReplacer_RefreshEmbeddedText.cpp
// FUNCTION: 0x005C7FC0
void SmartData::TokenStringReplacer::RefreshEmbeddedText(std::vector<TokenPath> *paths)
{
    text44 = TokenManager::Get()->ReplaceTokens(text, paths);
    OnTokenChanged(&text44);
}

// From src/Data/0x005C8050_SmartData_TokenStringReplacer_UpdateValue.cpp
// FUNCTION: 0x005C8050
void SmartData::TokenStringReplacer::UpdateValue()
{
    if (singlePath != 0)
    {
        RefreshText();
        return;
    }
    RefreshEmbeddedText(0);
}

// From src/Data/0x005C8070_SmartData_TokenPath_SplitText.cpp
// FUNCTION: 0x005C8070
void SmartData::TokenPath::SplitText(ECBase::ECString *source, unsigned short sep, void *pairs, void *count)
{
    ECBase::ECString *s = source;
    int (*segments)[2] = static_cast<int (*)[2]>(pairs);
    int *c = (int *)count;
    unsigned pos = 0;
    unsigned found = s->find(sep, 0);
    while (found != 0xffffffff)
    {
        if (pos < found)
        {
            int n = *c;
            if (n < 9)
            {
                const int pair[2] = {pos, found - pos};
                memcpy(segments[n], pair, sizeof(pair));
                *c += 1;
            }
        }
        pos = found + 1;
        found = s->find(sep, pos);
    }
    unsigned end = s->size();
    if (pos < end)
    {
        int n = *c;
        if (n < 9)
        {
            segments[n][0] = pos;
            segments[n][1] = end - pos;
            *c += 1;
        }
    }
}

// From src/Data/0x005C80F0_SmartData_TokenPath_TokenPath.cpp
// FUNCTION: 0x005C80F0
SmartData::TokenPath::TokenPath(const ECBase::ECString &path, int separatorMode) : text(path)
{
    int i = 0;
    count = 0;
    SplitText(&text, (unsigned short)separatorMode, segs, &count);
    if ((int)count > 0)
    {
        unsigned *puVar3 = hashes;
        int *piVar5 = &segs[0][1];
        do
        {
            unsigned start = (unsigned)piVar5[-1];
            const wchar_t *data;
            if (start <= text.size())
                data = &text[start];
            else
                data = &text[text.size()];
            unsigned v = Crc32Wide(data, *piVar5);
            *puVar3 = v;
            i = i + 1;
            puVar3 = puVar3 + 1;
            piVar5 = piVar5 + 2;
        } while (i < (int)count);
    }
}
