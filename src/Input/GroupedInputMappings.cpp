// The original translation unit of the object 0x00892790..0x00895EB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py). InputBinding/Input (0x00891090..0x00892670) lives in src/Input/InputBinding.cpp.

#include "PCH/CorePCH.h"
#include "Input.h"
#include "Eclipse/GroupedInputMappings.h"
#include "InputWord.h"
#include "InputMapper.h"
#include "DisableKeyRemappingMessage.h"
#include "EclipseGame.h"
#include "EnableKeyRemappingMessage.h"
#include "IniFile.h"
#include "RawInputMessage.h"
#include "MessageRegistry.h"
#include "OnlineFeatures.h"
#include "SmartData/TokenManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MapWithDescriptor.h"

extern Input *g_input;

Messages::ClassInfo Eclipse::GroupedInputMappings::s_classInfo = {-1, 0};

Eclipse::GroupedInputMappings *g_groupedInputMappings;

using namespace ECBase;

// FUNCTION: 0x00892790
// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass 0x00895310.
inline Messages::ClassInfo *Eclipse::GroupedInputMappings::StaticClassInfo(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

// FUNCTION: 0x008927F0
ECBase::ECString Eclipse::GroupedInputMappings::GroupedInputs::GetName()
{
    return name;
}

// FUNCTION: 0x00892820
void Eclipse::GroupedInputMappings::AddMapperEntry(const InputWord &key, const InputWord &state,
                                                   const ECBase::ECString &text, const bool &flag)
{
    InputMapper::Get()->AddEntry(&key, &state, &text, &flag);
}

namespace
{
enum DeviceType
{
    KeyboardDevice = 0x10000000,
    MouseDevice = 0x20000000,
    AxisDevice = 0x30000000,
    GamepadDevice = 0x40000000
};
enum Modifier
{
    Shift = 0x100000,
    Control = 0x200000,
    Alt = 0x400000
};
enum
{
    ModifierCount = 8
};

// VC8 expands all eight masks for each device. The first key selects the
// device for both bindings, and pairs build the second key first.
template <int I, bool Pair>
static __forceinline void BindVariants(int device, const InputWord &firstKey, const InputWord *secondKey,
                                       const int &input)
{
    static const unsigned int modifierMasks[ModifierCount] = {
        0, Shift, Alt, Control, Shift | Alt, Control | Alt, Shift | Control, Shift | Control | Alt};

    const bool mouse = I < ModifierCount;
    unsigned int firstMask, firstCode, secondMask, secondCode;
    InputWord firstWord, firstBinding, secondWord, secondBinding;
    if (device == (mouse ? MouseDevice : KeyboardDevice))
    {
        if (Pair)
        {
            secondMask = modifierMasks[I % ModifierCount];
            secondCode = secondKey->GetCode();
            secondBinding.CopyDword(mouse ? secondWord.MakeMouse(secondCode, secondMask)
                                          : secondWord.MakeKeyboard(secondCode, secondMask));
        }
        firstMask = modifierMasks[I % ModifierCount];
        firstCode = firstKey.GetCode();
        firstBinding.CopyDword(mouse ? firstWord.MakeMouse(firstCode, firstMask)
                                     : firstWord.MakeKeyboard(firstCode, firstMask));
        if (Pair)
            Input::Get()->AppendBindingPair(&firstBinding, &secondBinding, &input);
        else
            Input::Get()->AppendBinding(&firstBinding, &input);
    }
    BindVariants<I + 1, Pair>(device, firstKey, secondKey, input);
}

template <> inline void BindVariants<2 * ModifierCount, false>(int, const InputWord &, const InputWord *, const int &)
{
}

template <> inline void BindVariants<2 * ModifierCount, true>(int, const InputWord &, const InputWord *, const int &)
{
}
} // namespace

// FUNCTION: 0x00892850
void Eclipse::GroupedInputMappings::BindWithModifierVariants(const InputWord &key, const int &input, bool withModifiers)
{
    if (withModifiers)
    {
        const int deviceBits = key.value & 0xf0000000;
        switch (deviceBits)
        {
        case KeyboardDevice:
        case MouseDevice:
            BindVariants<0, false>(deviceBits, key, 0, input);
            return;
        case AxisDevice:
        case GamepadDevice:
            Input::Get()->AppendBinding(&key, &input);
            return;
        }
        return;
    }
    Input::Get()->AppendBinding(&key, &input);
}

// FUNCTION: 0x00892DC0
void Eclipse::GroupedInputMappings::BindPairWithModifierVariants(const InputWord &firstKey, const InputWord &secondKey,
                                                                 const int &input, bool withModifiers)
{
    if (withModifiers)
    {
        const int deviceBits = firstKey.value & 0xf0000000;
        switch (deviceBits)
        {
        case KeyboardDevice:
        case MouseDevice:
            BindVariants<0, true>(deviceBits, firstKey, &secondKey, input);
            return;
        case AxisDevice:
        case GamepadDevice:
            Input::Get()->AppendBindingPair(&firstKey, &secondKey, &input);
            return;
        }
        return;
    }
    Input::Get()->AppendBindingPair(&firstKey, &secondKey, &input);
}

// FUNCTION: 0x008937D0
void Eclipse::GroupedInputMappings::AddBinding(const InputWord &key, const int &input)
{
    Input::Get()->AppendBinding(&key, &input);
}

// FUNCTION: 0x008937F0
void Eclipse::GroupedInputMappings::AddBindingPair(const InputWord &key1, const InputWord &key2, const int &input)
{
    Input::Get()->AppendBindingPair(&key1, &key2, &input);
}

// FUNCTION: 0x00893810
InputWord *Eclipse::GroupedInputMappings::GroupedInputs::GetKeyWord(InputWord *out, int slot)
{
    if (slot == 0)
    {
        *out = keyWord0;
        return out;
    }
    *out = keyWord1;
    return out;
}

// FUNCTION: 0x00893840
bool Eclipse::GroupedInputMappings::GroupedInputs::IsKeyValid(InputWord *key)
{
    bool ok = !anyMappingValid;
    unsigned int i = 0;
    for (; i < firstKeyMappings.size(); i++)
    {
        unsigned char r;
        if (firstKeyMappings[i].isMapper)
        {
            r = InputMapper::Get()->IsKeyValidForEntry(firstKeyMappings[i].mappingIndex, key);
        }
        else
        {
            r = Input::Get()->IsKeyValidForBinding(&firstKeyMappings[i].inputIndex, key);
        }
        if (anyMappingValid)
        {
            ok = ok || r;
        }
        else
        {
            ok = ok && r;
        }
    }
    i = 0;
    for (; i < secondKeyMappings.size(); i++)
    {
        unsigned char r;
        if (secondKeyMappings[i].isMapper)
        {
            r = InputMapper::Get()->IsKeyValidForEntry(secondKeyMappings[i].mappingIndex, key);
        }
        else
        {
            r = Input::Get()->IsKeyValidForBinding(&secondKeyMappings[i].inputIndex, key);
        }
        if (anyMappingValid)
        {
            ok = ok || r;
        }
        else
        {
            ok = ok && r;
        }
    }
    return ok;
}

// FUNCTION: 0x00893A40
void Eclipse::GroupedInputMappings::GroupedInputs::SetKey(const InputWord &word, int slot)
{
    keysToSave |= 1u << slot;
    ECBase::ECDynArray<Mapping> *mappings = &firstKeyMappings;
    StringAttr *attr = &primaryMappedKey;
    InputWord *keyWord = &keyWord0;

    if (slot == 1)
    {
        mappings = &secondKeyMappings;
        attr = &secondaryMappedKey;
        keyWord = &keyWord1;
    }

    for (unsigned int i = 0; i < mappings->size(); ++i)
    {
        if ((*mappings)[i].isMapper)
        {
            InputMapper::Get()->SetMappingValue((*mappings)[i].mappingIndex, &word);
        }
        else
        {
            Input::Get()->Bind(&(*mappings)[i].inputIndex, &word);
        }
    }

    *keyWord = word;
    attr->Set(word.ToDisplayText());
}

// FUNCTION: 0x00893BA0
ECBase::ECString Eclipse::GroupedInputMappings::TakeKey(InputWord *key)
{
    ECBase::ECString result(L"");
    if (key->value == 0)
        return result;
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        unsigned int slot = 0;
        do
        {
            InputWord word;
            if (actions[i]->GetKeyWord(&word, slot)->value == key->value)
            {
                InputWord none;
                none.value = 0;
                actions[i]->SetKey(none, slot);
                result = actions[i]->GetName();
            }
            ++slot;
        } while (slot <= 1);
    }
    attrMap.NotifyObservers();
    return result;
}

