#include "Eclipse/GroupedInputMappings.h"
#include "DisableKeyRemappingMessage.h"
#include "EclipseGame.h"
#include "EnableKeyRemappingMessage.h"
#include "IniFile.h"
#include "Input.h"
#include "InputMapper.h"
#include "InputWord.h"
#include "RawInputMessage.h"
#include "LocString.h"
#include "MessageRegistry.h"
#include "OnlineFeatures.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo Eclipse::GroupedInputMappings::s_classInfo = {-1, 0};

inline IniFile::~IniFile()
{
    Clear();
}

// FUNCTION: 0x008927F0
ECBase::ECString Eclipse::GroupedInputMappings::GroupedInputs::GetName()
{
    return name;
}

// FUNCTION: 0x00893810
int *Eclipse::GroupedInputMappings::GroupedInputs::GetKeyWord(int *out, int slot)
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
bool Eclipse::GroupedInputMappings::GroupedInputs::IsKeyValid(unsigned int *key)
{
    bool ok = !anyMappingValid;
    unsigned int i = 0;
    for (; i < firstKeyMappings.size(); i++)
    {
        unsigned char r;
        if ((*firstKeyMappings.GetOrDefault(i)).isMapper)
        {
            r = InputMapper::Get()->IsKeyValidForEntry((*firstKeyMappings.GetOrDefault(i)).mappingIndex, key);
        }
        else
        {
            r = Input::Get()->IsKeyValidForBinding(&(*firstKeyMappings.GetOrDefault(i)).inputIndex, key);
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
        if ((*secondKeyMappings.GetOrDefault(i)).isMapper)
        {
            r = InputMapper::Get()->IsKeyValidForEntry((*secondKeyMappings.GetOrDefault(i)).mappingIndex, key);
        }
        else
        {
            r = Input::Get()->IsKeyValidForBinding(&(*secondKeyMappings.GetOrDefault(i)).inputIndex, key);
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
    unsigned int *keyWord = &keyWord0;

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
            Input::Get()->Bind(&(*mappings)[i].inputIndex, reinterpret_cast<int>(&word));
        }
    }

    *keyWord = word.value;
    attr->Set(word.ToDisplayText());
}

// FUNCTION: 0x00893BA0
ECBase::ECString Eclipse::GroupedInputMappings::TakeKey(int *key)
{
    ECBase::ECString result(L"");
    if (*key == 0)
        return result;
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        unsigned int slot = 0;
        do
        {
            int word;
            if (*(*actions.GetOrDefault(i))->GetKeyWord(&word, slot) == *key)
            {
                InputWord none;
                none.value = 0;
                (*actions.GetOrDefault(i))->SetKey(none, slot);
                result = (*actions.GetOrDefault(i))->GetName();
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
        (*actions.GetOrDefault(i))->SetKey(none, 0);
        none.value = 0;
        (*actions.GetOrDefault(i))->SetKey(none, 1);
        ++i;
    }
    attrMap.NotifyObservers();
}

// The member names reach GetMemberId as const references, each a temporary
// built from its literal.
static __forceinline void RemoveNamedMember(SmartData::IAttribute *attr, const ECBase::ECString &name)
{
    attr->RemoveMember(attr->GetMemberId((void *)&name));
}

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
void Eclipse::GroupedInputMappings::GroupedInputs::AddInputBindingEntries(int *index0, int *index1)
{
    Mapping m;
    m.inputIndex = *index0;
    m.isMapper = false;
    firstKeyMappings.push_back(m);
    m.inputIndex = *index1;
    m.isMapper = false;
    secondKeyMappings.push_back(m);
}

// The lookup by id goes through the slot-0 vcall thunk (a pointer to the
// member), not the attribute's own call.
static __forceinline void *FindMemberOf(SmartData::IAttribute *attr, unsigned int id)
{
    return attr->CallVirtualSlot0(id);
}

// FUNCTION: 0x00894630
Eclipse::GroupedInputMappings::GroupedInputs *Eclipse::GroupedInputMappings::GetAction(ECBase::ECString key)
{
    SmartData::IAttribute *attribute = &attrMap;
    if (!static_cast<unsigned char>(attribute->HasMember(attribute->GetMemberId(&key))))
    {
        AddAction(key, LocString(L"<<ERROR: Uninitialized Mapping Label>>"), false, false);
    }
    void *member = FindMemberOf(attribute, attribute->GetMemberId(&key));
    return dynamic_cast<GroupedInputs *>(static_cast<SmartData::IAttribute *>(member));
}

// FUNCTION: 0x00894710
void *Eclipse::GroupedInputMappings::GetKeyText(const ECBase::ECString &name)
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
bool Eclipse::GroupedInputMappings::HandleMessage_EnableKeyRemappingMessage(void *msg)
{
    const EnableKeyRemappingMessage *m = static_cast<const EnableKeyRemappingMessage *>(msg);
    InputMapper::Get()->remapping = 1;
    name =
        reinterpret_cast<const ECBase::ECString &>(m->name); // the message header spells its +0x4 string std::wstring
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
bool Eclipse::GroupedInputMappings::HandleMessage_DisableKeyRemappingMessage(void *msg)
{
    GetAction(name)->remappingPrimary.Set(false);
    GetAction(name)->remappingSecondary.Set(false);
    InputMapper::Get()->remapping = 0;
    name.Assign(L"");
    return true;
}

// FUNCTION: 0x00894B70
Messages::ClassInfo *Eclipse::GroupedInputMappings::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00894BB0
void Eclipse::GroupedInputMappings::AddMapping(const ECBase::ECString &name, unsigned int *state,
                                               const ECBase::ECString &text, const bool &flag)
{
    unsigned int key = 0;
    unsigned int first =
        InputMapper::Get()->AddEntry(&key, state, const_cast<ECBase::ECString *>(&text), const_cast<bool *>(&flag));
    unsigned int second = 0;
    second =
        InputMapper::Get()->AddEntry(&second, state, const_cast<ECBase::ECString *>(&text), const_cast<bool *>(&flag));
    GetAction(name)->AddMapperEntries(&first, &second);
}

// FUNCTION: 0x00894C40
void Eclipse::GroupedInputMappings::AddInputMapping(const ECBase::ECString &name, const unsigned int &input)
{
    int a = 0;
    int b;
    a = Input::Get()->AppendBinding(&a, reinterpret_cast<int *>(const_cast<unsigned int *>(&input)));
    b = 0;
    b = Input::Get()->AppendBinding(&b, reinterpret_cast<int *>(const_cast<unsigned int *>(&input)));
    GetAction(name)->AddInputBindingEntries(&a, &b);
}

// FUNCTION: 0x00894CC0
bool Eclipse::GroupedInputMappings::SetKey(const ECBase::ECString &key, unsigned int *id, int value, bool flag)
{
    GroupedInputs *g = GetAction(key);
    if (g->IsKeyValid(id))
    {
        ECBase::ECString keyName = TakeKey((int *)id);
        g->SetKey(*reinterpret_cast<InputWord *>(id), value);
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
bool Eclipse::GroupedInputMappings::HandleRawInput(unsigned int param)
{
    if (name != L"")
    {
        InputWord word;
        word.value = reinterpret_cast<const RawInputMessage *>(param)->inputWord;
        word.StripModifiers(&param);
        if (param != *InputWord().MakeMouse(0xd, 0))
        {
            if (param != *InputWord().MakeMouse(0xc, 0))
            {
                if (param != *InputWord().MakeKeyboard(0xdb, 0))
                {
                    if (param != *InputWord().MakeKeyboard(0xdc, 0))
                    {
                        if (param != *InputWord().MakeKeyboard(0xdd, 0))
                        {
                            if (SetKey(name, &word.value, GetAction(name)->remappingPrimary.Get() == 0, true))
                            {
                                DisableKeyRemappingMessage msg;
                                HandleMessage_DisableKeyRemappingMessage(&msg);
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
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
    GroupedInputMappings *self = reinterpret_cast<GroupedInputMappings *>(MessageRegistry::Get());
    self->RegisterHandler_RawInputMessage();
    self = reinterpret_cast<GroupedInputMappings *>(MessageRegistry::Get());
    self->RegisterHandler_EnableKeyRemappingMessage();
    self = reinterpret_cast<GroupedInputMappings *>(MessageRegistry::Get());
    self->RegisterHandler_DisableKeyRemappingMessage();
}

// FUNCTION: 0x008952A0
SmartData::SmartObject *Eclipse::GroupedInputMappings::Clone()
{
    return new GroupedInputMappings(*this);
}

#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x00895310
int Eclipse::GroupedInputMappings::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        Eclipse::GroupedInputMappings::RegisterMessageHandlers();
    }
} // HACK(0x00895310): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)

// FUNCTION: 0x00895580
void Eclipse::GroupedInputMappings::LoadFromConfig(const ECBase::ECString &fileName)
{
    IniFile ini;
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        if (!(*actions.GetOrDefault(i))->hiddenFromIni)
        {
            ECBase::ECString val0(L"");
            ECBase::ECString val1(L"");
            unsigned int missing = 0;
            if (ini.ReadIniString(val0, fileName, L"Key Bindings", (*actions.GetOrDefault(i))->GetName() + L"_0"))
            {
                TakeKey((int *)InputWord().Parse(&val0));
                (*actions.GetOrDefault(i))->SetKey(*reinterpret_cast<InputWord *>(InputWord().Parse(&val0)), 0);
            }
            else
            {
                missing = 1;
            }
            if (ini.ReadIniString(val1, fileName, L"Key Bindings", (*actions.GetOrDefault(i))->GetName() + L"_1"))
            {
                TakeKey((int *)InputWord().Parse(&val1));
                (*actions.GetOrDefault(i))->SetKey(*reinterpret_cast<InputWord *>(InputWord().Parse(&val1)), 1);
            }
            else
            {
                missing |= 2;
            }
            GroupedInputs *g = *actions.GetOrDefault(i);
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
        if (!(*actions.GetOrDefault(i))->hiddenFromIni)
        {
            InputWord key0;
            (*actions.GetOrDefault(i))->GetKeyWord((int *)&key0, 0);
            InputWord key1;
            (*actions.GetOrDefault(i))->GetKeyWord((int *)&key1, 1);
            unsigned int keys = (*actions.GetOrDefault(i))->keysToSave;
            if (keys & 1)
            {
                ini.WriteIniString(key0.ToIniText(), fileName, L"Key Bindings",
                                   (*actions.GetOrDefault(i))->GetName() + L"_0");
                wrote = true;
            }
            if (keys & 2)
            {
                ini.WriteIniString(key1.ToIniText(), fileName, L"Key Bindings",
                                   (*actions.GetOrDefault(i))->GetName() + L"_1");
                wrote = true;
            }
            (*actions.GetOrDefault(i))->keysToSave = 0;
        }
    }
    if (EclipseGame::Get() != 0 && wrote)
    {
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x474b4d43, &ECBase::ECString(L"1"),
                                                                     0);
    }
}

// From src/Input/0x00894140_Eclipse_GroupedInputMappings_GroupedInputs_GroupedInputs.cpp
// The member names reach the table as temporaries built from their literals.
static __forceinline void RegisterNamedMember(SmartData::IAttribute *owner, void *member, ECBase::ECString name)
{
    const unsigned int crc = Crc32Wide(const_cast<wchar_t *>(name.c_str()), name.size());
    owner->AddMember(crc, member);
    owner->SetMemberName(&name, crc);
}

// FUNCTION: 0x00894140
Eclipse::GroupedInputMappings::GroupedInputs::GroupedInputs(const ECBase::ECString &p, LocString *text, bool valid,
                                                            bool hidden)
    : remappingPrimary(false), remappingSecondary(false), description(*text->GetText()),
      primaryMappedKey(ECBase::ECString()), secondaryMappedKey(ECBase::ECString()), firstKeyMappings(0),
      secondKeyMappings(0),
      anyMappingValid((memset(&keyWord0, 0, sizeof(keyWord0)), memset(&keyWord1, 0, sizeof(keyWord1)), valid)),
      hiddenFromIni(hidden), name(p), keysToSave(0)
{
    description.Set(*text->GetText());
    RegisterNamedMember(this, &description, L"Description");
    RegisterNamedMember(this, &primaryMappedKey, L"PrimaryMappedKey");
    RegisterNamedMember(this, &secondaryMappedKey, L"SecondaryMappedKey");
    RegisterNamedMember(this, &remappingPrimary, L"RemappingPrimary");
    RegisterNamedMember(this, &remappingSecondary, L"RemappingSecondary");
}

// From src/Input/0x008949F0_Eclipse_GroupedInputMappings_GroupedInputMappings.cpp
static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void *)&name));
}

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

// Folded with ECBase::ECDynArray<PRCDownloadingContent*>::DeleteAll (0x004AC7F0).
template <>
inline __declspec(noinline) void ECBase::ECDynArray<Eclipse::GroupedInputMappings::GroupedInputs *>::DeleteAll(
    bool freeStorage)
{
    unsigned int count = this->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (freeStorage)
    {
        this->clear();
        std::vector<Eclipse::GroupedInputMappings::GroupedInputs *>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