// FUNCTION: 0x00893D70
void Eclipse::GroupedInputMappings::ClearKeys()
{
    unsigned int i = 0;
    while (i < actions.size())
    {
        InputWord none;
        none.value = 0;
        actions[i]->SetKey(none, 0);
        none.value = 0;
        actions[i]->SetKey(none, 1);
        ++i;
    }
    attrMap.NotifyObservers();
}

// FUNCTION: 0x00893E20 ECBase::ECDynArray<Eclipse::GroupedInputMappings::GroupedInputs *>::Back

// FUNCTION: 0x00893E80
Eclipse::GroupedInputMappings::GroupedInputs::~GroupedInputs()
{
    SmartData::IAttribute *attr = this;
    RemoveNamedMember(attr, L"Description");
    RemoveNamedMember(attr, L"PrimaryMappedKey");
    RemoveNamedMember(attr, L"SecondaryMappedKey");
    RemoveNamedMember(attr, L"RemappingPrimary");
    RemoveNamedMember(attr, L"RemappingSecondary");
}

// FUNCTION: 0x00894080 [thunk]:Eclipse::GroupedInputMappings::GroupedInputs::`vector deleting destructor'

// FUNCTION: 0x00894090 [thunk]:Eclipse::GroupedInputMappings::GroupedInputs::`vector deleting destructor'

// FUNCTION: 0x008940A0 [thunk]:Eclipse::GroupedInputMappings::GroupedInputs::`vector deleting destructor'

// FUNCTION: 0x008940B0 Eclipse::GroupedInputMappings::GroupedInputs::`scalar deleting destructor'

// FUNCTION: 0x008940D0 ECBase::ECDynArray<Eclipse::GroupedInputMappings::Mapping>::ECDynArray

// FUNCTION: 0x00894140
Eclipse::GroupedInputMappings::GroupedInputs::GroupedInputs(const ECBase::ECString &p, const LocString &text,
                                                            bool valid, bool hidden)
    : remappingPrimary(false), remappingSecondary(false), description(*text.GetText()),
      primaryMappedKey(ECBase::ECString()), secondaryMappedKey(ECBase::ECString()), firstKeyMappings(0),
      secondKeyMappings(0), keyWord0(InputWord::Unbound()), keyWord1(InputWord::Unbound()), anyMappingValid(valid),
      hiddenFromIni(hidden), name(p), keysToSave(0)
{
    description.Set(*text.GetText());
    RegisterNamedMember(this, L"Description", &description);
    RegisterNamedMember(this, L"PrimaryMappedKey", &primaryMappedKey);
    RegisterNamedMember(this, L"SecondaryMappedKey", &secondaryMappedKey);
    RegisterNamedMember(this, L"RemappingPrimary", &remappingPrimary);
    RegisterNamedMember(this, L"RemappingSecondary", &remappingSecondary);
}

// FUNCTION: 0x00894490
void Eclipse::GroupedInputMappings::GroupedInputs::AddMapperEntries(const unsigned int *first,
                                                                    const unsigned int *second)
{
    Mapping m;
    m.mappingIndex = *first;
    m.isMapper = true;
    firstKeyMappings.push_back(m);
    m.mappingIndex = *second;
    m.isMapper = true;
    secondKeyMappings.push_back(m);
}

// FUNCTION: 0x008944E0
void Eclipse::GroupedInputMappings::GroupedInputs::AddInputBindingEntries(const unsigned int *index0,
                                                                          const unsigned int *index1)
{
    Mapping m;
    m.inputIndex = *index0;
    m.isMapper = false;
    firstKeyMappings.push_back(m);
    m.inputIndex = *index1;
    m.isMapper = false;
    secondKeyMappings.push_back(m);
}

// From src/Input/0x00894530_Eclipse_GroupedInputMappings_AddAction.cpp

// FUNCTION: 0x00894530
void Eclipse::GroupedInputMappings::AddAction(const ECBase::ECString &key, const LocString &desc, bool valid,
                                              bool hidden)
{
    SmartData::IAttribute &members = attrMap;
    if (!members.HasMember(members.GetMemberId(&key)))
    {
        actions.Add(new GroupedInputs(key, desc, valid, hidden));
        SmartData::IAttribute *member = actions.Back();
        unsigned int crc = Crc32Wide(key.c_str(), key.size());
        members.AddMember(crc, member);
        members.SetMemberName(&key, crc);
    }
}

// FUNCTION: 0x00894630
Eclipse::GroupedInputMappings::GroupedInputs *Eclipse::GroupedInputMappings::GetAction(ECBase::ECString key)
{
    SmartData::IAttribute *attribute = &attrMap;
    if (!attribute->HasMember(attribute->GetMemberId(&key)))
    {
        AddAction(key, LocString(L"<<ERROR: Uninitialized Mapping Label>>"), false, false);
    }
    return dynamic_cast<GroupedInputs *>(attribute->FindMemberByName(key));
}

// FUNCTION: 0x00894710
ECBase::ECString *Eclipse::GroupedInputMappings::GetKeyText(const ECBase::ECString &name)
{
    GroupedInputs *g = GetAction(name);
    ECBase::ECString *p = g->primaryMappedKey.GetValueAddress();
    if (p->empty())
    {
        p = g->secondaryMappedKey.GetValueAddress();
        if (p->empty())
        {
            static ECBase::ECString s_noKeyMappedText(*LocString(0x61727).GetText());
            p = &s_noKeyMappedText;
        }
    }
    return p;
}

// FUNCTION: 0x008947F0
bool Eclipse::GroupedInputMappings::HandleMessage(const EnableKeyRemappingMessage &msg)
{
    const EnableKeyRemappingMessage *m = &msg;
    InputMapper::Get()->remapping = 1;
    name = m->name;
    if (m->bindingSlot == 0)
    {
        GetAction(name)->remappingPrimary.Set(true);
        return true;
    }
    if (m->bindingSlot == 1)
    {
        GetAction(name)->remappingSecondary.Set(true);
        return true;
    }
    return true;
}

// FUNCTION: 0x00894880
bool Eclipse::GroupedInputMappings::HandleMessage(const DisableKeyRemappingMessage &msg)
{
    GetAction(name)->remappingPrimary.Set(false);
    GetAction(name)->remappingSecondary.Set(false);
    InputMapper::Get()->remapping = 0;
    name.Assign(L"");
    return true;
}

// FUNCTION: 0x008948F0 MessageRegistry::RegisterHandler<Eclipse::GroupedInputMappings,EnableKeyRemappingMessage,{Eclipse::GroupedInputMappings::HandleMessage,0}>

// FUNCTION: 0x00894970 MessageRegistry::RegisterHandler<Eclipse::GroupedInputMappings,DisableKeyRemappingMessage,{Eclipse::GroupedInputMappings::HandleMessage,0}>

// From src/Input/0x008949F0_Eclipse_GroupedInputMappings_GroupedInputMappings.cpp
// FUNCTION: 0x008949F0
Eclipse::GroupedInputMappings::~GroupedInputMappings()
{
    SmartData::IAttribute *attr = this;
    RemoveNamedMember(attr, L"RemappingError");
    RemoveNamedMember(attr, L"Mappings");
    ClearTokenObject(L"InputMappings");
    attrMap.GetValueAddress()->clear();
    actions.DeleteAll(false);
}

// FUNCTION: 0x00894B70
inline Messages::ClassInfo *Eclipse::GroupedInputMappings::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00894B80 [thunk]:Eclipse::GroupedInputMappings::`vector deleting destructor'

// FUNCTION: 0x00894B90 [thunk]:Eclipse::GroupedInputMappings::`vector deleting destructor'

// FUNCTION: 0x00894BA0 [thunk]:Eclipse::GroupedInputMappings::`vector deleting destructor'

// FUNCTION: 0x00894BB0
void Eclipse::GroupedInputMappings::AddMapping(const ECBase::ECString &name, InputWord *state,
                                               const ECBase::ECString &text, const bool &flag)
{
    InputWord key;
    key.value = 0;
    unsigned int first = InputMapper::Get()->AddEntry(&key, state, &text, &flag);
    InputWord second;
    second.value = 0;
    second.value = InputMapper::Get()->AddEntry(&second, state, &text, &flag);
    GetAction(name)->AddMapperEntries(&first, &second.value);
}

// FUNCTION: 0x00894C40
void Eclipse::GroupedInputMappings::AddInputMapping(const ECBase::ECString &name, const int &input)
{
    InputWord first;
    first.value = 0;
    first.value = Input::Get()->AppendBinding(&first, &input);
    InputWord second;
    second.value = 0;
    second.value = Input::Get()->AppendBinding(&second, &input);
    GetAction(name)->AddInputBindingEntries(&first.value, &second.value);
}

// FUNCTION: 0x00894CC0
bool Eclipse::GroupedInputMappings::SetKey(const ECBase::ECString &key, InputWord *id, int value, bool flag)
{
    GroupedInputs *g = GetAction(key);
    if (g->IsKeyValid(id))
    {
        ECBase::ECString keyName = TakeKey(id);
        g->SetKey(*id, value);
        if (flag)
        {
            if (keyName == L"" || keyName == key)
            {
                attrString.Set(*LocString(0x5eab4).GetText());
            }
            else
            {
                GroupedInputs *g2 = GetAction(keyName);
                attrString.Set(*g2->description.GetValueAddress() + L" " + *LocString(0x5eab5).GetText());
            }
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x00894ED0
bool Eclipse::GroupedInputMappings::HandleMessage(const RawInputMessage &message)
{
    if (name != L"")
    {
        InputWord param;
        InputWord word;
        word.value = message.inputWord;
        word.StripModifiers(&param);
        if (param.value != InputWord().MakeMouse(0xd, 0)->value)
        {
            if (param.value != InputWord().MakeMouse(0xc, 0)->value)
            {
                if (param.value != InputWord().MakeKeyboard(0xdb, 0)->value)
                {
                    if (param.value != InputWord().MakeKeyboard(0xdc, 0)->value)
                    {
                        if (param.value != InputWord().MakeKeyboard(0xdd, 0)->value)
                        {
                            if (SetKey(name, &word, GetAction(name)->remappingPrimary.Get() == 0, true))
                            {
                                DisableKeyRemappingMessage msg;
                                HandleMessage(msg);
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}

// FUNCTION: 0x00895090 MessageRegistry::RegisterHandler<Eclipse::GroupedInputMappings,RawInputMessage,{Eclipse::GroupedInputMappings::HandleMessage,0}>

// FUNCTION: 0x00895110 Eclipse::GroupedInputMappings::`scalar deleting destructor'

// FUNCTION: 0x00895130
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                     SmartData::NamedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > >(
          other.value)
{
}

// FUNCTION: 0x008951B0
Eclipse::GroupedInputMappings::GroupedInputMappings(const GroupedInputMappings &other)
    : SmartData::SmartObject(other), attrMap(other.attrMap), attrString(other.attrString), name(other.name),
      actions(other.actions)
{
}

// FUNCTION: 0x00895270
void Eclipse::GroupedInputMappings::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<Eclipse::GroupedInputMappings, RawInputMessage,
                          &Eclipse::GroupedInputMappings::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<Eclipse::GroupedInputMappings, EnableKeyRemappingMessage,
                          &Eclipse::GroupedInputMappings::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<Eclipse::GroupedInputMappings, DisableKeyRemappingMessage,
                          &Eclipse::GroupedInputMappings::HandleMessage>();
}

// FUNCTION: 0x008952A0
SmartData::SmartObject *Eclipse::GroupedInputMappings::Clone()
{
    return new GroupedInputMappings(*this);
}

// FUNCTION: 0x00895310
void Eclipse::GroupedInputMappings::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        Eclipse::GroupedInputMappings::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00895330
Eclipse::GroupedInputMappings::GroupedInputMappings()
    : attrMap(ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >()),
      attrString(ECBase::ECString()), actions(0)
{
    SmartData::TokenManager::Get()->RegisterToken(L"InputMappings", this);
    AddNamedMember(L"Mappings", &attrMap);
    AddNamedMember(L"RemappingError", &attrString);
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        Eclipse::GroupedInputMappings::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00895580
void Eclipse::GroupedInputMappings::LoadFromConfig(const ECBase::ECString &fileName)
{
    IniFile ini;
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        if (!actions[i]->hiddenFromIni)
        {
            ECBase::ECString val0(L"");
            ECBase::ECString val1(L"");
            unsigned int missing = 0;
            if (ini.ReadIniString(val0, fileName, L"Key Bindings", actions[i]->GetName() + L"_0"))
            {
                TakeKey(InputWord().Parse(&val0));
                actions[i]->SetKey(*InputWord().Parse(&val0), 0);
            }
            else
            {
                missing = 1;
            }
            if (ini.ReadIniString(val1, fileName, L"Key Bindings", actions[i]->GetName() + L"_1"))
            {
                TakeKey(InputWord().Parse(&val1));
                actions[i]->SetKey(*InputWord().Parse(&val1), 1);
            }
            else
            {
                missing |= 2;
            }
            GroupedInputs *g = actions[i];
            g->keysToSave = missing;
        }
    }
}

// FUNCTION: 0x00895980
void Eclipse::GroupedInputMappings::SaveToConfig(const ECBase::ECString &fileName)
{
    IniFile ini;
    bool wrote = false;
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        if (!actions[i]->hiddenFromIni)
        {
            InputWord key0;
            actions[i]->GetKeyWord(&key0, 0);
            InputWord key1;
            actions[i]->GetKeyWord(&key1, 1);
            unsigned int keys = actions[i]->keysToSave;
            if (keys & 1)
            {
                ini.WriteIniString(key0.ToIniText(), fileName, L"Key Bindings", actions[i]->GetName() + L"_0");
                wrote = true;
            }
            if (keys & 2)
            {
                ini.WriteIniString(key1.ToIniText(), fileName, L"Key Bindings", actions[i]->GetName() + L"_1");
                wrote = true;
            }
            actions[i]->keysToSave = 0;
        }
    }
    if (EclipseGame::Get() != 0 && wrote)
    {
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x474b4d43, ECBase::ECString(L"1"), 0);
    }
}

// From src/Input/0x00895DC0_Eclipse_GroupedInputMappings_Get.cpp
// FUNCTION: 0x00895DC0
Eclipse::GroupedInputMappings *Eclipse::GroupedInputMappings::Get()
{
    if (g_groupedInputMappings == 0)
    {
        g_groupedInputMappings = new GroupedInputMappings();
    }
    return g_groupedInputMappings;
}

// FUNCTION: 0x00AD4300 `dynamic initializer for 'DAT_00c3b9dc''
// FUNCTION: 0x00AD8F20 `dynamic atexit destructor for 'DAT_00c3b9dc''
MapWithDescriptor DAT_00c3b9dc((LocString()));
// FUNCTION: 0x00AD4330 `dynamic initializer for 'DAT_00c3ba14''
// FUNCTION: 0x00AD8F30 `dynamic atexit destructor for 'DAT_00c3ba14''
MapWithDescriptor DAT_00c3ba14((LocString()));
// FUNCTION: 0x00AD4360 `dynamic initializer for 'DAT_00c3ba4c''
// FUNCTION: 0x00AD8F40 `dynamic atexit destructor for 'DAT_00c3ba4c''
MapWithDescriptor DAT_00c3ba4c((LocString()));
// FUNCTION: 0x00AD4390 `dynamic initializer for 'DAT_00c3ba84''
// FUNCTION: 0x00AD8F50 `dynamic atexit destructor for 'DAT_00c3ba84''
MapWithDescriptor DAT_00c3ba84((LocString()));
