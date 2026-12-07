// The original translation unit of the object 0x0062EA50..0x0063BF60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"

class CCCreature;

namespace ECBase
{
// External COMDAT owned by GUIPaperdollScene.cpp.
template <> ECDynArray<CCCreature *>::ECDynArray(unsigned int);
} // namespace ECBase

// External std::vector / Attribute / ECDynArray COMDATs owned by GUIScreenshots.cpp,
// PartyTacticEntry.cpp, GroupHostility.cpp, AbilityGUIInfo.cpp, ClientAIMaster.cpp,
// GUIPaperdollScene.cpp, and AIMaster.cpp.
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup> CCPartyBoolAttr;
template <>
void std::vector<CCPartyBoolAttr>::_Insert_n(std::vector<CCPartyBoolAttr>::iterator, size_type,
                                             const CCPartyBoolAttr &);
template <> std::vector<CCPartyBoolAttr> &std::vector<CCPartyBoolAttr>::operator=(const std::vector<CCPartyBoolAttr> &);
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int);
template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup>::Attribute(
    const SmartData::Attribute<bool, SmartData::NoMemberLookup> &);
template <> SmartData::Attribute<bool, SmartData::NoMemberLookup>::~Attribute();
template <> SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::Attribute(const LocString &);
template <> SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::~Attribute();
template <> SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(const unsigned int &);
template <> SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::~Attribute();
template <> SmartData::Attribute<int, SmartData::NoMemberLookup>::Attribute(const int &);
template <> SmartData::Attribute<int, SmartData::NoMemberLookup>::~Attribute();
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(const ECBase::ECString &);
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::~Attribute();
template <> SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::~Attribute();

#include "CCParty.h"
#include "CreatureAbilities.h"
#include "CodexEntry.h"
#include "CRules.h"
#include "MapWithDescriptor.h"
#include "CCItem.h"
#include "CCPlaceable.h"
#include "CCTrigger.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CCPlayer.h"
#include "CAppearance.h"
#include "CTlkTable.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CGameObjectArray.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "TutorialControl.h"
#include "PlayerSteering.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "EffectVectorStorage.h"
#include "LodManager.h"
#include "PlotManager.h"
#include "PartyFollow.h"
#include "PartyMemberRecord.h"
#include "PartyPickerEntry.h"
#include "Inventory.h"
#include "ObjectIDArrayIteratorImpl.h"
#include "Equipment.h"
#include "Backpack.h"
#include "PlotItems.h"
#include "Money.h"
#include "ItemIteratorHandle.h"
#include "ItemMove.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "SaveGame.h"
#include "PartyMemberApproval.h"
#include "Data/StructAccessor.h"
#include "Gff4/Block.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include <string.h>
#include <wchar.h>
#include "FocusCameraOnObject.h"
#include "GUI/ForceInventoryRefreshMessage.h"
#include "GUI/DragonAgeGUISystem.h"
#include "SmartData/TokenManager.h"
#include "SmartData/NullAttribute.h"
#include "HideAlertMessage.h"
#include "HideUberAlertMessage.h"
#include "ToggleHoldPartyMessage.h"
#include "ToggleRunWalkMessage.h"
#include "ToggleFullPartySelectMessage.h"
#include "ApplyPartyPickerChangesMessage.h"
#include "SelectCharacterMessage.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "SelectPartyMemberIndexMessage.h"
#include "Messages/DataStream.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

unsigned int ApplyPartyPickerChangesMessage::GetType::s_guard;
unsigned int SelectCharacterMessage::GetType::s_guard;
unsigned int SelectPartyMemberIndexMessage::GetType::s_guard;
unsigned int ToggleFullPartySelectMessage::GetType::s_guard;
unsigned int ToggleHoldPartyMessage::GetType::s_guard;
unsigned int ToggleRunWalkMessage::GetType::s_guard;

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);

Messages::ClassInfo FocusCameraOnObject::s_classInfo = {-1, 0};
unsigned int FocusCameraOnObject::GetType::s_guard;
Messages::ClassInfo HideAlertMessage::s_classInfo = {-1, 0};
unsigned int HideAlertMessage::GetType::s_guard;
Messages::ClassInfo HideUberAlertMessage::s_classInfo = {-1, 0};
unsigned int HideUberAlertMessage::GetType::s_guard;
Messages::ClassInfo CCParty::s_classInfo = {-1, 0};

extern const unsigned int DAT_00B0577C = 0U;

namespace Data
{
float __cdecl ReadFloatAtOffset(void *buffer, unsigned int offset);
} // namespace Data

#pragma intrinsic(_ReadWriteBarrier)

// Emitted by src/Data/Attribute.cpp, AttributeLinkDefs.cpp, Inventory.cpp, CCPlaceable.cpp;
// keep bodies unseen here so VC8 preserves original register allocation and call scheduling.
template <> unsigned int SmartData::Attribute<unsigned int>::Get() const throw();

template <>
__declspec(noalias) SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(
    CCCreature *const &) throw();

template <>
inline __declspec(noinline) CCCreature *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Get() const
    throw()
{
    return this->value;
}

// Defined in src/Game/CCCreatureTextHelpers.cpp (folds with 0x006BFB00).
template <> ECBase::ECString SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetText();

template <> Backpack **SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::GetValueAddress();

template <>
ItemRepository **SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::GetValueAddress();

template <>
ECBase::ECDynArray<unsigned int> *SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                                                       ObjectIDArrayMemberLookup>::GetValueAddressForChange();

template <> inline __declspec(noinline) ECBase::ECDynArray<PartyMemberApproval *>::~ECDynArray()
{
}

template <class T> static __forceinline typename std::vector<T>::size_type CallVectorSize(const std::vector<T> *v)
{
    __pragma(inline_depth(0)) typename std::vector<T>::size_type n = v->size();
    __pragma(inline_depth(255)) return n;
}

template __declspec(noinline) bool std::vector<unsigned int>::empty() const;

template __declspec(noinline) bool std::vector<CCCreature *>::empty() const;

template __declspec(noinline) void std::vector<CCCreature *>::push_back(CCCreature *const &);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

extern "C" void __cdecl _invalid_parameter_noinfo();

extern CClientExoApp *g_clientExoApp;

extern LodManager g_lodManager;

extern CRules *g_rules;

extern CTlkTable *g_tlkTable;

extern unsigned int g_inventoryFlags;

extern ECBase::ECString g_partyPickerName;

extern const bool DAT_00AF1110;

extern const bool DAT_00AF1111;

namespace SaveSchema
{
unsigned int __cdecl MakeCRL1Template(void *registry);

}

int __fastcall ControlledCreatureId(CCParty *party);

struct FocusMessageScope
{
    FocusCameraOnObject msg;
    __forceinline FocusMessageScope(unsigned int id)
    {
        msg.targetObjectId = id;
    }
    ~FocusMessageScope()
    {
    }
};

struct __declspec(align(16)) WouldBeVec4
{
    float f[4];
};

// These callers use the folded, out-of-line array accessor. Keeping the body
// opaque preserves the separate reads of attributes across calls.
template <class T, template <class> class Lookup>
static __forceinline ECBase::ECDynArray<T> *GetArrayValue(
    SmartData::Attribute<ECBase::ECDynArray<T>, Lookup> &attribute)
{
    return attribute.GetValueAddressForChange();
}

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

static __forceinline bool IteratorValidBool(const ItemIteratorHandle &it)
{
    if (it.handle)
    {
        if (static_cast<ItemIteratorImpl *>(it.handle)->IsValidBool())
            return true;
    }
    return false;
}

static __forceinline CCItem *IteratorCurrent(const ItemIteratorHandle &it)
{
    return it.handle ? static_cast<ItemIteratorImpl *>(it.handle)->Current() : 0;
}

static __forceinline void IteratorNext(const ItemIteratorHandle &it)
{
    if (it.handle)
        static_cast<ItemIteratorImpl *>(it.handle)->Next();
}

static __forceinline unsigned int IteratorCurrentId(const ItemIteratorHandle &it)
{
    return it.handle ? (unsigned int)static_cast<ItemIteratorImpl *>(it.handle)->CurrentId() : (unsigned int)-1;
}

struct InventoryFlagsGuard
{
    unsigned int saved;
    __forceinline InventoryFlagsGuard() : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= 0x100;
    }
    __forceinline ~InventoryFlagsGuard()
    {
        g_inventoryFlags = saved;
    }
};

template <class T> static __forceinline void PushBackUniquePtr(ECBase::ECDynArray<T> &sel, T *p)
{
    if (sel.IndexOf(*p) == -1)
    {
        if (sel.InlineSize() < sel.capacity())
        {
            T *q = sel.RawLast();
            *q = *p;
            sel.RawLastRef() = q + 1;
        }
        else
        {
            sel.insert(sel.end(), *p);
        }
    }
}

template <class T> static __forceinline void AppendUnique(ECBase::ECDynArray<T> *array, T value)
{
    T key = value;
    if (array->IndexOf(key) == -1)
    {
        if (array->InlineSize() < array->capacity())
        {
            T *q = array->RawLast();
            *q = value;
            array->RawLastRef() = q + 1;
        }
        else
        {
            array->insert(array->end(), key);
        }
    }
}

static __forceinline FollowerInfo &LookupFollower(ECBase::ECHashMap<unsigned int, FollowerInfo> &m,
                                                  const unsigned int &key)
{
    if (!m.empty())
    {
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator it = m.lower_bound(key);
        if (it != m.end())
            return it->second;
    }
    return m.defaultValue;
}

static __forceinline void RegisterTokenObject(SmartData::TokenManager *&tm, const ECBase::ECString &name,
                                              SmartData::SmartObject *obj)
{
    tm = SmartData::TokenManager::Get();
    unsigned int id = Crc32Wide((void *)name.c_str(), name.size());
    tm->SetObject(id, obj);
    tm->tokens.SetMemberName((void *)&name, id);
}

typedef stdext::hash_map<unsigned int, FollowerInfo, ECBase::ECHashParams<unsigned int> > FollowerMap;

template <>
inline ECBase::ECHashMap<unsigned int, FollowerInfo>::ECHashMap(const unsigned int &key, const FollowerInfo &value)
    : Base(FollowerMap::key_compare(), FollowerMap::allocator_type()), defaultKey(key), defaultValue(value)
{
}

template <class K, class V, class P>
inline ECBase::ECHashMap<K, V, P>::ECHashMap(V value)
    : Base(typename Base::key_compare(), typename Base::allocator_type()), defaultKey(), defaultValue(value)
{
}

template <> __forceinline Map<unsigned int, PartyStoredItem>::Map()
{
    defaultValue.ownerId = 0;
    defaultValue.slot = 0;
    ((unsigned int *)&entries)[2] = 0;
    defaultValue.weaponSet = 0;
}

extern const unsigned char DAT_00B59405;

// The count as these callers read it: the start tested, a compiler barrier on
// the empty path.
template <class T> static __forceinline unsigned int BarrierCount(ECBase::ECDynArray<T> &a)
{
    _ReadWriteBarrier();
    if (!a.RawFirstRef())
        return 0;
    return (unsigned int)(a.RawLastRef() - a.RawFirstRef());
}

template <class T> static __forceinline unsigned int BarrierCountFrom(const ECBase::ECDynArray<T> &a, T *begin)
{
    if (!begin)
    {
        _ReadWriteBarrier();
        return 0;
    }
    return (unsigned int)(a.RawLast() - begin);
}

static __forceinline bool IteratorValidByte(const ItemIteratorHandle &it)
{
    if (it.handle)
    {
        if ((unsigned char)static_cast<ItemIteratorImpl *>(it.handle)->IsValid())
            return true;
    }
    return false;
}

union RestoreEntry {
    unsigned int id;
    CCItem *item;
};

// RestoreFollowerInventory's gathering walk: the found iterator and the saved
// flags share one slot.
struct RestoreFlagsGuard
{
    typedef std::map<unsigned int, PartyStoredItem>::iterator Found;
    union {
        void *foundSlot[sizeof(Found) / sizeof(void *)];
        unsigned int saved;
    };
    __forceinline RestoreFlagsGuard(CCParty *party, CCCreature *follower, ItemLocation *container,
                                    ECBase::ECDynArray<CCItem *> &list, RestoreEntry &currentEntry);
    __forceinline ~RestoreFlagsGuard()
    {
        g_inventoryFlags = saved;
    }
};

__forceinline RestoreFlagsGuard::RestoreFlagsGuard(CCParty *party, CCCreature *follower, ItemLocation *container,
                                                   ECBase::ECDynArray<CCItem *> &list, RestoreEntry &currentEntry)
{
    {
        ItemIteratorHandle it(container);
        while (IteratorValidByte(it))
        {
            currentEntry.id = IteratorCurrentId(it);
            std::map<unsigned int, PartyStoredItem> *m = &party->storedItems.entries;
            Found last = m->end();
            if (*::new (static_cast<void *>(foundSlot)) Found(m->find(currentEntry.id)) != last)
            {
                currentEntry.id = IteratorCurrentId(it);
                PartyStoredItem *item = &(*m)[currentEntry.id];
                unsigned int attr = follower->CGameObject_data.Get();
                if (item->ownerId == attr)
                {
                    currentEntry.item = IteratorCurrent(it);
                    list.push_back(currentEntry.item);
                }
            }
            IteratorNext(it);
        }
    }
    saved = g_inventoryFlags;
    g_inventoryFlags |= 0x100;
}

// StorePartyInventory's record: the owner with an empty slot and set, assigned
// member by member.
struct StoredValue
{
    unsigned int ownerId, slot, set;
    __forceinline StoredValue(unsigned int owner) : ownerId(owner), slot(0), set(0)
    {
    }
};

static __forceinline void AssignStored(PartyStoredItem &to, StoredValue from)
{
    to.ownerId = from.ownerId;
    to.slot = from.slot;
    to.weaponSet = from.set;
}

template <>
ECBase::ECDynArray<unsigned int> CCParty::VectorUniqueDifference<unsigned int>(
    ECBase::ECDynArray<unsigned int> *exclude, ECBase::ECDynArray<unsigned int> *source);

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() const throw()
{
    return this->value;
}

struct InventoryFlagsLoadGuard
{
    unsigned int saved;
    __forceinline InventoryFlagsLoadGuard() : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= 2;
    }
    __forceinline ~InventoryFlagsLoadGuard()
    {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x0062EA50
bool Vector3::IsZeroXYZ() const
{
    return !(x != 0.0f || y != 0.0f || z != 0.0f);
}

// Keep the constructor visible to Add so VC8 can discard its allocation cleanup.
// FUNCTION: 0x0062EA80
inline __declspec(noinline) PartyMemberRecord::PartyMemberRecord(unsigned int ownerId)
{
    unkC = 0.0f;
    creatureId = ownerId;
    unk4 = 0;
    unk8 = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
}

// From src/Messaging/0x0062EAB0_FocusCameraOnObject_GetType.cpp
// FUNCTION: 0x0062EAB0
void *FocusCameraOnObject::GetType()
{
    if ((FocusCameraOnObject::GetType::s_guard & 1) == 0)
    {
        FocusCameraOnObject::GetType::s_guard = FocusCameraOnObject::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0062EAF0_FocusCameraOnObject_InitType.cpp
// FUNCTION: 0x0062EAF0
void FocusCameraOnObject::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void FocusCameraOnObject::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FocusCameraOnObject::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FocusCameraOnObject::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void FocusCameraOnObject::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void FocusCameraOnObject::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&targetObjectId);
}

// FUNCTION: 0x0062EB50
void CCParty::FlipFormationSide()
{
    static float s_formationFlipMinSeconds = 0.26f;
    if (this->sideFlipTimer > s_formationFlipMinSeconds)
    {
        this->followAccumulator = -0.5f;
        this->sideFlipTimer = 0.0f;
        this->formationSide = (this->formationSide == 0);
    }
}

// FUNCTION: 0x0062EB90
void CCParty::ForceReplan()
{
    this->followAccumulator = s_replanSeconds;
}

// FUNCTION: 0x0062EBA0
int CCParty::ForScript_ShowDeathScreen(bool show)
{
    typedef SmartData::Attribute<bool> DeathState;
    typedef DeathState *(__thiscall * SetDeathState)(DeathState *, bool);
    // Read the Set slot before adjusting this to the attribute subobject.
    SetDeathState *methods = *reinterpret_cast<SetDeathState **>(&capturedOnDeath);
    SetDeathState set = methods[21];
    _ReadWriteBarrier();
    return reinterpret_cast<int>(set(&capturedOnDeath, show));
}

// FUNCTION: 0x0062EBC0
int CCParty::EnsurePlotManager()
{
    if (plotManager == 0)
    {
        plotManager = new PlotManager();
        if (plotManager != 0)
        {
            if (plotManager->LoadPlotResources())
            {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

// FUNCTION: 0x0062EC60
bool CCParty::HandleMessage_ToggleRunWalkMessage(void *message)
{
    this->runWalk = (this->runWalk == false);
    return true;
}

// FUNCTION: 0x0062EC80
void *CCParty::FindItemByTag(void *tag)
{
    return inventory->FindByTag(*(const ECBase::ECString *)tag);
}

// FUNCTION: 0x0062EC90
ItemLocation *CCParty::GetItemLocation()
{
    return inventory;
}

// FUNCTION: 0x0062ECA0
ECBase::ECString *CCParty::GetFirstNameString()
{
    return &firstName;
}

// FUNCTION: 0x0062ECB0
ECBase::ECString *CCParty::GetLastNameString()
{
    return &lastName;
}

// FUNCTION: 0x0062ECC0
ECBase::ECString CCParty::GetFullNameString()
{
    return (*GetFirstNameString() + L" ") + *GetLastNameString();
}

// FUNCTION: 0x0062ED50
ECBase::ECString *CCParty::GetDogNameString()
{
    return &dogName;
}

// FUNCTION: 0x0062ED60
LocString TlkString::ReadFromStruct(Gff4::Block *reader, unsigned int offset)
{
    LocString result;
    const char *data = static_cast<const char *>(static_cast<void *volatile &>(reader->data));
    const unsigned int pos = offset;
    unsigned int id = *reinterpret_cast<const unsigned int *>(data + pos);
    result.stringId = id;
    const Gff4::Block *constReader = reader;
    const Gff4::Block *child = 0;
    if (constReader->FindChild(pos + 4, &child))
    {
        const char *childData = static_cast<const char *>(child->data);
        const wchar_t *text = reinterpret_cast<const wchar_t *>(childData + sizeof(id));
        result.SetText(text);
    }
    return result;
}

// From src/World/0x0062EE20_CCModule_GetPartyPicker.cpp
// FUNCTION: 0x0062EE20
ECBase::ECString CCModule::GetPartyPicker()
{
    return partyPicker;
}

// FUNCTION: 0x0062EE50
ItemLocationKey ItemIteratorHandle::GetLocation()
{
    ItemIteratorImpl *iter = *this;
    return iter ? iter->CurrentLocation() : ItemLocation::s_invalidLocation;
}

ItemLocationKey *ItemIteratorHandle::CurrentLocation(ItemLocationKey *out) const
{
    ItemLocationKey *__restrict dst = out;
    ItemIteratorImpl *iter = *const_cast<ItemIteratorHandle *>(this);
    *dst = iter ? iter->CurrentLocation() : ItemLocation::s_invalidLocation;
    return dst;
}

// From src/Messaging/0x0062EEE0_HideAlertMessage_GetType.cpp
// FUNCTION: 0x0062EEE0
void *HideAlertMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0062EF10_HideAlertMessage_InitType.cpp
// FUNCTION: 0x0062EF10
void HideAlertMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void HideAlertMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&alertType);
}

// From src/Messaging/0x0062EF30_HideUberAlertMessage_GetType.cpp
// FUNCTION: 0x0062EF30
void *HideUberAlertMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0062EF60_HideUberAlertMessage_InitType.cpp
// FUNCTION: 0x0062EF60
void HideUberAlertMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass.
// FUNCTION: 0x0062EF80
inline __declspec(noinline) Messages::ClassInfo *CCParty::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// From src/Messaging/0x0062EFE0_HideAlertMessage_Create.cpp
// FUNCTION: 0x0062EFE0
void *HideAlertMessage::Create()
{
    return new HideAlertMessage();
}

// From src/Messaging/0x0062F060_HideUberAlertMessage_Create.cpp
// FUNCTION: 0x0062F060
void *HideUberAlertMessage::Create()
{
    return new HideUberAlertMessage();
}

// From src/Resources/0x0062F0C0_Gff4_Field_StoreFloat.cpp
// FUNCTION: 0x0062F0C0
void Gff4::Field::StoreFloat(int baseOffset, float *value)
{
    *(float *)(baseOffset + offset) = *value;
}

// FUNCTION: 0x0062F0E0
LocString __cdecl Data::StructAccessor::ReadFieldNameSet(void *accessor, int offset)
{
    return TlkString::ReadFromStruct(static_cast<Gff4::Block *>(accessor), static_cast<unsigned int>(offset));
}

// From src/Messaging/0x0062F110_FocusCameraOnObject_Clone.cpp
// FUNCTION: 0x0062F110
void *FocusCameraOnObject::Clone()
{
    return new FocusCameraOnObject(*this);
}

// From src/Messaging/0x0062F180_FocusCameraOnObject_GetName.cpp
// FUNCTION: 0x0062F180
void *FocusCameraOnObject::GetName()
{
    static ECBase::ECString s_name(L"FocusCameraOnObject");
    return &s_name;
}

// From src/Game/0x0062F1F0_CCParty_HandleMessage_ToggleHoldPartyMessage.cpp
// FUNCTION: 0x0062F1F0
bool CCParty::HandleMessage_ToggleHoldPartyMessage(void *message)
{
    holdPositions.Set(!holdPositions.Get());
    return true;
}

// FUNCTION: 0x0062F220
bool CCParty::HandleMessage_HideAlertMessage(HideAlertMessage *message)
{
    this->notifications.RemoveByType(message->alertType);
    return true;
}

// FUNCTION: 0x0062F240
bool CCParty::HandleMessage_HideUberAlertMessage(void *msg)
{
    notifications.HideUberAlert();
    return true;
}

// FUNCTION: 0x0062F250
bool CCParty::IsInCamp()
{
    return this->inCamp.Get();
}

// FUNCTION: 0x0062F260
void CCParty::SetControlled(unsigned int id)
{
    CCPlayer *player = g_clientExoApp->player;
    if (player != 0)
    {
        void *creature = (void *)g_clientExoApp->GetObjectById(id);
        player->SetControlled(creature);
        if (g_clientExoApp != 0)
        {
            FocusMessageScope scope(id);
            FocusCameraOnObject &msg = scope.msg;
            void *controller = g_clientExoApp->gameModeController;
            Messages::Send(&msg, static_cast<Messages::MessageReceiver *>(controller));
        }
    }
    this->vf64();
}

// FUNCTION: 0x0062F320
void CCParty::LoadFromSave(void *savedParty)
{
    Gff4::BlockRef *saveRef = (Gff4::BlockRef *)savedParty;
    if (saveRef->block != 0)
    {
        Gff4::BlockRef plotRef = saveRef->GetStructField(0x4010);
        if (plotRef.block != 0)
        {
            EnsurePlotManager();
            if (this->plotManager != 0)
            {
                this->plotManager->Load(&plotRef);
            }
        }
        if (this->inventory != 0)
        {
            this->inventory->Load(saveRef);
        }
    }
    this->vf64();
}

// FUNCTION: 0x0062F390
unsigned int CCParty::GetHero()
{
    return this->hero.Get();
}

// From src/Messaging/0x0062F3A0_HideAlertMessage_Clone.cpp
// FUNCTION: 0x0062F3A0
void *HideAlertMessage::Clone()
{
    HideAlertMessage *p = new HideAlertMessage(*this);
    return p;
}

// From src/Messaging/0x0062F410_HideAlertMessage_GetName.cpp
// FUNCTION: 0x0062F410
void *HideAlertMessage::GetName()
{
    static ECBase::ECString s_name(L"HideAlertMessage");
    return &s_name;
}

// From src/Messaging/0x0062F480_HideUberAlertMessage_Clone.cpp
// FUNCTION: 0x0062F480
void *HideUberAlertMessage::Clone()
{
    return new HideUberAlertMessage(*this);
}

// From src/Messaging/0x0062F4F0_HideUberAlertMessage_GetName.cpp
// FUNCTION: 0x0062F4F0
void *HideUberAlertMessage::GetName()
{
    static ECBase::ECString s_name(L"HideUberAlertMessage");
    return (void *)&s_name;
}

// FUNCTION: 0x0062F560
template <> inline CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](unsigned int n)
{
    if (n < InlineSize())
    {
        if (!(n < InlineSize()))
            _invalid_parameter_noinfo();
        return *(this->_Myfirst + n);
    }
    return s_default;
}

static __forceinline unsigned int GetBlockRefFieldOffset(const Gff4::Field *field)
{
    return field->offset;
}

// FUNCTION: 0x0062F610
void Gff4::BlockRef::SetFloat(unsigned int fieldId, float *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 8)
            return;
        Gff4::Field *f = (Gff4::Field *)block;
        f->StoreFloat(GetBlockRefFieldOffset(field) + blockOffset, value);
    }
}

// FUNCTION: 0x0062F700
LocString Gff4::Block::ReadTlkStringAt(unsigned int offset, TypeWord typeWord)
{
    if (offset + 8 <= this->size)
    {
        return Data::StructAccessor::ReadFieldNameSet(this, offset);
    }
    return LocString();
}

namespace Data
{
// FUNCTION: 0x0062F7F0
float __cdecl ReadFloatAtOffset(void *buffer, unsigned int offset)
{
    Gff4::Block *block = static_cast<Gff4::Block *>(buffer);
    return *reinterpret_cast<float *>(static_cast<char *>(block->data) + offset);
}
} // namespace Data

// FUNCTION: 0x0062F820
void CCParty::SendInventoryFullTelemetry(bool *added)
{
    bool sent = this->inventoryFullTelemetrySent;
    if (sent)
    {
        return;
    }
    if (EclipseGame::Get() == 0)
    {
        return;
    }
    Inventory *inv = this->inventory;
    if (inv == 0)
    {
        return;
    }
    if (inv->backpack.Get() == 0)
    {
        return;
    }
    Backpack *loc = inv->backpack.Get();
    if (*added)
    {
        return;
    }
    int count2 = loc->maxItems.Get();
    int n = loc->CountItems();
    if (n < count2)
    {
        return;
    }
    CClientExoApp *app = g_clientExoApp;
    int id = ControlledCreatureId(this);
    CCCreature *c = app->GetCreatureById(id);
    if (c == 0)
    {
        return;
    }
    if (c->GetArea() == 0)
    {
        return;
    }
    ECBase::ECString str;
    CCArea *o = c->GetArea();
    ECBase::ECString::Format(&str, L"%s/%.2f/%.2f", o->tag.c_str(), (double)c->position.x, (double)c->position.y);
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x49425447, &str, 0);
    this->inventoryFullTelemetrySent = true;
}

// FUNCTION: 0x0062F9B0
int CCParty::GetPartyPoolCount()
{
    ECBase::ECDynArray<unsigned int> *p = this->poolMembers.GetValueAddress();
    return (int)p->InlineSize();
}

// FUNCTION: 0x0062F9D0
int CCParty::GetActiveCount()
{
    return (int)this->activePartyIds.InlineSize();
}

// FUNCTION: 0x0062F9F0
bool CCParty::IsPerceivingHostiles()
{
    bool found = false;
    for (unsigned i = 0; i < activePartyIds.InlineSize(); ++i)
    {
        unsigned int *elem = (i < activePartyIds.InlineSize()) ? activePartyIds.RawFirst() + i
                                                               : &ECBase::ECDynArray<unsigned int>::s_default;
        CCCreature *creature = g_clientExoApp->GetCreatureById(*elem);
        if (creature && creature->IsPerceivingHostiles())
        {
            found = true;
            break;
        }
    }
    return found;
}

// FUNCTION: 0x0062FA70
void CCParty::AddItemAbilityToMembers(CCItem *item)
{
    int ability = item->abilityId.Get();
    if (ability != 200000)
    {
        unsigned int hero = GetHero();
        CCCreature *heroCreature = g_clientExoApp->GetCreatureById(hero);
        if (heroCreature != 0)
        {
            CCCreatureStats *stats = heroCreature->stats.Get();
            bool has = stats->HasAbilitySource(ability, &item->tagText, -1);
            if (has == 0)
            {
                unsigned int i = 0;
                ECBase::ECDynArray<unsigned int> &pool = *poolMembers.GetValueAddress();
                for (;; ++i)
                {
                    unsigned int *first = pool.RawFirst();
                    if (i >= BarrierCountFrom(pool, pool.RawFirst()))
                    {
                        break;
                    }
                    unsigned int *entry;
                    if (!first || i >= BarrierCountFrom(*poolMembers.GetValueAddress(), first))
                    {
                        entry = &ECBase::ECDynArray<unsigned int>::s_default;
                    }
                    else
                    {
                        entry = poolMembers.GetValueAddress()->RawFirst() + i;
                    }
                    unsigned int id = *entry;
                    CCCreature *member = g_clientExoApp->GetCreatureById(id);
                    if (member != 0)
                    {
                        member->AddAbility(ability, item);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x0062FB40
void CCParty::RemoveItemAbilityFromMembers(CCItem *item)
{
    CCItem *obj = item;
    if (obj != 0)
    {
        item = (CCItem *)obj->abilityId.Get();
        if ((int)item != 200000)
        {
            ECBase::ECDynArray<unsigned int> *ids = &this->activePartyIds;
            if (ids->RawFirstRef() != 0)
            {
                int count = ((int)ids->RawLastRef() - (int)ids->RawFirstRef()) >> 2;
                if (count != 0)
                {
                    CClientExoApp *app = g_clientExoApp;
                    CCCreature *c0 = app->GetCreatureById(*(unsigned int *)ids->At(0));
                    unsigned int a3 = obj->CGameObject_data.Get();
                    CCCreatureStats *st = c0->stats.Get();
                    void *tag = (char *)obj + 0xb8;
                    if (st->HasAbilitySource((int)item, tag, a3))
                    {
                        void *found = c0->FindAbilityItem((int)item, (ECBase::ECString *)tag, true);
                        if (found != 0)
                        {
                            for (unsigned int i = 0; i < BarrierCount(*ids); ++i)
                            {
                                CClientExoApp *app = g_clientExoApp;
                                CCCreature *c = app->GetCreatureById(*(unsigned int *)ids->At(i));
                                if (c != 0)
                                {
                                    c->AddAbility((int)item, found);
                                }
                            }
                        }
                        else
                        {
                            bool other = c0->FindAbilityItem((int)item, (ECBase::ECString *)tag, false) != 0;
                            for (unsigned int i = 0; i < BarrierCount(*ids); ++i)
                            {
                                CClientExoApp *app = g_clientExoApp;
                                CCCreature *c = app->GetCreatureById(*(unsigned int *)ids->At(i));
                                if (c != 0)
                                {
                                    c->RemoveAbility((int)item, (ECBase::ECString *)tag, other);
                                }
                            }
                            Messages::Send(&GUI::ForceInventoryRefreshMessage(), g_clientExoApp->GetGUISystem());
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x0062FD10
CCArea *CCParty::GetControlledArea()
{
    if (activePartyIds.InlineSize() != 0)
    {
        int id = g_clientExoApp == 0 ? -1 : g_clientExoApp->GetControlledCreatureId();
        CCCreature *creature = g_clientExoApp->GetCreatureById(id);
        if (creature != 0)
            return creature->Area();
    }
    return 0;
}

// FUNCTION: 0x0062FD60
void CCParty::UpdateMemberGuiStats()
{
    ECBase::ECDynArray<unsigned int> *ids;
    if (inCamp.Get())
        ids = poolMembers.GetValueAddress();
    else
        ids = &activePartyIds;
    bool sentMoneyUpdate = false;
    unsigned int i = 0;
    if (CallVectorSize(ids) > 0)
    {
        do
        {
            CCCreature *c = g_clientExoApp->GetCreatureById((*ids)[i]);
            if (c != 0)
            {
                c->stats.Get()->RefreshCreatureAttributes();
                c->stats.Get()->UpdateQuickbarUsable();
                c->RefreshPoolMemberState();
                Inventory *inv = c->inventory.Get();
                if (inv->backpack.Get()->dirty)
                {
                    inv->backpack.NotifyObservers();
                    DirtyFlaggable *flags = (DirtyFlaggable *)((char *)inv->backpack.Get() + 0x48);
                    flags->dirty = false;
                }
                if (inv->plotItems.Get()->dirty)
                {
                    inv->plotItems.NotifyObservers();
                    DirtyFlaggable *flags = (DirtyFlaggable *)((char *)inv->plotItems.Get() + 0x48);
                    flags->dirty = false;
                }
                if (inv->money.Get()->dirty)
                {
                    inv->money.NotifyObservers();
                    DirtyFlaggable *flags = (DirtyFlaggable *)((char *)inv->money.Get() + 0x58);
                    flags->dirty = false;
                    if (!sentMoneyUpdate && g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0)
                    {
                        AIMaster *ai = g_clientExoApp->aiMaster;
                        if (ai != 0)
                        {
                            CCModule *mod = g_clientExoApp->GetModule();
                            unsigned int moduleId = mod->CGameObject_data.Get();
                            CScriptEvent *ev = new CScriptEvent();
                            ev->type = 0x63;
                            ev->creator = moduleId;
                            int total = inv->money.Get()->total.Get();
                            ev->SetInteger(0, total);
                            ai->AddEventDeltaTime(0, 0, (int)moduleId, (int)moduleId, 10, ev);
                        }
                        sentMoneyUpdate = true;
                    }
                }
                c->RefreshCommandDisplayStrings();
                if (c->GetStats() != 0)
                {
                    c->GetStats()->RefreshQueuedAbilities();
                }
            }
            ++i;
        } while (i < (unsigned int)CallVectorSize(ids));
    }
}

// FUNCTION: 0x0062FFC0
unsigned int CCParty::GetCommonEffectFlags()
{
    EffectVectorStorage<unsigned int> *v = (EffectVectorStorage<unsigned int> *)selectedCreatures.GetValueAddress();
    unsigned int result = 0xffffffff;
    for (unsigned int i = 0; i < v->size(); ++i)
    {
        unsigned int *_Myfirst = v->_Myfirst;
        unsigned int n = _Myfirst == 0 ? 0 : (unsigned int)(v->_Mylast - _Myfirst);
        unsigned int *p;
        if (i < n)
        {
            _ReadWriteBarrier();
            p = _Myfirst + i;
        }
        else
            p = (unsigned int *)&ECBase::ECDynArray<CCCreature *>::s_default;
        if (*p != 0)
        {
            unsigned int *q;
            if (_Myfirst != 0 && i < (unsigned int)(v->_Mylast - _Myfirst))
            {
                _ReadWriteBarrier();
                q = v->_Myfirst;
                _ReadWriteBarrier();
                q += i;
            }
            else
                q = (unsigned int *)&ECBase::ECDynArray<CCCreature *>::s_default;
            result &= ((CCCreature *)*q)->GetEffectsFlags();
        }
    }
    return result;
}

// FUNCTION: 0x00630040
void CCParty::RefreshMembers()
{
    unsigned int count = activePartyIds.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        unsigned int *elem = (i < activePartyIds.InlineSize()) ? activePartyIds.RawFirst() + i
                                                               : &ECBase::ECDynArray<unsigned int>::s_default;
        CCCreature *c = g_clientExoApp->GetCreatureById(*elem);
        if (c != 0)
        {
            c->UpdatePartyAreaSlot();
        }
    }
}

// FUNCTION: 0x006300B0
void CCParty::RemoveMembersAreaEntries()
{
    unsigned int count = activePartyIds.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        unsigned int *elem = (i < activePartyIds.InlineSize()) ? activePartyIds.RawFirst() + i
                                                               : &ECBase::ECDynArray<unsigned int>::s_default;
        CCCreature *c = g_clientExoApp->GetCreatureById(*elem);
        if (c != 0)
        {
            c->ReleaseAreaSlot();
        }
    }
}

// FUNCTION: 0x00630120
bool CCParty::FindMemberWithinRange2D(float *pos, float rangeSquared, unsigned int *outId)
{
    for (unsigned int i = 0; i < activePartyIds.InlineSize(); ++i)
    {
        CCCreature *c = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (c != 0)
        {
            WouldBeVec4 d;
            *(__m128 *)&d = _mm_sub_ps(*(__m128 *)pos, *(__m128 *)&c->position);
            float zero = 0.0f;
            float sum = d.f[0] * d.f[0] + d.f[1] * d.f[1] + zero * zero;
            if (sum < rangeSquared)
            {
                *outId = activePartyIds[i];
                return true;
            }
        }
    }
    *outId = 0xffffffff;
    return false;
}

// FUNCTION: 0x00630240
void CCParty::SetHero(CCCreature *creature)
{
    bool found = false;
    if (creature != 0)
    {
        LocString *loc = (LocString *)creature->nameAttribute.GetValueAddress();
        firstName = *loc->GetText();
        unsigned int token = creature->CGameObject_data.Get();
        hero.Set(token);
        unsigned int bgIndex = 0;
        CCCreatureStats *stats = creature->stats.Get();
        if (stats != 0)
        {
            bgIndex = (unsigned int)CCCreatureStats::ForScript_GetBackgroundDefaultsIndex(stats);
        }
        int stringId = 0;
        {
            ECBase::ECString name("background_defaults");
            GdaStore *store = g_rules->gdaStore;
            C2DASource *table = store->FindTableByName(&name);
            found = table->GetIntByRowId((int)bgIndex, 0x1873d3e9, &stringId);
        }
        if (found)
        {
            LocString ls((unsigned int)stringId);
            lastName = *ls.GetText();
        }
    }
}

// FUNCTION: 0x00630380
void CCParty::SetBackpackSort(int sort)
{
    if (this->inventory != 0)
    {
        SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> *attr = &this->inventory->backpack;
        if (attr->Get())
        {
            Backpack *owner = *attr->GetValueAddress();
            owner->sortMode.Set(sort);
        }
    }
}

// FUNCTION: 0x006303C0
void Gff4::Block::SetLocalisedString(unsigned int fieldId, void *localisedString)
{
    LocString *value = static_cast<LocString *>(localisedString);
    unsigned int stringId = value->stringId;
    WriteUint32(fieldId, &stringId);
    bool isLiteral;
    memcpy(&isLiteral, &value->isLiteral, sizeof(isLiteral));
    if (isLiteral)
    {
        const wchar_t *text = value->GetText()->c_str();
        File *owner = file;
        unsigned int count = wcslen(text) + 1;
        Block *child = owner->NewBlockFwd(TypeWord(14), count, const_cast<wchar_t *>(text));
        SetChild(fieldId + 4, child);
        return;
    }
    RemoveChild(fieldId + 4);
    WriteUint32(fieldId + 4, &DAT_00B0577C);
}

// FUNCTION: 0x00630460
int CCCreature::GetLevel()
{
    return static_cast<int>((*attributes.GetValueAddress())[15]->total.Get());
}

// FUNCTION: 0x00630580
PartyMemberApproval::PartyMemberApproval() : objectId(0u), approval(0), desc(LocString())
{
    AddNamedMember(L"ObjectID", &objectId);
    AddNamedMember(L"Approval", &approval);
    AddNamedMember(L"Desc", &desc);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, ToggleHoldPartyMessage, &CCParty::HandleMessage>
    ToggleHoldPartyHandler;

template <> inline ToggleHoldPartyHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCParty::HandleMessage_ToggleHoldPartyMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, HideAlertMessage, &CCParty::HandleMessage>
    HideAlertHandler;

template <> inline HideAlertHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCParty::HandleMessage_HideAlertMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, HideUberAlertMessage, &CCParty::HandleMessage>
    HideUberAlertHandler;

template <> inline HideUberAlertHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCParty::HandleMessage_HideUberAlertMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, ToggleRunWalkMessage, &CCParty::HandleMessage>
    ToggleRunWalkHandler;

template <> inline ToggleRunWalkHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCParty::HandleMessage_ToggleRunWalkMessage);
}

// FUNCTION: 0x00630790 PartyMemberApproval::~PartyMemberApproval

// FUNCTION: 0x00630810
void Gff4::BlockRef::SetTlkString(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (!neg)
        {
            bool f29 = ((t >> 29) & 1) != 0;
            if (!f29)
            {
                bool f30 = ((t >> 30) & 1) != 0;
                if (!f30 && (t & 0xffff) == 0x11)
                {
                    block->SetLocalisedString(GetBlockRefFieldOffset(field) + blockOffset, value);
                }
            }
        }
    }
}

// FUNCTION: 0x00630880
LocString Gff4::BlockRef::GetTlkString(unsigned int id, const LocString &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(id));
    if (field != 0)
    {
        return block->ReadTlkStringAt(blockOffset + GetBlockRefFieldOffset(field), TypeWord(field->typeWord));
    }
    return defaultValue;
}

// FUNCTION: 0x00630920
void CCParty::RegisterHandler_ToggleHoldPartyMessage()
{
    ToggleHoldPartyHandler *h;
    void *mem = ::operator new(sizeof(ToggleHoldPartyHandler));
    if (mem != 0)
    {
        h = new (mem) ToggleHoldPartyHandler();
    }
    else
    {
        h = 0;
    }
    if (!(ToggleHoldPartyMessage::GetType::s_guard & 1))
    {
        ToggleHoldPartyMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleHoldPartyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ToggleHoldPartyMessage::s_classInfo, h);
}

// FUNCTION: 0x006309A0
void CCParty::RegisterHandler_HideAlertMessage()
{
    HideAlertHandler *h;
    void *mem = ::operator new(sizeof(HideAlertHandler));
    if (mem != 0)
    {
        h = new (mem) HideAlertHandler();
    }
    else
    {
        h = 0;
    }
    if (!(HideAlertMessage::GetType::s_guard & 1))
    {
        HideAlertMessage::GetType::s_guard |= 1;
        HideAlertMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &HideAlertMessage::s_classInfo, h);
}

// FUNCTION: 0x00630A00
void CCParty::RegisterHandler_HideUberAlertMessage()
{
    HideUberAlertHandler *h;
    void *mem = ::operator new(sizeof(HideUberAlertHandler));
    if (mem != 0)
    {
        h = new (mem) HideUberAlertHandler();
    }
    else
    {
        h = 0;
    }
    if (!(HideUberAlertMessage::GetType::s_guard & 1))
    {
        HideUberAlertMessage::GetType::s_guard |= 1;
        HideUberAlertMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &HideUberAlertMessage::s_classInfo, h);
}

// FUNCTION: 0x00630A60
void CCParty::RegisterHandler_ToggleRunWalkMessage()
{
    ToggleRunWalkHandler *h;
    void *mem = ::operator new(sizeof(ToggleRunWalkHandler));
    if (mem != 0)
    {
        h = new (mem) ToggleRunWalkHandler();
    }
    else
    {
        h = 0;
    }
    if (!(ToggleRunWalkMessage::GetType::s_guard & 1))
    {
        ToggleRunWalkMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleRunWalkMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ToggleRunWalkMessage::s_classInfo, h);
}

// FUNCTION: 0x00630AE0
float Gff4::Block::ReadFloatAt(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size)
    {
        return Data::ReadFloatAtOffset(this, offset);
    }
    return 0.0f;
}

// PartyPickerEntry declares no destructor: the compiler-generated one (no
// vftable stores, as in the exe) is emitted here.
// From src/GUI/0x00630B80_PartyPickerEntry_PartyPickerEntry.cpp
// FUNCTION: 0x00630B80
PartyPickerEntry::PartyPickerEntry()
    : id(0), tag(ECBase::ECString()), wantState(0), name(LocString()), creature((CCCreature *)0)
{
    AddNamedMember(L"ObjectID", &id);
    AddNamedMember(L"Tag", &tag);
    AddNamedMember(L"State", &wantState);
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Creature", &creature);
}

// FUNCTION: 0x00630EA0 PartyPickerEntry::~PartyPickerEntry

// FUNCTION: 0x00630F60
void CCParty::Update(float dt)
{
    float fVar2 = dt + this->followAccumulator;
    this->followAccumulator = fVar2;
    this->sideFlipTimer = this->sideFlipTimer + dt;
    if (fVar2 > 0.5f)
    {
        this->followAccumulator = 0.0f;
        int iVar3 = this->GetActiveCount();
        if (iVar3 > 1 || this->nonPartyFollowerIds.InlineSize() >= 1)
        {
            this->partyFollow->Update(this);
        }
        if (this->inventoryFullFlag != 0 && (this->inventoryFullFlag = 0, g_clientExoApp != 0) &&
            g_clientExoApp->GetModule() != 0 && g_clientExoApp->aiMaster != 0)
        {
            CCModule *m = g_clientExoApp->GetModule();
            unsigned int uVar5 = m->CGameObject_data.Get();
            CScriptEvent *ev = new CScriptEvent();
            ev->type = 0x55;
            ev->creator = uVar5;
            g_clientExoApp->aiMaster->DeliverNow(uVar5, uVar5, 10, ev);
        }
    }
    g_clientExoApp->keyboard.UpdateCharacterInfo(this, dt, 0);
}

// FUNCTION: 0x006310C0
void CCParty::RegisterWithTokenManager()
{
    RegisterClass();
    SmartData::TokenManager *tm;
    RegisterTokenObject(tm, L"Party", this);
    typedef void *(__thiscall * GetObservableFn)(void *);
    void *observable = (*(GetObservableFn **)&selectedCreatures)[18](&selectedCreatures);
    Observe(static_cast<Messages::Observable *>(observable));
    vf64();
}

// objectId is Attribute<unsigned int> in the header; these three read it as
// Attribute<int> (same folded Get), whose body is visible here, as the bytes need.
static inline SmartData::Attribute<int> &ApprovalId(PartyMemberApproval *m)
{
    return reinterpret_cast<SmartData::Attribute<int> &>(m->objectId);
}

// From src/Game/0x006311A0_CCParty_ModifyFollowerApproval.cpp
// FUNCTION: 0x006311A0
void CCParty::ModifyFollowerApproval(int param_1, int param_2)
{
    SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup> *ap =
        &approval;
    ECBase::ECDynArray<PartyMemberApproval *> *arr = ap->GetValueAddress();
    const unsigned count = arr->size();
    for (unsigned i = 0; i < count; i++)
    {
        PartyMemberApproval *m = (*arr)[i];
        if (m != 0 && ApprovalId(m).Get() == param_1)
        {
#define APPX (m->approval.Get() + param_2)
#define APPM (APPX > -100 ? APPX : -100)
            int v = APPM < 100 ? APPM : 100;
#undef APPM
#undef APPX
            m->approval.Set(v);
            break;
        }
    }
    ap->NotifyObservers();
}

// From src/Game/0x00631290_CCParty_ForScript_SetFollowerApprovalDescription.cpp
// FUNCTION: 0x00631290
void CCParty::ForScript_SetFollowerApprovalDescription(int id, const LocString &src)
{
    typedef ECBase::ECDynArray<PartyMemberApproval *> Arr;
    SmartData::Attribute<Arr, SmartData::IndexedPointerMemberLookup> *self = &approval;
    Arr *arr = self->GetValueAddress();
    const unsigned count = arr->size();
    for (unsigned i = 0; i < count; ++i)
    {
        if ((*arr)[i] && ApprovalId((*arr)[i]).Get() == id)
        {
            src.CopyTo((*arr)[i]->desc.GetValueAddress());
            break;
        }
    }
    self->NotifyObservers();
}

// FUNCTION: 0x006313A0
void CCParty::OnItemAdded(void *item)
{
    CCItem *it = (CCItem *)item;
    ItemPossessor::OnItemAdded(item);

    Backpack *loc = *this->inventory->backpack.GetValueAddress();
    if (loc != 0)
    {
        int cap = loc->maxItems.Get();
        int count = loc->ItemLocation::GetItemCount();
        if ((count >= cap && count != cap) || count == cap)
        {
            this->inventoryFullFlag = 1;
        }
    }

    if (((unsigned char)g_inventoryFlags & 2) == 0)
    {
        unsigned int id;
        if (g_clientExoApp == 0)
        {
            id = 0xffffffff;
        }
        else
        {
            id = (unsigned int)g_clientExoApp->GetControlledCreatureId();
        }
        CCCreature *creature = g_clientExoApp->GetCreatureById(id);
        if (creature != 0)
        {
            static_cast<ItemPossessor *>(creature)->RaiseInventoryAddedEvent(item);
        }
        if (((unsigned char)g_inventoryFlags & 4) == 0)
        {
            this->notifications.AddItemsReceived();
        }
    }

    if (((unsigned char)g_inventoryFlags & 0x40) == 0)
    {
        it->newlyAcquired.Set(true);
    }

    unsigned int ability = it->abilityId.Get();
    if (ability != 200000)
    {
        this->AddItemAbilityToMembers(it);
    }
}

// FUNCTION: 0x00631470
void CCParty::OnItemRemoved(void *item)
{
    ItemPossessor::OnItemRemoved(item);
    unsigned int id;
    if (g_clientExoApp == 0)
    {
        id = 0xffffffff;
    }
    else
    {
        id = (unsigned int)g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        static_cast<ItemPossessor *>(creature)->RaiseInventoryRemovedEvent(item);
    }
    unsigned int ability = ((CCItem *)item)->abilityId.Get();
    if (ability != 200000)
    {
        this->RemoveItemAbilityFromMembers((CCItem *)item);
    }
}

// FUNCTION: 0x006315C0
float Gff4::BlockRef::GetFloat(unsigned int fieldId, const float &defaultValue)
{
    TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Field *field = static_cast<Field *>(view.FindFieldById(fieldId));
    if (field)
    {
        return block->ReadFloatAt(blockOffset + GetBlockRefFieldOffset(field),
                                  reinterpret_cast<const TypeWord &>(field->typeWord));
    }
    return defaultValue;
}

// From src/Scripting/0x006316D0_CCParty_IsSelected.cpp
// FUNCTION: 0x006316D0
bool CCParty::IsSelected(unsigned int id)
{
    if (id != 0xffffffff)
    {
        return selectedIds.VectorContains(id);
    }
    return false;
}

// FUNCTION: 0x006316F0
int CCParty::IsInPartyPool(unsigned int value)
{
    bool found = poolMembers.GetValueAddress()->VectorContains(value);
    return found;
}

// FUNCTION: 0x00631710
void CCParty::UpdateInactivePortraits()
{
    int count = GetPartyPoolCount();
    unsigned int i = 0;
    if (count > 0)
    {
        ECBase::ECDynArray<unsigned int> *rep = poolMembers.GetValueAddress();
        ECBase::ECDynArray<unsigned int> *active = &activePartyIds;
        do
        {
            unsigned int id = (*rep)[i];
            unsigned int local = id;
            if (!active->VectorContains(local))
            {
                CCCreature *c = g_clientExoApp->GetCreatureById(id);
                if (c != 0)
                {
                    c->UpdatePortrait();
                }
            }
            i = i + 1;
        } while ((int)i < count);
    }
}

// FUNCTION: 0x006317A0
void CCParty::ReleaseInactivePortraits()
{
    int count = GetPartyPoolCount();
    unsigned int i = 0;
    if (count > 0)
    {
        ECBase::ECDynArray<unsigned int> *rep = poolMembers.GetValueAddress();
        ECBase::ECDynArray<unsigned int> *active = &activePartyIds;
        do
        {
            unsigned int id = (*rep)[i];
            unsigned int local = id;
            if (!active->VectorContains(local))
            {
                CCCreature *c = g_clientExoApp->GetCreatureById(id);
                if (c != 0)
                {
                    c->ReleasePortrait();
                }
            }
            i = i + 1;
        } while ((int)i < count);
    }
}

// FUNCTION: 0x00631830
int CCParty::IsInParty(unsigned int id)
{
    return activePartyIds.VectorContains(id);
}

// FUNCTION: 0x00631850
int CCParty::IndexOfActiveMember(unsigned int value)
{
    return activePartyIds.IndexOf(value);
}

// FUNCTION: 0x00631870
int CCParty::IsNonPartyFollower(unsigned int id)
{
    return this->nonPartyFollowerIds.VectorContains(id);
}

// FUNCTION: 0x00631910 SmartData::Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x00631990
template <>
inline void *ObjectIDArrayMemberLookup<ECBase::ECDynArray<unsigned int> >::GetMemberName(
    ECBase::ECDynArray<unsigned int> *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x00631A10
template <>
inline void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::GetMemberName(
    unsigned int key)
{
    return this->ObjectIDArrayMemberLookup<ECBase::ECDynArray<unsigned int> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00631A30
template <>
inline void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::CreateMemberIterator()
{
    void *mem = ::operator new(12);
    if (mem != 0)
    {
        return new (mem) ObjectIDArrayIteratorImpl((ECBase::ECDynArray<unsigned int> *)((char *)this + 0xc));
    }
    return 0;
}

// FUNCTION: 0x00631A60
inline void *ObjectIDArrayIteratorImpl::GetValue()
{
    CCObject *o = g_clientExoApp->GetObjectById((*arr)[index]);
    if (o != 0)
    {
        return (char *)o + 0x34;
    }
    return &SmartData::g_nullAttribute;
}

inline ObjectIDArrayIteratorImpl::ObjectIDArrayIteratorImpl()
{
}

// The exe's slots 1-3 are the shared stubs (0x007268B0, 0x007267D0, 0x007B51E0): the linker folds these.
inline void ObjectIDArrayIteratorImpl::MoveNext()
{
    ++index;
}

inline bool ObjectIDArrayIteratorImpl::IsValid()
{
    return index >= 0 && index < (int)arr->size();
}

inline unsigned int ObjectIDArrayIteratorImpl::GetKey()
{
    return index;
}

// FUNCTION: 0x00631AB0
template <>
inline void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::FindMember(
    unsigned int token)
{
    ECBase::ECDynArray<unsigned int> *array = GetValueAddress();
    if (token < array->InlineSize())
    {
        CCObject *obj = g_clientExoApp->GetObjectById((*array)[token]);
        if (obj)
        {
            return (char *)obj + 0x34;
        }
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x00631B30 SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x00631BB0
template <>
inline void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature *> >::GetMemberName(
    ECBase::ECDynArray<CCCreature *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x00631C30 SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x00631C50 SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x00631C80
template <> inline void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >::GetValue()
{
    CCCreature **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x34);
    return (void *)0;
}

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x00631CC0 SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::FindMember

// FUNCTION: 0x00631D90
int CCParty::GetFollowerSlot(unsigned int a, unsigned int b)
{
    int iVar1 = IndexOfActiveMember(b);
    int iVar2 = IndexOfActiveMember(a);
    if (iVar2 == 0)
    {
        return iVar1 - 1;
    }
    if (iVar2 > 0)
    {
        return iVar2 - 1;
    }
    unsigned int n = GetActiveCount();
    unsigned int v = a;
    iVar2 = nonPartyFollowerIds.IndexOf(v);
    if (iVar2 >= 0)
    {
        return (int)(n + (unsigned int)iVar2) - 1;
    }
    return -1;
}

// FUNCTION: 0x00631E00
int CCParty::ForScript_RemoveNonPartyFollower(unsigned int id)
{
    ECBase::ECDynArray<unsigned int> *list = &nonPartyFollowerIds;
    if (!list->VectorContains(id))
    {
        return 0;
    }
    unsigned int *p = list->RawFirst();
    unsigned int n = 0;
    if (p)
        n = (unsigned int)(list->RawLast() - p);
    if (!n)
    {
        return 0;
    }
    list->RemoveValue(id);
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        c->UpdateAILevel();
        c->userSelected.Set(false);
        c->SetUnavailableLevels(0);
        c->lodClass = 1;
        c->UpdatePartyAreaSlot();
    }
    vf64();
    return 1;
}

// FUNCTION: 0x00631EB0
void CCParty::UpdatePortraitsForArea()
{
    inCamp.Set(false);
    CCArea *area = this->GetControlledArea();
    if (area != 0)
    {
        ScriptVariableTable *sb = &area->variableTable;
        if (sb != 0)
        {
            int key[2];
            key[0] = 0;
            key[1] = 5;
            inCamp.Set(sb->ForScript_GetLocalInt((const ScriptVariableKey *)key) != 0);
        }
    }
    if (inCamp.Get())
    {
        UpdateInactivePortraits();
    }
    else
    {
        ReleaseInactivePortraits();
    }
}

// FUNCTION: 0x00631F30
void CCParty::UpdateSurvival()
{
    int level;
    float scale;
    int total;
    level = 0;
    total = 0;
    bool hasTrack = false;
    for (unsigned int i = 0; i < activePartyIds.InlineSize(); ++i)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        CCCreatureStats *stats = creature->stats.Get();
        if (creature != 0 && !creature->IsDead())
        {
            int skill = 0;
            for (int j = 0; j < 4; ++j)
            {
                if (stats->HasAbility(0x186d6 - j, 3))
                {
                    skill = 4 - j;
                    break;
                }
            }
            if (skill > level)
            {
                level = skill;
            }
            int value = (int)(*creature->attributes.GetValueAddress())[15]->total.Get();
            if (value > total)
            {
                total = value;
            }
            if (!hasTrack && stats->HasAbility(0xfd2, 3))
            {
                hasTrack = true;
            }
        }
    }
    survival.survivalLevel = level;
    survivalSkill.Set(level);
    survival.survivalFlags.hasTrack = hasTrack;
    if (survival.survivalLevel <= 0)
    {
        survival.survivalRangeScaled = 0.0f;
        survival.survivalTotal = -1;
        survival.survivalSet.set.clear();
        survival.survivalFlags.low5 = 0;
        if (!survival.survivalFlags.hasTrack)
        {
            return;
        }
    }
    scale = 0.0f;
    g_rules->GetFloat(0x86, 0x10, 0x45bd822c, &scale);
    C2DASource *table = g_rules->gdaStore->FindTable(0x70);
    int n = survival.survivalLevel;
    unsigned char a, b, c, d, e;
    double range;
    int skillRange;
    int bonusValue;
    if (n <= 0 && survival.survivalFlags.hasTrack)
    {
        int trackRange;
        table->GetIntByRowId(1, 0x81f2a384, &trackRange);
        range = (double)trackRange * scale;
    }
    else
    {
        table->GetIntByRowId(n, 0x81f2a384, &skillRange);
        table->GetIntByRowId(n, 0xafe43727, &bonusValue);
        table->GetBoolByRowId(n, 0x0e855e11, &a);
        table->GetBoolByRowId(n, 0x79e65274, &b);
        table->GetBoolByRowId(n, 0x59cc31ed, &c);
        table->GetBoolByRowId(n, 0xa891ef11, &d);
        table->GetBoolByRowId(n, 0x7d392386, &e);
        range = (double)skillRange * scale;
        survival.survivalTotal = bonusValue + total;
        survival.survivalFlags.low5 = ((e & 1) << 4) | ((d & 1) << 3) | ((c & 1) << 2) | ((b & 1) << 1) | (a & 1);
    }
    survival.survivalRangeScaled = (float)(range / 100.0);
}

// FUNCTION: 0x006322E0 SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x00632360
template <>
inline void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry *> >::GetMemberName(
    ECBase::ECDynArray<PartyPickerEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString *)&s_name)->IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006323E0 SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x00632400 SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x00632430
template <> inline void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry *> >::GetValue()
{
    PartyPickerEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x00632470 SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006324F0
template <>
inline void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyMemberApproval *> >::GetMemberName(
    ECBase::ECDynArray<PartyMemberApproval *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x00632570 SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x00632590 SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006325C0
template <>
inline void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyMemberApproval *> >::GetValue()
{
    PartyMemberApproval **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyMemberApproval *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x00632640
bool CCParty::GetFollowerWouldBeLocation(unsigned int a, unsigned int b, float *out)
{
    if (a != b)
    {
        unsigned int slot = GetFollowerSlot(a, b);
        void *follower = g_clientExoApp->GetCreatureById(a);
        void *leader = g_clientExoApp->GetCreatureById(b);
        WouldBeVec4 local;
        float *r = this->partyFollow->WouldBeLocation((float *)&local, follower, leader, slot, 0);
        *(__m128 *)out = *(__m128 *)r;
        return true;
    }
    return false;
}

// FUNCTION: 0x006326C0
void CCParty::CatchUpMembers()
{
    unsigned int uVar6 = 0;
    if (this->holdPositions.Get() == 0)
    {
        uVar6 = 0;
        while (uVar6 < activePartyIds.InlineSize())
        {
            unsigned int id = activePartyIds[uVar6];
            unsigned int ctrl;
            if (g_clientExoApp == 0)
            {
                ctrl = 0xffffffff;
            }
            else
            {
                ctrl = (unsigned int)g_clientExoApp->GetControlledCreatureId();
            }
            if (id != ctrl)
            {
                CCCreature *c = g_clientExoApp->GetCreatureById(id);
                if (c != 0)
                {
                    CRoom *room = c->room;
                    int iVar7;
                    if (g_clientExoApp == 0)
                    {
                        iVar7 = -1;
                    }
                    else
                    {
                        iVar7 = g_clientExoApp->GetControlledCreatureId();
                    }
                    unsigned char local2d;
                    unsigned char *out = &local2d;
                    const Math::Vector4f *position = &c->position;
                    iVar7 = c->IsStillPerceived((unsigned int)iVar7, 0, 1, c->GetArea(), room, position, out);
                    if (iVar7 == 0)
                    {
                        Math::Vector4f pos(0.0f, 0.0f, 0.0f);
                        unsigned int ctrl2;
                        if (g_clientExoApp == 0)
                        {
                            ctrl2 = 0xffffffff;
                        }
                        else
                        {
                            ctrl2 = (unsigned int)g_clientExoApp->GetControlledCreatureId();
                        }
                        if (this->GetFollowerWouldBeLocation(id, ctrl2, &pos.x))
                        {
                            c->SetPosition(&pos, false);
                        }
                    }
                }
            }
            uVar6 = uVar6 + 1;
        }
    }
}

// FUNCTION: 0x00632810
int CCParty::ForScript_GetFollowerState(unsigned int id)
{
    int result = 0;
    ECBase::ECHashMap<unsigned int, FollowerInfo> *m = &followerStates;
    if (!m->empty())
    {
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator endIt = m->end();
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator it = m->find(id);
        if (it != endIt)
        {
            result = m->Find(id)->state;
        }
    }
    return result;
}

// FUNCTION: 0x00632880
void CCParty::ForScript_SetFollowerSubState(unsigned int id, int value)
{
    ECBase::ECHashMap<unsigned int, FollowerInfo> *m = &followerStates;
    if (!m->empty())
    {
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator endIt = m->end();
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator it = m->find(id);
        if (it != endIt)
        {
            m->Find(id)->substate = value;
        }
    }
}

// FUNCTION: 0x006328E0
int CCParty::ForScript_GetFollowerSubState(unsigned int id)
{
    int result = 0;
    ECBase::ECHashMap<unsigned int, FollowerInfo> *m = &followerStates;
    if (!m->empty())
    {
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator endIt = m->end();
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator it = m->find(id);
        if (it != endIt)
        {
            result = m->Find(id)->substate;
        }
    }
    return result;
}

// FUNCTION: 0x00632950
void CCParty::ForScript_SetFollowerLocked(unsigned int id, unsigned char value)
{
    ECBase::ECHashMap<unsigned int, FollowerInfo> *m = &followerStates;
    if (!m->empty())
    {
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator endIt = m->end();
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator it = m->find(id);
        if (it != endIt)
        {
            *(unsigned char *)&m->Find(id)->locked = value;
        }
    }
}

// FUNCTION: 0x006329B0
unsigned char CCParty::ForScript_IsFollowerLocked(unsigned int id)
{
    unsigned char result = 0;
    ECBase::ECHashMap<unsigned int, FollowerInfo> *m = &followerStates;
    if (!m->empty())
    {
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator endIt = m->end();
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator it = m->find(id);
        if (it != endIt)
        {
            result = m->Find(id)->locked;
        }
    }
    return result;
}

// FUNCTION: 0x00632A20
void CCParty::ForScript_SetFollowPartyLeader(unsigned int id, bool value)
{
    ECBase::ECHashMap<unsigned int, FollowerInfo> *m = &followerStates;
    if (!m->empty())
    {
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator endIt = m->end();
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator it = m->find(id);
        if (it != endIt)
        {
            m->Find(id)->followPartyLeader = value;
        }
    }
}

// FUNCTION: 0x00632A80
unsigned char CCParty::ForScript_GetFollowPartyLeader(unsigned int key)
{
    ECBase::ECHashMap<unsigned int, FollowerInfo> *m = &followerStates;
    unsigned char result = 1;
    if (!m->empty())
    {
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator e = m->end();
        ECBase::ECHashMap<unsigned int, FollowerInfo>::iterator it = m->find(key);
        if (it != e)
        {
            result = m->Find(key)->followPartyLeader;
        }
    }
    return result;
}

// FUNCTION: 0x00632AF0 std::vector<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::erase

// FUNCTION: 0x00632BB0
bool CCParty::GetFollowerFormationPositionForControlled(unsigned int followerId, float *outPosition)
{
    int id;
    if (g_clientExoApp == 0)
    {
        id = -1;
    }
    else
    {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    return this->GetFollowerWouldBeLocation(followerId, (unsigned int)id, outPosition);
}

// FUNCTION: 0x00633450 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006334D0 SmartData::operator==<bool>

// FUNCTION: 0x006334F0 SmartData::IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::GetMemberName

// FUNCTION: 0x00633570 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x00633590 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x00633600
template <>
inline void *SmartData::ArrayMemberIteratorImpl<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >::GetValue()
{
    return (void *)&(*container)[index];
}

template <>
bool SmartData::ArrayMemberIteratorImpl<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >::IsValid()
{
    return index >= 0 && index < (int)container->size();
}

// FUNCTION: 0x006336A0 std::operator==<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x00633730 ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator==

// FUNCTION: 0x00633750 ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator!=

// FUNCTION: 0x00633D90 ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x00633DF0 ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator=

// FUNCTION: 0x00633E10
void CCParty::UpdateHostileIndicators(float dt)
{
    ECBase::ECDynArray<unsigned int> tracked(0);
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> *attr = &trackedCreatures;
    ECBase::ECDynArray<unsigned int> *old = attr->GetValueAddress();
    tracked.ReserveIfAboveSize(old->InlineSize());

    ECBase::ECDynArray<unsigned int> perceived(0);
    perceived.ReserveIfAboveSize(20);
    {
        for (unsigned int i = 0; i < activePartyIds.InlineSize(); ++i)
        {
            CCCreature *creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
            if (creature)
            {
                if (!creature->IsControlled())
                    tracked.push_back(activePartyIds[i]);
                perceived = creature->ForScript_GetPerceivedCreatureList(0);
                for (unsigned int j = 0; j < perceived.InlineSize(); ++j)
                {
                    CCCreature *other = g_clientExoApp->GetCreatureById(perceived[j]);
                    if (creature->IsHostileTo((int)perceived[j]) || (other && other->showAsAllyOnMap.Get()))
                    {
                        unsigned int *value = &perceived[j];
                        if (tracked.IndexOf(*value) == -1)
                        {
                            if (tracked.InlineSize() < tracked.capacity())
                            {
                                unsigned int *q = tracked.RawLast();
                                *q = *value;
                                tracked.RawLastRef() = q + 1;
                            }
                            else
                            {
                                tracked.insert(tracked.end(), *value);
                            }
                        }
                    }
                }
            }
        }
    }
    {
        DefaultSet<unsigned long>::Iterator cursor;
        cursor.second = false;
        unsigned int value = (unsigned int)survival.survivalSet.Begin(cursor);
        unsigned int id = value;
        while (cursor.second == 1)
        {
            if (tracked.IndexOf(id) == -1)
            {
                if (tracked.InlineSize() < tracked.capacity())
                {
                    unsigned int *q = tracked.RawLast();
                    *q = value;
                    tracked.RawLastRef() = q + 1;
                }
                else
                {
                    tracked.insert(tracked.end(), id);
                }
            }
            value = (unsigned int)survival.survivalSet.Next(cursor);
            id = value;
        }
    }

    attr->Set(tracked);
    CClientExoApp *app = g_clientExoApp;
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)app->guiSystem;
    if (gui && gui->attr148.Get() && app->GetControlledCreatureArea())
    {
        unsigned int id = (unsigned int)g_clientExoApp->GetControlledCreatureId();
        tracked.push_back(id);
        gui->UpdateSharedMapCreatures(42, &tracked, dt);
    }
}

// FUNCTION: 0x006341C0
int CCParty::ForScript_GetFollowerApproval(unsigned int key)
{
    ECBase::ECDynArray<PartyMemberApproval *> list(*approval.GetValueAddress());
    PartyMemberApproval **first = static_cast<PartyMemberApproval **volatile &>(list.RawFirstRef());
    unsigned int count;
    if (!first)
        count = 0;
    else
        count = (unsigned int)(list.RawLast() - first);
    unsigned int i = 0;
    while (i < count)
    {
        PartyMemberApproval *p = *(first && i < (unsigned int)(list.RawLast() - first)
                                       ? first + (i < (unsigned int)(list.RawLast() - first) ? i : 0)
                                       : &ECBase::ECDynArray<PartyMemberApproval *>::s_default);
        if (!p)
        {
            ++i;
            continue;
        }
        if (p->objectId.Get() == key)
        {
            int r = p->approval.Get();
            return r;
        }
        ++i;
    }
    return 0;
}

// FUNCTION: 0x00634260
void __stdcall CCParty::RebuildSelectionIds(
    ECBase::ECDynArray<unsigned int> &ids,
    SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup> &objects)
{
    ids.Clear(false);
    unsigned int i = 0;
    ECBase::ECDynArray<CCCreature *> *src = objects.GetValueAddress();
    if (CallVectorSize(objects.GetValueAddress()) > 0)
    {
        do
        {
            CCCreature *creature = (*src)[i];
            if (creature)
            {
                unsigned int id = creature->CGameObject_data.Get();
                ids.push_back(id);
            }
            ++i;
        } while (i < CallVectorSize(src));
    }
}

// FUNCTION: 0x006342E0
int CCParty::ForScript_AddNonPartyFollower(unsigned int id)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature == 0)
    {
        return 0;
    }
    if (!nonPartyFollowerIds.VectorContains(id))
    {
        if (!poolMembers.GetValueAddress()->VectorContains(id))
        {
            nonPartyFollowerIds.push_back(id);
            creature->UpdateAILevel();
            creature->lodClass = 0;
            if (!static_cast<unsigned char>(creature->IsActive()))
            {
                creature->SetActive(1);
            }
            g_lodManager.bandPassTimer = -1.0f;
            vf64();
            return 1;
        }
    }
    return 0;
}

// Keep the integer writers visible to VC8 so it can reuse both approval field temporaries.
inline __declspec(noinline) void Gff4::Block::WriteUint32(unsigned int offset, const unsigned int *value)
{
    memcpy(static_cast<unsigned char *>(data) + offset, value, sizeof(*value));
}
inline __declspec(noinline) void Gff4::BlockRef::SetInt32(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int w = field->typeWord;
        bool neg = ((w >> 0x1f) & 1) != 0;
        bool b29 = ((w >> 0x1d) & 1) != 0;
        bool b30 = ((w >> 0x1e) & 1) != 0;
        if (!neg && !b29 && !b30 && (w & 0xffff) == 5)
        {
            block->WriteUint32(field->offset + blockOffset, static_cast<const unsigned int *>(value));
        }
    }
}
inline __declspec(noinline) void Gff4::BlockRef::SetUInt32(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int flags = field->typeWord;
        unsigned char a = (unsigned char)(flags >> 31) & 1;
        if (a)
            return;
        unsigned char b = (unsigned char)(flags >> 29) & 1;
        if (b)
            return;
        unsigned char c = (unsigned char)(flags >> 30) & 1;
        if (c)
            return;
        if ((flags & 0xffff) == 4)
        {
            block->WriteUint32(field->offset + blockOffset, static_cast<const unsigned int *>(value));
        }
    }
}

// FUNCTION: 0x006343A0
void CCParty::WriteToSave()
{
    Gff4::BlockRef root;
    SaveGame *save = g_clientExoApp->saveGame;
    save->GetPartyListStruct(&root);
    if (!root.block)
        return;
    CGameObject::SaveToStruct(&root);
    Gff4::BlockRef memberList;
    root.GetStructListField(&memberList, Gff4::FieldId::SavegamePartyPoolMembers);
    memberList.ResizeList(0);
    {
        unsigned hero = g_clientExoApp->GetParty()->GetHero();
        ECBase::ECDynArray<unsigned> *pool = poolMembers.GetValueAddress();
        ECBase::ECDynArray<unsigned> *active = &activePartyIds;
        memberList.ResizeList(pool->InlineSize() - 1);
        unsigned writtenMembers = 0;
        for (unsigned i = 0; i < active->size(); ++i)
        {
            if ((*active)[i] != hero)
            {
                CCObject *object = g_clientExoApp->GetObjectById((*active)[i]);
                if (object)
                {
                    Gff4::BlockRef entry;
                    memberList.GetStructListElement(&entry, writtenMembers);
                    if (entry.block)
                    {
                        object->GetCreature()->SaveToStruct(&entry);
                        ++writtenMembers;
                    }
                }
            }
        }
        for (unsigned i = 0; i < pool->size(); ++i)
        {
            if ((*pool)[i] != hero && !active->VectorContains((*pool)[i]))
            {
                CCObject *object = g_clientExoApp->GetObjectById((*pool)[i]);
                if (object)
                {
                    Gff4::BlockRef entry;
                    memberList.GetStructListElement(&entry, writtenMembers);
                    if (entry.block)
                    {
                        object->GetCreature()->SaveToStruct(&entry);
                        ++writtenMembers;
                    }
                }
            }
        }
    }
    {
        unsigned leaderId = leader.Get();
        root.SetUInt32(Gff4::FieldId::SavegamePartyLeader, &leaderId);
    }
    {
        unsigned controlledId;
        if (!g_clientExoApp)
            controlledId = -1;
        else
            controlledId = g_clientExoApp->GetControlledCreatureId();
        root.SetUInt32(Gff4::FieldId::SavegameSelectedCharacter, &controlledId);
    }
    Gff4::BlockRef plot = root.GetStructField(Gff4::FieldId::SavegamePlotManager);
    if (plot.block && plotManager)
        plotManager->WriteToSave(&plot);
    if (inventory)
        inventory->Save(&root);
    Gff4::BlockRef seen;
    root.GetStructFieldRef(&seen, Gff4::FieldId::SavegamePartySeenLines);
    if (seen.block)
    {
        unsigned n = seenLines.InlineSize();
        seen.ResizeList(n);
        for (unsigned i = 0; i < n; ++i)
        {
            seen.SetListElementDword(i, reinterpret_cast<int *>(&seenLines[i]));
        }
    }
    if (root.HasField(Gff4::FieldId::SavegamePartyAutoLevelDefault))
    {
        unsigned char value = autoLevelDefault.Get();
        root.SetUInt8(Gff4::FieldId::SavegamePartyAutoLevelDefault, &value);
    }
    if (root.HasField(Gff4::FieldId::SavegamePartyQuickbarLocked))
    {
        unsigned char value = quickbarLocked.Get();
        root.SetUInt8(Gff4::FieldId::SavegamePartyQuickbarLocked, &value);
    }
    if (root.HasField(Gff4::FieldId::SavegamePartyHoldPositions))
    {
        unsigned char value = holdPositions.Get();
        root.SetUInt8(Gff4::FieldId::SavegamePartyHoldPositions, &value);
    }
    if (root.HasField(Gff4::FieldId::SavegamePartyRunInDriveMode))
    {
        unsigned char value = runWalk;
        root.SetUInt8(Gff4::FieldId::SavegamePartyRunInDriveMode, &value);
    }
    if (root.HasField(Gff4::FieldId::SavegameQbarExpansionValue))
    {
        float value = quickbarExpandValue.Get();
        root.SetFloat(Gff4::FieldId::SavegameQbarExpansionValue, &value);
    }
    {
        unsigned value = partyPickerGuiStatus.Get();
        root.SetUInt32(Gff4::FieldId::SavegamePartyPickerGUIStatus, &value);
    }
    {
        unsigned char value = inventory->backpack.Get()->GetSortMode();
        root.SetUInt8(Gff4::FieldId::SavegamePartyBackpackSort, &value);
    }

    if (root.HasField(Gff4::FieldId::SavegamePartyApprovalList))
    {
        Gff4::BlockRef approvals;
        root.GetStructListField(&approvals, Gff4::FieldId::SavegamePartyApprovalList);
        ECBase::ECDynArray<PartyMemberApproval *> entries(*approval.GetValueAddress());
        unsigned n = entries.InlineSize();
        approvals.ResizeList(n);
        Gff4::BlockRef entry(0, 0, 0);
        for (unsigned i = 0; i < n; i++)
        {
            Gff4::BlockRef result;
            entry = *static_cast<Gff4::BlockRef *>(approvals.GetStructListElement(&result, i));
            unsigned objectId = entries[i]->objectId.Get();
            entry.SetUInt32(Gff4::FieldId::SavegamePartyApprovalID, &objectId);
            int value = entries[i]->approval.Get();
            entry.SetInt32(Gff4::FieldId::SavegamePartyApprovalLevel, &value);
            if (entry.HasField(Gff4::FieldId::SavegamePartyApprovalDesc))
                entry.SetTlkString(Gff4::FieldId::SavegamePartyApprovalDesc, entries[i]->desc.GetValueAddress());
        }
    }

    if (root.HasField(Gff4::FieldId::SavegamePartyItemStorageList))
    {
        Gff4::BlockRef items;
        root.GetStructListField(&items, Gff4::FieldId::SavegamePartyItemStorageList);
        Map<unsigned, PartyStoredItem> *stored = &storedItems;
        items.ResizeList(stored->entries.size());
        Map<unsigned, PartyStoredItem>::Iterator cursor;
        if (stored->entries.size() == 0)
            cursor.valid = false;
        else
        {
            cursor.it = stored->entries.begin();
            cursor.valid = true;
        }
        unsigned index = 0;
        while (cursor.valid)
        {
            Gff4::BlockRef entry;
            items.GetStructListElement(&entry, index);
            const PartyStoredItem &item = storedItems.Value(cursor);
            const unsigned &key = storedItems.Key(cursor);
            entry.SetUInt32(Gff4::FieldId::SavegamePartyItemStorageItem, const_cast<unsigned *>(&key));
            entry.SetUInt32(Gff4::FieldId::SavegamePartyItemStorageOwner, const_cast<unsigned *>(&item.ownerId));
            entry.SetUInt32(Gff4::FieldId::SavegamePartyItemStorageSlot, const_cast<unsigned *>(&item.slot));
            entry.SetUInt32(Gff4::FieldId::SavegamePartyItemStorageWeaponset, const_cast<int *>(&item.weaponSet));
            stored->Next(cursor);
            ++index;
        }
    }

    if (root.HasField(Gff4::FieldId::SavegamePartyNewItemList))
    {
        ECBase::ECDynArray<unsigned int> ids(0);
        {
            unsigned n = inventory->backpack.Get()->CountItems();
            for (unsigned i = 0; i < n; ++i)
            {
                CCItem *item = inventory->backpack.Get()->GetItemByIndex(i);
                if (item && item->newlyAcquired.Get())
                {
                    unsigned int id = item->CGameObject_data.Get();
                    ids.push_back(id);
                }
            }
        }
        {
            unsigned n = inventory->plotItems.Get()->CountItems();
            for (unsigned i = 0; i < n; ++i)
            {
                CCItem *item = inventory->plotItems.Get()->GetItemByIndex(i);
                if (item && item->newlyAcquired.Get())
                {
                    unsigned int id = item->CGameObject_data.Get();
                    ids.push_back(id);
                }
            }
        }
        Gff4::BlockRef acquiredItems;
        root.GetStructListField(&acquiredItems, Gff4::FieldId::SavegamePartyNewItemList);
        unsigned acquiredCount = ids.InlineSize();
        acquiredItems.ResizeList(acquiredCount);
        for (unsigned i = 0; i < acquiredCount; ++i)
        {
            Gff4::BlockRef element;
            acquiredItems.GetStructListElement(&element, i);
            element.SetUInt32(Gff4::FieldId::SavegamePartyNewItemID, &ids[i]);
        }
    }
}

// FUNCTION: 0x00634DB0 SmartData::ArrayFromText<ECBase::ECDynArray<unsigned int> >

// FUNCTION: 0x00634F20 ECBase::ECDynArray<CCCreature *>::Clear

// FUNCTION: 0x00635000 SmartData::Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00635080 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00635100 ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray

// FUNCTION: 0x00635180 ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::Resize

// FUNCTION: 0x006351C0 SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00635240 SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006352C0 ECBase::ECDynArray<PartyMemberRecord *>::DeleteAll
template void ECBase::ECDynArray<void *>::DeleteAll(bool);

// FUNCTION: 0x006353D0
template <>
ECBase::ECDynArray<unsigned int> CCParty::VectorUniqueDifference<unsigned int>(
    ECBase::ECDynArray<unsigned int> *exclude, ECBase::ECDynArray<unsigned int> *source)
{
    ECBase::ECDynArray<unsigned int> o(0);
    if (!source->empty())
    {
        unsigned int n = source->InlineSize();
        o.ReserveIfAboveSize(n);
        for (unsigned int i = 0; i < source->size(); i++)
        {
            unsigned int &v = (*source)[i];
            if (!exclude->VectorContains(v))
            {
                unsigned int &p = (*source)[i];
                if (o.IndexOf(p) == -1)
                {
                    o.push_back(p);
                }
            }
        }
    }
    return o;
}

// FUNCTION: 0x006354E0
template <>
void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::SetFromText(void *text)
{
    ECBase::ECDynArray<unsigned int> local(*GetValueAddress());
    SmartData::ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x00635560 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x006355A0
bool CCParty::AppendToSelection(unsigned int id, int unused)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        if (selectedIds.IndexOf(id) == -1)
        {
            selectedIds.push_back(id);
        }
        ECBase::ECDynArray<CCCreature *> *arr = selectedCreatures.GetValueAddress();
        if (arr->IndexOf(creature) == -1)
        {
            arr->push_back(creature);
        }
        selectedCreatures.NotifyObservers();
        return true;
    }
    return false;
}

static __forceinline CCCreature *&GetSelElem(ECBase::ECDynArray<CCCreature *> *sel, unsigned int i)
{
    CCCreature **p = sel->RawFirst();
    unsigned int count = p ? (unsigned int)(sel->RawLast() - p) : 0;
    if (i < count)
    {
        _ReadWriteBarrier();
        return p[i];
    }
    return ECBase::ECDynArray<CCCreature *>::s_default;
}

// FUNCTION: 0x00635630
bool CCParty::SetSelection(ECBase::ECDynArray<unsigned int> *ids, bool clearFirst)
{
    int cnt = ids->RawFirst() == 0 ? 0 : (((int)ids->RawLast() - (int)ids->RawFirst()) >> 2);
    if (cnt == 0)
        return false;
    unsigned int i;
    for (i = 0; i < CallVectorSize(ids); i++)
    {
        if (g_clientExoApp->GetCreatureById((*ids)[i]) == 0)
            return false;
    }
    if (clearFirst)
    {
        selectedIds.Clear(false);
        selectedCreatures.GetValueAddress()->Clear(false);
    }
    i = 0;
    if (i < CallVectorSize(ids))
    {
        ECBase::ECDynArray<unsigned int> &sel = selectedIds;
        ECBase::ECDynArray<CCCreature *> *av = selectedCreatures.GetValueAddress();
        do
        {
            unsigned int *p = &(*ids)[i];
            PushBackUniquePtr(sel, p);
            CCCreature *creature = g_clientExoApp->GetCreatureById((*ids)[i]);
            ECBase::ECDynArray<CCCreature *> *selected = av;
            AppendUnique<CCCreature *>(selected, creature);
            i++;
        } while (i < CallVectorSize(ids));
    }
    selectedCreatures.NotifyObservers();
    return true;
}

// FUNCTION: 0x00635860
void CCParty::SelectAllControllable()
{
    unsigned int i = 0;
    for (;;)
    {
        if (i >= activePartyIds.InlineSize())
        {
            return;
        }
        bool contained = selectedIds.VectorContains(activePartyIds[i]);
        if (!contained)
        {
            CCCreature *c = g_clientExoApp->GetCreatureById(activePartyIds[i]);
            if (c != 0 && c->controllable != 0)
            {
                if (c->IsDead() == 0)
                {
                    this->AppendToSelection(activePartyIds[i], 1);
                }
            }
        }
        i = i + 1;
    }
}

// From src/Game/0x00635960_CCParty_SetApprovalEnabled.cpp
// FUNCTION: 0x00635960
void CCParty::SetApprovalEnabled(unsigned int id, bool enabled)
{
    ECBase::ECDynArray<PartyMemberApproval *> *members = approval.GetValueAddress();
    const unsigned count = members->size();
    PartyMemberApproval *member;
    for (unsigned i = 0; i < count; ++i)
    {
        member = (*members)[i];
        if (member && (unsigned int)ApprovalId(member).Get() == id)
        {
            if (!enabled)
            {
                members->RemoveValue(member);
                delete member;
            }
            goto done;
        }
    }

    if (enabled)
    {
        member = new PartyMemberApproval();
        member->objectId.Set(id);
        members->push_back(member);
    }
done:
    approval.NotifyObservers();
}

// FUNCTION: 0x00635A90
void CCParty::FillSelectedCreatures(
    SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup> *attr,
    ECBase::ECDynArray<unsigned int> &ids, unsigned char flag)
{
    ECBase::ECDynArray<CCCreature *> *selected = attr->GetValueAddress();
    selected->Clear(false);
    for (unsigned int i = 0; i < ids.size(); ++i)
    {
        CCCreature *const creature = g_clientExoApp->GetCreatureById(ids[i]);
        if (creature != 0)
        {
            selected->push_back(creature);
            if (flag && creature->lodClass)
                creature->lodClass = 0;
        }
    }
    attr->NotifyObservers();
}

// FUNCTION: 0x00635B40
void CCParty::RebuildSelectedCreatures()
{
    this->FillSelectedCreatures(&this->selectedCreatures, this->selectedIds, 0);
}

// FUNCTION: 0x00635B60
void CCParty::RebuildBar()
{
    int used = 0;
    int alive = 0;
    int selectedTotal = 0;
    ECBase::ECDynArray<unsigned int> ids(4), summonIds(4);
    ECBase::ECDynArray<SmartData::Attribute<bool> > flags(4), summonFlags(4);
    for (unsigned int i = 0; i < 4; ++i)
    {
        ids[i] = ~0u;
        summonIds[i] = ~0u;
        flags[i].Set(false);
        summonFlags[i].Set(false);
    }
    unsigned int count = activePartyIds.InlineSize();
    for (unsigned int i = 0; i < count && used < 4; ++i)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (creature)
        {
            alive += (static_cast<unsigned char>(creature->IsPickable()) && !creature->IsDead()) ? 1 : 0;
            if (!creature->isSummonedCreature.Get())
            {
                ids[used] = activePartyIds[i];
                summonIds[used] = creature->summonedCreatureId.Get();
                flags[used].Set(selectedIds.VectorContains((*members.GetValueAddress())[used]));
                summonFlags[used].Set(selectedIds.VectorContains(creature->summonedCreatureId.Get()));
                selectedTotal += (flags[used].Get() ? 1 : 0) + (summonFlags[used].Get() ? 1 : 0);
                ++used;
            }
        }
    }
    members.Set(ids);
    summons.Set(summonIds);
    memberSelected.Set(flags);
    summonSelected.Set(summonFlags);
    selectableMemberCount.Set(alive);
    selectedCount.Set(selectedTotal);
}

// FUNCTION: 0x00635FD0
void CCParty::GatherMemberRooms(ECBase::ECDynArray<int> *arr, bool flag)
{
    unsigned int count = activePartyIds.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        CCCreature *c = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (c != 0)
        {
            if (flag)
            {
                c->UpdateRoom();
            }
            int room = c->roomId;
            if (room != -1 && arr->IndexOf(room) == -1)
            {
                arr->push_back(room);
            }
        }
    }
}

// FUNCTION: 0x00636090
void CCParty::ClearPartyPickerList()
{
    this->partyPickerList.GetValueAddress()->DestroyAll(0);
    this->partyPickerList.NotifyObservers();
}

// FUNCTION: 0x006360C0
void CCParty::GetSelectionFiltered(unsigned int flags, std::vector<CCCreature *> *out)
{
    ECBase::ECDynArray<CCCreature *> *sel = selectedCreatures.GetValueAddress();
    for (unsigned i = 0; i < ((std::vector<unsigned int> *)sel)->size(); ++i)
    {
        CCCreature **p = sel->RawFirst();
        CCCreature **a;
        if (i < (p ? (unsigned int)(sel->RawLast() - p) : 0))
        {
            _ReadWriteBarrier();
            a = p + i;
        }
        else
        {
            a = &ECBase::ECDynArray<CCCreature *>::s_default;
        }
        if (*a)
        {
            if (i < (p ? (unsigned int)(sel->RawLast() - p) : 0))
            {
                _ReadWriteBarrier();
                a = sel->RawFirst() + i;
            }
            else
            {
                a = &ECBase::ECDynArray<CCCreature *>::s_default;
            }
            if (!(flags & (*a)->GetEffectsFlags()))
                out->push_back(GetSelElem(sel, i));
        }
    }
}

// FUNCTION: 0x00636180
void CCParty::SetLeader(volatile unsigned int id)
{
    register unsigned int leaderId = id;
    CCParty *self = this;
    CCCreature *creature = g_clientExoApp->GetCreatureById(leaderId);
    if (creature != 0)
    {
        self->leader.Set(leaderId);
        if (creature->appearance->gender == 2)
            g_tlkTable->SetGender(DAT_00AF1111);
        else
            g_tlkTable->SetGender(DAT_00AF1110);
        ECBase::ECDynArray<unsigned int> &ids = self->activePartyIds;
        if (ids.VectorContains(const_cast<unsigned int &>(id)))
        {
            if (ids[0] != leaderId)
            {
                ids.RemoveValue(const_cast<unsigned int &>(id));
                ids.InsertAt(const_cast<unsigned int &>(id), 0);
                self->RebuildSelectedCreatures();
                self->RebuildBar();
            }
        }
    }
}

// FUNCTION: 0x00636250
void CCParty::ForgetStoredItem(unsigned int itemId)
{
    std::map<unsigned int, PartyStoredItem> &m = this->storedItems.entries;
    if (m.find(itemId) != m.end())
    {
        m.erase(itemId);
    }
}

// FUNCTION: 0x006362E0 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x006367D0 SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00636850 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x006368F0
unsigned char CCParty::SetSelection(unsigned int id, unsigned char click, int arg)
{
    unsigned char result = 0;
    if (selectedIds.InlineSize())
    {
        if (selectedIds.InlineSize() == 1 && selectedIds[0] == id)
            return 0;
        CCCreature *creature = g_clientExoApp->GetCreatureById(selectedIds[0]);
        if (creature)
        {
            ECBase::ECDynArray<unsigned int> *triggers = &creature->triggerSet;
            if (triggers)
            {
                for (unsigned int i = 0; i < triggers->size(); ++i)
                {
                    CCTrigger *trigger = g_clientExoApp->GetTriggerById((*triggers)[i]);
                    if (trigger)
                        trigger->OnExit(true);
                }
            }
            unsigned int &previous = selectedIds[0];
            if (previous != (volatile unsigned int &)id)
            {
                creature->playerSteering->Reset();
                creature->SetLookAtOffset(0.0f, 0.0f);
            }
        }
        selectedIds.Clear(false);
    }
    if (id != (unsigned int)-1)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(id);
        if (creature)
        {
            selectedIds.push_back(id);
            ECBase::ECDynArray<unsigned int> *triggers = &creature->triggerSet;
            if (triggers)
            {
                for (unsigned int i = 0; i < triggers->size(); ++i)
                {
                    CCTrigger *trigger = g_clientExoApp->GetTriggerById((*triggers)[i]);
                    if (trigger)
                        trigger->OnEnter(true);
                }
            }
            result = 1;
            creature->RefreshInputEffectGroups();
        }
        if (id != leader.Get() && g_clientExoApp->GetModule() && g_clientExoApp->GetModule()->field_0x498)
        {
            TutorialControl *tutorial = g_clientExoApp->GetModule()->field_0x498;
            tutorial->SendEvent(0x424, 0);
        }
    }
    FillSelectedCreatures(&selectedCreatures, selectedIds, 0);
    if (partyFollow)
        partyFollow->ResetCatchUp(this);
    if (result == 1 && click == 1)
    {
        GUI::GUIManager::Get()->PlayGUISound(0x2b, L"Click");
    }
    return result;
}

// FUNCTION: 0x00636C00
void CCParty::SelectFirstControllable()
{
    unsigned int i = 0;
    while (i < activePartyIds.InlineSize())
    {
        unsigned int *q = i < activePartyIds.InlineSize() ? activePartyIds.RawFirst() + i
                                                          : &ECBase::ECDynArray<unsigned int>::s_default;
        CCCreature *c = g_clientExoApp->GetCreatureById(*q);
        if (c != 0 && c->controllable != 0 && c->IsDead() == 0)
        {
            SetSelection(activePartyIds[i], 1, 1);
            return;
        }
        ++i;
    }
}

// FUNCTION: 0x00636CD0
bool CCParty::CycleSelection(int step)
{
    CClientExoApp *app = g_clientExoApp;
    CCParty *self = this;
    if (app == 0)
    {
        return false;
    }
    ECBase::ECDynArray<unsigned int> *vec = self->members.GetValueAddress();
    if (!self->members.GetValueAddress()->empty())
    {
        volatile unsigned int local = (unsigned int)app->GetControlledCreatureId();
        unsigned int count = vec->InlineSize();
        unsigned int index = vec->IndexOf(const_cast<const unsigned int &>(local));
        if (index != 0xffffffff)
        {
            unsigned int *p;
            CCCreature *creature;
            do
            {
                do
                {
                    do
                    {
                        index = (index + count + step) % count;
                        p = &(*vec)[index];
                    } while (*(int *)p == -1);
                    p = &(*vec)[index];
                    if (*p == local)
                        goto done;
                    p = &(*vec)[index];
                    creature = g_clientExoApp->GetCreatureById(*p);
                } while (!creature->controllable);
            } while (creature->IsDead() != 0);
        done:
            unsigned int *q = static_cast<unsigned int *>(vec->At(index));
            self->SetSelection(*q, 1, 1);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00636E20
bool CCParty::HandleMessage_SelectNextCharacterMessage(int message)
{
    return CycleSelection(1);
}

// FUNCTION: 0x00636E30
bool CCParty::HandleMessage_SelectPreviousCharacterMessage(void *message)
{
    return CycleSelection(-1);
}

static __forceinline float Distance2DSq(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f d;
    d.v = _mm_sub_ps(a.v, b.v);
    float z = 0.0f;
    return d.x * d.x + d.y * d.y + z * z;
}

// FUNCTION: 0x00636E40
bool CCParty::HandleMessage_ToggleFullPartySelectMessage(void *message)
{
    int count = 0;
    unsigned int i = 0;
    for (;;)
    {
        if (!(i < activePartyIds.InlineSize()))
            break;
        CCCreature *creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (creature != 0)
        {
            if (!creature->IsDead())
                count++;
        }
        i++;
    }
    if ((int)selectedIds.InlineSize() == count)
    {
        if (0 < selectedIds.InlineSize())
        {
            this->SetSelection(selectedIds[0], 0, 1);
            return true;
        }
    }
    else
    {
        this->SelectAllControllable();
    }
    return true;
}

// FUNCTION: 0x00636F50
bool CCParty::HandleMessage_ApplyPartyPickerChangesMessage(void *message)
{
    CCModule *mod = g_clientExoApp->GetModule();
    unsigned int a3 = mod->CGameObject_data.Get();
    ECBase::ECDynArray<PartyPickerEntry *> *list = this->partyPickerList.GetValueAddress();
    unsigned int count = list->InlineSize();
    unsigned int i = 0;
    unsigned int id;
    int want = 0;
    FollowerInfo *f = 0;
    int state = 0;
    CScriptEvent *ev = 0;
    AIMaster *am = 0;
    for (; i < count; ++i)
    {
        id = (*list)[i]->id.Get();
        want = (*list)[i]->wantState.Get();
        f = &LookupFollower(this->followerStates, id);
        state = f->state;
        if (want != state && g_clientExoApp->GetCreatureById(id) != 0)
        {
            if (want == 1)
            {
                if (state == 2)
                {
                    ev = new CScriptEvent();
                    ev->creator = a3;
                    ev->SetObject(0, id);
                    ev->type = 0x42;
                    am = g_clientExoApp->aiMaster;
                    am->AddEventDeltaTime(0, 0, (int)a3, (int)a3, 10, ev);
                }
            }
            else if (want == 2 && state == 1)
            {
                ev = new CScriptEvent();
                ev->creator = a3;
                ev->SetObject(0, id);
                ev->type = 0x43;
                am = g_clientExoApp->aiMaster;
                am->AddEventDeltaTime(0, 0, (int)a3, (int)a3, 10, ev);
            }
        }
    }
    this->ClearPartyPickerList();
    ev = new CScriptEvent();
    ev->creator = a3;
    ev->type = 0x47;
    am = g_clientExoApp->aiMaster;
    am->AddEventDeltaTime(0, 0, (int)a3, (int)a3, 10, ev);
    return true;
}

static __forceinline SmartData::Attribute<unsigned> *FindSelectionToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    return static_cast<SmartData::Attribute<unsigned> *>(
        manager->FindRoot(manager->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name))));
}

// FUNCTION: 0x00637220
void CCParty::OnSelectionChanged()
{
    RebuildSelectionIds(selectedIds, selectedCreatures);
    for (unsigned i = 0; i < selectedCreatures.GetValueAddress()->InlineSize(); ++i)
    {
        CCCreature *creature = (*selectedCreatures.GetValueAddress())[i];
        if (creature)
        {
            creature->UpdateRoom();
            creature->userSelected.Set(true);
        }
    }

    ECBase::ECDynArray<unsigned> removed = VectorUniqueDifference(&selectedIds, &activePartyIds);
    for (unsigned index = 0; index < removed.InlineSize(); ++index)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(removed[index]);
        if (creature)
            creature->userSelected.Set(false);
    }
    unsigned controlledId = -1;
    if (!selectedCreatures.GetValueAddress()->empty())
    {
        CCCreature *first = (*selectedCreatures.GetValueAddress())[0];
        if (first)
            controlledId = first->CGameObject_data.Get();
    }
    SetControlled(controlledId);

    CClientExoApp *app = g_clientExoApp;
    if (app->pausedFlag.Get())
    {
        int mode = app->GetGameMode();
        if (mode == 0 || mode == 1)
            g_clientExoApp->keyboard.UpdateCharacterInfo(this, 0.0f, 1);
    }
    RebuildBar();
    SmartData::Attribute<unsigned> *root = FindSelectionToken(L"SelectedChar");
    if (static_cast<SmartData::IAttribute *>(root) != &SmartData::g_nullAttribute)
    {
        int id;
        if (!g_clientExoApp)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        root->Set(id);
    }
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (gui)
        gui->SetSelectedChar(g_clientExoApp->GetControlledCreatureId());
}

// FUNCTION: 0x00637460
bool CCParty::IsObjectInMemberRoom(void *obj)
{
    CCObject *o = (CCObject *)obj;
    CCPlaceable *room = o->AsPlaceable();
    ECBase::ECDynArray<int> v(0);
    this->GatherMemberRooms(&v, false);
    for (unsigned int i = 0; i < v.InlineSize(); ++i)
    {
        int id = o->roomId;
        if (id == v[i])
        {
            return true;
        }
        if (room != 0)
        {
            id = room->roomId1;
            if (id == v[i])
            {
                return true;
            }
            id = room->roomId2;
            if (id == v[i])
            {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x00637560
int CCParty::Add(unsigned int id)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature == 0)
        return 0;
    if (activePartyIds.VectorContains(id) || nonPartyFollowerIds.VectorContains(id))
        return 0;
    creature->playerId = owningPlayerId;
    creature->ForScript_SetGroupId(joinGroupId);

    // Companions join sorted by charType; the leader and charType 1 go first.
    unsigned char charType = creature->charType;
    bool added = false;
    if (charType != 1 && id != leader.Get())
    {
        if (charType == 0)
        {
            activePartyIds.push_back(id);
            added = true;
        }
        else
        {
            for (unsigned int i = 0; i < activePartyIds.InlineSize(); ++i)
            {
                CClientExoApp *app = g_clientExoApp;
                unsigned int *member = (unsigned int *)activePartyIds.At(i);
                CCCreature *other = app->GetCreatureById(*member);
                if (other != 0 && charType < other->charType)
                {
                    activePartyIds.InsertAt(id, i);
                    added = true;
                    break;
                }
            }
        }
    }
    else
    {
        activePartyIds.InsertAt(id, 0);
        added = true;
    }
    if (!added)
        activePartyIds.push_back(id);

    unsigned int count = activePartyIds.Count();
    if (count == 1)
    {
        leader.Set(id);
        SetSelection(id, 0, count);
    }

    for (unsigned int i = 0; i < memberRecords.size(); ++i)
    {
        if ((*memberRecords.GetOrDefault(i))->creatureId == creature->CGameObject_data.Get())
            goto haveRecord;
    }
    memberRecords.push_back(new PartyMemberRecord(creature->CGameObject_data.Get()));
haveRecord:
    creature->UpdateAILevel();
    creature->lodClass = 0;
    if (!creature->IsActive())
        creature->SetActive(true);
    g_lodManager.bandPassTimer = -1.0f;
    creature->UpdatePortrait();
    creature->CreateOffscreenIndicatorFloaty();
    creature->UpdatePlotMarker();
    RebuildSelectedCreatures();
    UpdateSurvival();
    vf64();
    return 1;
}

// FUNCTION: 0x006377E0
int CCParty::Remove(unsigned int id, int force)
{
    ECBase::ECDynArray<unsigned int> *ids = &this->activePartyIds;
    if (!ids->VectorContains(id))
    {
        return 1;
    }
    if (force == 0)
    {
        if (ids->InlineSize() <= 1)
        {
            return 0;
        }
    }
    ids->RemoveValue(id);
    notifications.SetLevelUp(id, 0);

    unsigned int controlled;
    if (g_clientExoApp == 0)
    {
        controlled = 0xffffffff;
    }
    else
    {
        controlled = (unsigned int)g_clientExoApp->GetControlledCreatureId();
    }
    if (id == controlled)
    {
        if (ids->InlineSize() != 0)
        {
            SetSelection(*(unsigned int *)ids->At(0), 0, 1);
        }
        else
        {
            SetSelection(0xffffffff, 0, 1);
        }
    }

    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        creature->playerId = (int)0xffffffff;
        if (ids->InlineSize() != 0)
        {
            CClientExoApp *app = g_clientExoApp;
            CCCreature *other = app->GetCreatureById(*(unsigned int *)ids->At(0));
            if (other != 0)
            {
                other->stats.Get()->GuiAbilitiesRemoveIfOwner(4, creature);
            }
        }
        creature->UpdateAILevel();
        creature->userSelected.Set(false);
        creature->SetUnavailableLevels(0);
        creature->lodClass = 1;
        creature->UpdatePartyAreaSlot();
        if (!IsInCamp())
        {
            creature->ReleasePortrait();
        }
        creature->RemoveFloaty();
        creature->UpdatePlotMarker();
    }
    RebuildSelectedCreatures();

    if (selectedCreatures.GetValueAddress()->VectorContains(creature))
    {
        GetArrayValue(selectedCreatures)->RemoveValue(creature);
        selectedCreatures.NotifyObservers();
    }
    UpdateSurvival();
    vf64();
    return 1;
}

// FUNCTION: 0x006379B0
int CCParty::DefineSaveStruct(Gff4::RootedFile *param_1)
{
    Gff4::Template t8(0x59545250);
    CGameObject::DefineObjectIdField(&t8, param_1);
    AddFieldInline(t8, 0x3f4c, SaveSchema::MakeCRL1Template(param_1) | 0xc0000000);
    unsigned int v;
    v = PlotManager::BuildSaveTemplate(param_1);
    AddFieldInline(t8, 0x4010, v | 0x40000000);
    AddFieldInline(t8, 0x4077, 0x80000004);
    Inventory::SaveSchema(&t8, param_1);
    AddFieldInline(t8, 0x3f96, 4);
    AddFieldInline(t8, 0x3f8e, 4);
    AddFieldInline(t8, 0x3fa3, 0);
    AddFieldInline(t8, 0x3fa4, 0);
    AddFieldInline(t8, 0x3fa5, 0);
    AddFieldInline(t8, 0x3fa6, 0);
    AddFieldInline(t8, 0x3fb6, 8);
    AddFieldInline(t8, 0x3f92, 4);
    AddFieldInline(t8, 0x3fab, 0);

    Gff4::Template tB(0x56525041);
    AddFieldInline(tB, 0x3f94, 4);
    AddFieldInline(tB, 0x3f95, 5);
    AddFieldInline(tB, 0x3fa9, 0x11);
    v = param_1->AddTemplate(&tB);
    AddFieldInline(t8, 0x3f93, v | 0xc0000000);

    Gff4::Template tA(0x54495450);
    AddFieldInline(tA, 0x3f9c, 4);
    AddFieldInline(tA, 0x3f9d, 4);
    AddFieldInline(tA, 0x3f9e, 4);
    AddFieldInline(tA, 0x3f9f, 4);
    v = param_1->AddTemplate(&tA);
    AddFieldInline(t8, 0x3fa0, v | 0xc0000000);

    Gff4::Template tC(0x494e5450);
    AddFieldInline(tC, 0x3fa1, 4);
    v = param_1->AddTemplate(&tC);
    AddFieldInline(t8, 0x3fa2, v | 0xc0000000);

    return (int)param_1->AddTemplate(&t8);
}

// FUNCTION: 0x00637D50
void CCParty::Load()
{
    SaveGame *saveGame = g_clientExoApp->saveGame;
    Gff4::BlockRef root;
    saveGame->GetPartyListStruct(&root);
    if (root.block)
    {
        Gff4::BlockRef entry;
        entry.block = 0;
        entry.blockOffset = 0;
        entry.offset = 0;
        Gff4::BlockRef creatures;
        root.GetStructListField(&creatures, Gff4::FieldId::SavegamePartyPoolMembers);
        if (creatures.block)
        {
            unsigned int count = creatures.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef element;
                entry = *static_cast<Gff4::BlockRef *>(creatures.GetStructListElement(&element, i));
                if (entry.block)
                {
                    unsigned int noId = 0xffffffff;
                    unsigned int id = entry.GetRawDword(Gff4::FieldId::ObjectID, &noId);
                    if (!g_clientExoApp->GetCreatureById(id))
                    {
                        CCCreature *creature = new CCCreature(id, 0, 1);
                        if (creature)
                        {
                            if (!creature->Load(0, 0, &entry, 1))
                                delete creature;
                            else
                                creature->RestoreState();
                        }
                    }
                }
            }
        }

        {
            unsigned int current = leader.Get();
            SetLeader(root.GetRawDword(Gff4::FieldId::SavegamePartyLeader, &current));
        }
        {
            unsigned int noId = 0xffffffff;
            controlledIdAcrossLoad = root.GetRawDword(Gff4::FieldId::SavegameSelectedCharacter, &noId);
        }

        Gff4::BlockRef plot = root.GetStructField(Gff4::FieldId::SavegamePlotManager);
        if (plot.block)
        {
            EnsurePlotManager();
            if (plotManager)
                plotManager->Load(&plot);
        }

        if (inventory)
        {
            InventoryFlagsLoadGuard guard;
            inventory->Load(&root);
        }

        Gff4::BlockRef seen;
        root.GetStructFieldRef(&seen, Gff4::FieldId::SavegamePartySeenLines);
        if (seen.block)
        {
            unsigned int count = seen.GetListCount();
            seenLines.resize(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                unsigned int *line = seenLines.GetOrDefault(i);
                *line = seen.GetListElementDword(i);
            }
        }

        unsigned char flag;
        if (root.HasField(Gff4::FieldId::SavegamePartyAutoLevelDefault))
        {
            flag = 0;
            autoLevelDefault.Set(root.GetUInt8(Gff4::FieldId::SavegamePartyAutoLevelDefault, &flag) == 1);
        }
        if (root.HasField(Gff4::FieldId::SavegamePartyQuickbarLocked))
        {
            flag = 0;
            quickbarLocked.Set(root.GetUInt8(Gff4::FieldId::SavegamePartyQuickbarLocked, &flag) == 1);
        }
        if (root.HasField(Gff4::FieldId::SavegamePartyHoldPositions))
        {
            flag = 0;
            holdPositions.Set(root.GetUInt8(Gff4::FieldId::SavegamePartyHoldPositions, &flag) == 1);
        }
        if (root.HasField(Gff4::FieldId::SavegamePartyRunInDriveMode) &&
            !root.IsFieldUnset(Gff4::FieldId::SavegamePartyRunInDriveMode))
        {
            flag = 0;
            runWalk = root.GetUInt8(Gff4::FieldId::SavegamePartyRunInDriveMode, &flag) == 1;
        }
        if (root.HasField(Gff4::FieldId::SavegameQbarExpansionValue) &&
            !root.IsFieldUnset(Gff4::FieldId::SavegameQbarExpansionValue))
        {
            float expand = 0.0f;
            quickbarExpandValue.Set(root.GetFloat(Gff4::FieldId::SavegameQbarExpansionValue, expand));
        }
        {
            unsigned int status = 2;
            partyPickerGuiStatus.Set(root.GetRawDword(Gff4::FieldId::SavegamePartyPickerGUIStatus, &status));
        }

        if (!root.IsFieldUnset(Gff4::FieldId::SavegamePartyBackpackSort))
        {
            unsigned int noSort = 0;
            unsigned char sort =
                root.GetUInt8(Gff4::FieldId::SavegamePartyBackpackSort, reinterpret_cast<unsigned char *>(&noSort));
            Backpack *backpack = *inventory->backpack.GetValueAddress();
            backpack->sortMode.Set(sort);
        }

        if (root.HasField(Gff4::FieldId::SavegamePartyApprovalList))
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SavegamePartyApprovalList);
            if (list.block)
            {
                Gff4::BlockRef approvalEntry;
                approvalEntry.block = 0;
                approvalEntry.blockOffset = 0;
                approvalEntry.offset = 0;
                unsigned int count = list.GetListCount();
                unsigned int i = 0;
                if (i < count)
                {
                    unsigned int noFollower = 0;
                    unsigned int noApproval = 0;
                    do
                    {
                        Gff4::BlockRef element;
                        approvalEntry = *static_cast<Gff4::BlockRef *>(list.GetStructListElement(&element, i));
                        LocString description;
                        int follower = approvalEntry.GetRawDword(Gff4::FieldId::SavegamePartyApprovalID, &noFollower);
                        int approvalValue =
                            approvalEntry.GetRawDword(Gff4::FieldId::SavegamePartyApprovalLevel, &noApproval);
                        if (approvalEntry.HasField(Gff4::FieldId::SavegamePartyApprovalDesc) &&
                            !approvalEntry.IsFieldUnset(Gff4::FieldId::SavegamePartyApprovalDesc))
                        {
                            unsigned int noText = 0;
                            approvalEntry
                                .GetTlkString(Gff4::FieldId::SavegamePartyApprovalDesc,
                                              *reinterpret_cast<const LocString *>(&noText))
                                .CopyTo(&description);
                        }
                        SetApprovalEnabled(follower, true);
                        ModifyFollowerApproval(follower, approvalValue);
                        ForScript_SetFollowerApprovalDescription(follower, description);
                    } while (++i < count);
                }
            }
        }

        if (root.HasField(Gff4::FieldId::SavegamePartyItemStorageList))
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SavegamePartyItemStorageList);
            unsigned int count = list.GetListCount();
            unsigned int i = 0;
            if (i < count)
            {
                unsigned int noKey = 0;
                unsigned int noOwner = 0;
                unsigned int noSlot = 0;
                unsigned int noWeaponSet = 0;
                do
                {
                    Gff4::BlockRef element;
                    list.GetStructListElement(&element, i);
                    unsigned int key = element.GetRawDword(Gff4::FieldId::SavegamePartyItemStorageItem, &noKey);
                    unsigned int ownerId = element.GetRawDword(Gff4::FieldId::SavegamePartyItemStorageOwner, &noOwner);
                    unsigned int slot = element.GetRawDword(Gff4::FieldId::SavegamePartyItemStorageSlot, &noSlot);
                    int weaponSet = element.GetRawDword(Gff4::FieldId::SavegamePartyItemStorageWeaponset, &noWeaponSet);
                    PartyStoredItem item;
                    item.ownerId = ownerId;
                    item.slot = slot;
                    item.weaponSet = weaponSet;
                    storedItems.entries[key] = item;
                } while (++i < count);
            }
        }

        if (root.HasField(Gff4::FieldId::SavegamePartyNewItemList))
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SavegamePartyNewItemList);
            unsigned int count = list.GetListCount();
            unsigned int i = 0;
            if (i < count)
            {
                unsigned int noItem = 0;
                do
                {
                    Gff4::BlockRef element;
                    list.GetStructListElement(&element, i);
                    unsigned int id = element.GetRawDword(Gff4::FieldId::SavegamePartyNewItemID, &noItem);
                    if (g_clientExoApp)
                    {
                        CCItem *item = g_clientExoApp->GetItemById(id);
                        if (item)
                            item->newlyAcquired.Set(true);
                    }
                } while (++i < count);
            }
        }
    }
    vf64();
}

// FUNCTION: 0x00638560
void CCParty::RestoreSelection()
{
    if (this->controlledIdAcrossLoad != 0xffffffff)
    {
        this->SetSelection(this->controlledIdAcrossLoad, 0, 1);
    }
}

// FUNCTION: 0x00638580
void CCParty::BuildPartyPickerList()
{
    bool found;
    CCCreature *creature;
    PartyPickerEntry *slot;
    this->ClearPartyPickerList();
    unsigned int heroId = this->GetHero();
    creature = g_clientExoApp->GetCreatureById(heroId);
    slot = new PartyPickerEntry();
    PartyPickerEntry *entry = slot;
    if (entry && creature)
    {
        entry->id.Set(heroId);
        entry->tag.Set(creature->tagText);
        entry->wantState.Set(7);
        LocString *nm = (LocString *)creature->nameAttribute.GetValueAddress();
        entry->name.Set(*nm);
        entry->creature.Set(creature);
        ECBase::ECDynArray<PartyPickerEntry *> *list = this->partyPickerList.GetValueAddress();
        list->push_back(slot);
    }
    ECBase::ECString tableName(g_partyPickerName);
    if (g_clientExoApp->GetModule())
    {
        tableName = g_clientExoApp->GetModule()->GetPartyPicker();
    }
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTableByName(&tableName);
    if (table)
    {
        int row;
        int count = table->vf14();
        for (row = 0; row < count; row++)
        {
            ECBase::ECString tag;
            if (table->GetStringByIndices(row, 2, &tag))
            {
                ECBase::ECDynArray<unsigned int> *pool = this->poolMembers.GetValueAddress();
                unsigned int n = pool->InlineSize();
                found = false;
                for (unsigned int i = 0; i < n; i++)
                {
                    unsigned int id = (*pool)[i];
                    CCCreature *c = g_clientExoApp->GetObjectById(id)->GetCreature();
                    if (c && c->tagText == tag)
                    {
                        slot = new PartyPickerEntry();
                        PartyPickerEntry *e = slot;
                        if (e)
                        {
                            found = true;
                            e->id.Set(id);
                            e->tag.Set(tag);
                            e->wantState.Set(this->followerStates.Find(id)->state);
                            LocString *nm2 = (LocString *)c->nameAttribute.GetValueAddress();
                            e->name.Set(*nm2);
                            e->creature.Set(c);
                            ECBase::ECDynArray<PartyPickerEntry *> *list2 = this->partyPickerList.GetValueAddress();
                            list2->push_back(slot);
                        }
                    }
                }
                if (!found)
                {
                    slot = new PartyPickerEntry();
                    PartyPickerEntry *e = slot;
                    if (e)
                    {
                        e->id.Set((unsigned int)-1);
                        e->tag.Set(tag);
                        e->wantState.Set(0);
                        e->creature.Set((CCCreature *)0);
                        ECBase::ECDynArray<PartyPickerEntry *> *list3 = this->partyPickerList.GetValueAddress();
                        list3->push_back(slot);
                    }
                }
            }
        }
    }
    this->partyPickerList.NotifyObservers();
}

// FUNCTION: 0x006389F0
void CCParty::MoveGroupTo(float *point, bool run)
{
    ECBase::ECDynArray<CCCreature *> selection(0);
    GetSelectionFiltered(0x81, &selection);
    if (!selection.RawFirst() || !selection.size())
        return;

    CCCreature *leader = g_clientExoApp->GetControlledCreature();
    leader->MoveToLocation(reinterpret_cast<Math::Vector4f *>(point), run, 0.0f, 1, 0);

    Math::Vector4f direction;
    direction.v = _mm_sub_ps(_mm_load_ps(point), leader->position.v);
    if (direction.x == 0.0f && direction.y == 0.0f && direction.z == 0.0f)
    {
        direction.v = leader->orientation.v;
    }
    else
    {
        Math::Vector4f tmp;
        direction.v = Vector3::Normalized(&tmp, &direction)->v;
    }

    CCCreature *__restrict orient = leader;
    float dot =
        orient->orientation.y * direction.y + orient->orientation.x * direction.x + orient->orientation.z * direction.z;
    if (dot < 0.0f)
        g_clientExoApp->GetParty()->FlipFormationSide();

    unsigned int leaderId = leader->CGameObject_data.Get();
    int count = selection.size();
    Math::Vector4f pt;
    pt.v = _mm_load_ps(point);
    float leaderDist = Distance2DSq(leader->position, pt);
    float lastDist = Distance2DSq(selection[count - 1]->position, *reinterpret_cast<const Math::Vector4f *>(point));
    int delay = (lastDist < leaderDist) ? 300 : 0;

    bool inCombat = leader->IsInCombat();
    for (int i = 0; i < count; ++i)
    {
        CCCreature *creature = selection[i];
        if (creature->CGameObject_data.Get() == leaderId)
            continue;
        Math::Vector4f destination(0.0f, 0.0f, 0.0f);
        unsigned int followerId = creature->CGameObject_data.Get();
        int slot = GetFollowerSlot(followerId, leaderId);
        PartyFollow::SlotLocation(leaderId, point, &direction.x, slot, creature, creature->GetArea(), &destination.x,
                                  0);
        int order = slot + 1 < count ? slot + 1 : count;
        int wait = order * 300 + delay;
        if (inCombat)
            wait /= 5;
        creature->MoveToLocation(&destination, run, 0.0f, 1, wait);
    }
}

// FUNCTION: 0x00638D10
void CCParty::ForScript_StorePartyInventory(CCPlaceable *target)
{
    CCParty *self = this;
    if (target != 0)
    {
        ItemLocation *container = *self->inventory->backpack.GetValueAddress();
        ItemLocation *local88 = *target->inventory.GetValueAddress();
        {
            ItemIteratorHandle it(container);
            while (IteratorValidByte(it))
            {
                CCItem *r = IteratorCurrent(it);
                if (r != 0)
                {
                    ItemLocationKey position = it.GetLocation();
                    unsigned int key = IteratorCurrentId(it);
                    PartyStoredItem &item = storedItems.entries[key];
                    AssignStored(item, StoredValue(CGameObject_data.Get()));
                }
                IteratorNext(it);
            }
        }
        InventoryFlagsGuard guard;
        ItemLocation::MoveAllItems(container, local88);
        inventory->backpack.NotifyObservers();
        target->inventory.NotifyObservers();
        target->SetObjectInteractive(1);
    }
}

// FUNCTION: 0x00638EB0
void CCParty::ForScript_StoreFollowerInventory(CCCreature *follower, CCPlaceable *target)
{
    if (follower != 0 && target != 0)
    {
        ItemLocation *container = *follower->equipment.GetValueAddress();
        ItemLocation *local88 = *target->inventory.GetValueAddress();
        {
            ItemIteratorHandle it(container);
            while (IteratorValidBool(it))
            {
                CCItem *r = IteratorCurrent(it);
                if (r != 0)
                {
                    ItemLocationKey position = it.GetLocation();
                    unsigned int key = IteratorCurrentId(it);
                    PartyStoredItem *__restrict item = &storedItems.entries[key];
                    item->ownerId = follower->CGameObject_data.Get();
                    item->slot = position.slot;
                    item->weaponSet = position.set;
                }
                IteratorNext(it);
            }
        }
        InventoryFlagsGuard guard;
        ItemLocation::MoveAllItems(container, local88);
        follower->equipment.NotifyObservers();
        target->inventory.NotifyObservers();
        target->SetObjectInteractive(1);
    }
}

// FUNCTION: 0x00639070
void CCParty::ForScript_RestorePartyInventory(CCPlaceable *storage)
{
    if (storage != 0)
    {
        SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup> *srcAttr = &storage->inventory;
        ItemLocation *src = *srcAttr->GetValueAddress();
        Backpack *dst = *inventory->backpack.GetValueAddress();
        ECBase::ECDynArray<CCItem *> items(0);
        {
            ItemIteratorHandle it(src);
            while (IteratorValidBool(it))
            {
                unsigned int key = IteratorCurrentId(it);
                if (storedItems.entries.find(key) != storedItems.entries.end())
                {
                    unsigned int key2 = IteratorCurrentId(it);
                    if (storedItems.entries[key2].ownerId == CGameObject_data.Get())
                    {
                        CCItem *item = IteratorCurrent(it);
                        items.push_back(item);
                    }
                }
                IteratorNext(it);
            }
        }
        InventoryFlagsGuard guard;
        for (unsigned int i = 0; i < items.size(); ++i)
        {
            ItemLocation::MoveItemFindingPlace(items[i], dst);
        }
        srcAttr->NotifyObservers();
        inventory->backpack.NotifyObservers();
    }
}

// FUNCTION: 0x00639290
void CCParty::ForScript_RestoreFollowerInventory(CCCreature *follower, CCPlaceable *storage)
{
    if (follower && storage)
    {
        struct
        {
            SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup> *source;
            ItemLocation *destination;
            SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> *target;
        } locations;
        locations.source = &storage->inventory;
        ItemLocation *container = *locations.source->GetValueAddress();
        locations.target = &follower->equipment;
        locations.destination = *locations.target->GetValueAddress();
        RestoreEntry currentEntry;
        ECBase::ECDynArray<CCItem *> list(0);
        RestoreFlagsGuard guard(this, follower, container, list, currentEntry);
        for (unsigned int u = 0; u < list.size(); ++u)
        {
            CCItem *current = list[u];
            currentEntry.id = current->CGameObject_data.Get();
            PartyStoredItem *item = &storedItems.entries[currentEntry.id];
            ItemLocationKey position;
            position.slot = item->slot;
            position.set = item->weaponSet;
            ItemLocation::MoveItemTo(current, locations.destination, &position);
        }
        locations.source->NotifyObservers();
        locations.target->NotifyObservers();
    }
}

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, SelectNextCharacterMessage, &CCParty::HandleMessage>
    SelectNextCharacterHandler;

template <> inline SelectNextCharacterHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCParty::HandleMessage_SelectNextCharacterMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, SelectPreviousCharacterMessage,
                                                        &CCParty::HandleMessage>
    SelectPreviousCharacterHandler;

template <> inline SelectPreviousCharacterHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCParty::HandleMessage_SelectPreviousCharacterMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, ToggleFullPartySelectMessage, &CCParty::HandleMessage>
    ToggleFullPartySelectHandler;

template <> inline ToggleFullPartySelectHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCParty::HandleMessage_ToggleFullPartySelectMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, ApplyPartyPickerChangesMessage,
                                                        &CCParty::HandleMessage>
    ApplyPartyPickerChangesHandler;

template <> inline ApplyPartyPickerChangesHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCParty::HandleMessage_ApplyPartyPickerChangesMessage);
}

// FUNCTION: 0x00639530 MessageFactoryRegistry::RegisterText<HideAlertMessage>

// FUNCTION: 0x006395F0 MessageFactoryRegistry::RegisterText<HideUberAlertMessage>

// FUNCTION: 0x006396B0
void CCParty::RegisterHandler_SelectNextCharacterMessage()
{
    SelectNextCharacterHandler *h;
    void *mem = ::operator new(sizeof(SelectNextCharacterHandler));
    if (mem != 0)
    {
        h = new (mem) SelectNextCharacterHandler();
    }
    else
    {
        h = 0;
    }
    if (!(SelectNextCharacterMessage::GetType::s_guard & 1))
    {
        SelectNextCharacterMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SelectNextCharacterMessage::s_classInfo, h);
}

// FUNCTION: 0x00639730
void CCParty::RegisterHandler_SelectPreviousCharacterMessage()
{
    SelectPreviousCharacterHandler *h;
    void *mem = ::operator new(0x10);
    if (mem != 0)
    {
        h = new (mem) SelectPreviousCharacterHandler();
    }
    else
    {
        h = 0;
    }
    if (!(SelectPreviousCharacterMessage::GetType::s_guard & 1))
    {
        SelectPreviousCharacterMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SelectPreviousCharacterMessage::s_classInfo, h);
}

// FUNCTION: 0x006397B0
void CCParty::RegisterHandler_ToggleFullPartySelectMessage()
{
    ToggleFullPartySelectHandler *h;
    void *mem = ::operator new(sizeof(ToggleFullPartySelectHandler));
    if (mem != 0)
    {
        h = new (mem) ToggleFullPartySelectHandler();
    }
    else
    {
        h = 0;
    }
    if (!(ToggleFullPartySelectMessage::GetType::s_guard & 1))
    {
        ToggleFullPartySelectMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleFullPartySelectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ToggleFullPartySelectMessage::s_classInfo, h);
}

// FUNCTION: 0x00639830
void CCParty::RegisterHandler_ApplyPartyPickerChangesMessage()
{
    ApplyPartyPickerChangesHandler *h;
    void *mem = ::operator new(sizeof(ApplyPartyPickerChangesHandler));
    if (mem != 0)
    {
        h = new (mem) ApplyPartyPickerChangesHandler();
    }
    else
    {
        h = 0;
    }
    if (!(ApplyPartyPickerChangesMessage::GetType::s_guard & 1))
    {
        ApplyPartyPickerChangesMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ApplyPartyPickerChangesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ApplyPartyPickerChangesMessage::s_classInfo, h);
}

// FUNCTION: 0x006398B0
CCParty::CCParty(const CCParty &)
    : CGameObject(DAT_00B59405, 0xffffffff), partyPickerGuiStatus(0), autoLevelDefault(false), quickbarLocked(false),
      holdPositions(false), quickbarExpandValue(0.0f), members(ECBase::ECDynArray<unsigned int>(0)),
      memberSelected(ECBase::ECDynArray<SmartData::Attribute<bool> >(0)), summons(ECBase::ECDynArray<unsigned int>(0)),
      summonSelected(ECBase::ECDynArray<SmartData::Attribute<bool> >(0)), unk138(ECBase::ECDynArray<unsigned int>(0)),
      selectableMemberCount(0), selectedCount(0), selectedChar(0), selectedIds(0),
      selectedCreatures(ECBase::ECDynArray<CCCreature *>(0)), maxMembers(0), survivalSkill(0), capturedOnDeath(false),
      leader(0), hero(0), memberRecords(0), activePartyIds(0), poolMembers(ECBase::ECDynArray<unsigned int>(0)),
      nonPartyFollowerIds(0), partyPickerList(ECBase::ECDynArray<PartyPickerEntry *>(0)),
      trackedCreatures(ECBase::ECDynArray<unsigned int>(0)), inCamp(false), seenLines(0),
      approval(ECBase::ECDynArray<PartyMemberApproval *>(0)), unk320(0.0f), unk324(0.0f), unk328(0.0f), survival()
{
}

// Header-defined in-class virtuals of CCParty (emitted after CCParty::CCParty(const CCParty&)).
// FUNCTION: 0x00639D30 CCParty::GetClassInfo
// FUNCTION: 0x00639D40 CCParty::GetItemContainer
// FUNCTION: 0x00639DA0
inline unsigned int CCParty::GetOwnerId()
{
    return CGameObject_data.Get();
}

// FUNCTION: 0x00639DB0
bool CCParty::Deselect(unsigned int id)
{
    bool result = false;
    ECBase::ECDynArray<unsigned int> *ids = &this->selectedIds;
    if (ids->VectorContains(id))
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(id);
        if (creature != 0)
        {
            if (ids->Count() <= 1)
            {
                this->CycleSelection(1);
            }
            else
            {
                ids->RemoveValue(id);
                this->selectedCreatures.GetValueAddress()->RemoveValue(creature);
                this->selectedCreatures.NotifyObservers();
            }
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x00639E50
void CCParty::Select(unsigned int id, bool add)
{
    bool bVar2 = false;
    CCCreature *obj = g_clientExoApp->GetCreatureById(id);
    if (obj != 0 && obj->controllable != 0)
    {
        if (obj->IsDead() == 0)
        {
            bVar2 = true;
        }
    }
    if (add)
    {
        if (IsSelected(id))
        {
            unsigned int n =
                selectedIds.RawFirst() ? (unsigned int)(selectedIds.RawLast() - selectedIds.RawFirst()) : 0;
            if (n > 1)
                Deselect(id);
        }
        else if (bVar2)
        {
            AppendToSelection(id, 1);
        }
    }
    else
    {
        if (bVar2)
        {
            if (SetSelection(id, 1, 1) != 0)
            {
                CScriptEvent *ev = new CScriptEvent();
                ev->type = 0x59;
                ev->creator = id;
                ev->target = id;
                obj->RunEventScript(ev);
            }
        }
    }
}

// FUNCTION: 0x00639F80
void CCParty::OnNotify(void *message)
{
    OnSelectionChanged();
}

template __declspec(noinline) void std::_Tree<
    std::_Tset_traits<unsigned long, std::less<unsigned long>, std::allocator<unsigned long>, true> >::clear();

// FUNCTION: 0x00639F90
bool CCParty::HandleMessage_SelectCharacterMessage(SelectCharacterMessage *message)
{
    this->Select(message->characterId, false);
    return true;
}

// FUNCTION: 0x00639FB0
bool CCParty::HandleMessage_SelectPartyMemberIndexMessage(SelectPartyMemberIndexMessage *msg)
{
    unsigned short index = msg->partyMemberIndex;
    ECBase::ECDynArray<unsigned int> *array = members.GetValueAddress();
    if (index < array->InlineSize())
        Select((*array)[index], msg->toggleSelection);
    return true;
}

// FUNCTION: 0x0063A020
int CCParty::AddToPool(unsigned int id, int state)
{
    if (!this->poolMembers.GetValueAddress()->VectorContains(id))
    {
        unsigned int creatureId = id;
        CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
        if (creature == 0)
        {
            if (creatureId != 0xffffffff)
                g_clientExoApp->GetObjectById(creatureId);
            return 0;
        }
        GetArrayValue(poolMembers)->push_back(id);
        SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *st = &creature->stats;
        if (st->Get()->GetAutoLevelUp() != 2)
        {
            unsigned char b = this->autoLevelDefault.Get();
            st->Get()->ForScript_SetAutoLevelUp(b);
        }
        FollowerInfo info;
        info.state = state;
        std::pair<const unsigned int, FollowerInfo> entry(creatureId, info);
        this->followerStates.insert(entry);
        creature->EnsurePartyTactics();
        creature->JoinPartyInventory(this->inventory);
        st->Get()->EnsureCreatureAbilities();
        unsigned int heroId = this->GetHero();
        CCCreature *hc = g_clientExoApp->GetCreatureById(heroId);
        if (hc != 0)
        {
            hc->stats.Get()->GuiAbilitiesAddIfNotOwner(4, creature);
        }
        if (creature->charType == 1)
        {
            this->SetHero(creature);
        }
        else
        {
            if (creature->tagText == L"gen00fl_dog")
            {
                LocString *loc = (LocString *)creature->nameAttribute.GetValueAddress();
                this->dogName = *loc->GetText();
            }
        }
    }
    else
    {
        this->followerStates.Find(id)->state = state;
    }
    this->vf64();
    return 1;
}

// FUNCTION: 0x0063A240
CCParty *CCParty::Clone()
{
    return new CCParty(*this);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, SelectCharacterMessage, &CCParty::HandleMessage>
    SelectCharacterHandler;

template <> inline SelectCharacterHandler::MemberFunctionMessageHandler();

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, SelectPartyMemberIndexMessage, &CCParty::HandleMessage>
    SelectPartyMemberIndexHandler;

template <> inline SelectPartyMemberIndexHandler::MemberFunctionMessageHandler();

// FUNCTION: 0x0063A2B0
void CCParty::RegisterHandler_SelectCharacterMessage()
{
    SelectCharacterHandler *h;
    void *mem = ::operator new(sizeof(SelectCharacterHandler));
    if (mem != 0)
    {
        h = new (mem) SelectCharacterHandler();
    }
    else
    {
        h = 0;
    }
    if (!(SelectCharacterMessage::GetType::s_guard & 1))
    {
        SelectCharacterMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SelectCharacterMessage::s_classInfo, h);
}

// The compiler emits this covariant return adjuster for MessageReceiver::Clone.
// FUNCTION: 0x0063A330
void CCParty::RegisterHandler_SelectPartyMemberIndexMessage()
{
    SelectPartyMemberIndexHandler *h;
    void *mem = ::operator new(sizeof(SelectPartyMemberIndexHandler));
    if (mem != 0)
    {
        h = new (mem) SelectPartyMemberIndexHandler();
    }
    else
    {
        h = 0;
    }
    if (!(SelectPartyMemberIndexMessage::GetType::s_guard & 1))
    {
        SelectPartyMemberIndexMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberIndexMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SelectPartyMemberIndexMessage::s_classInfo, h);
}

template <> inline SelectCharacterHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCParty::HandleMessage_SelectCharacterMessage);
}

template <> inline SelectPartyMemberIndexHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCParty::HandleMessage_SelectPartyMemberIndexMessage);
}

// FUNCTION: 0x0063A3B0 CCParty::Clone

static __forceinline void RegisterRootToken(const ECBase::ECString &name, SmartData::IAttribute *attr)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    const unsigned int hash = Crc32Wide(name.c_str(), name.size());
    tm->SetRoot(hash, attr);
    tm->tokens.SetMemberName(const_cast<ECBase::ECString *>(&name), hash);
}

// FUNCTION: 0x0063A3C0
CCParty::CCParty(int playerId, unsigned int objectId)
    : CGameObject(DAT_00B59405, objectId), maxLevel(0), members(ECBase::ECDynArray<unsigned int>(0)),
      memberSelected(ECBase::ECDynArray<SmartData::Attribute<bool> >(0)), summons(ECBase::ECDynArray<unsigned int>(0)),
      summonSelected(ECBase::ECDynArray<SmartData::Attribute<bool> >(0)), unk138(ECBase::ECDynArray<unsigned int>(0)),
      selectedChar(0xffffffff), selectedCreatures(ECBase::ECDynArray<CCCreature *>(0)), maxMembers(4),
      controlledIdAcrossLoad(0xffffffff), sideFlipTimer(0.0f), poolMembers(ECBase::ECDynArray<unsigned int>(0)),
      partyPickerList(ECBase::ECDynArray<PartyPickerEntry *>(0)), trackedCreatures(ECBase::ECDynArray<unsigned int>(0)),
      followerStates(FollowerInfo()), approval(ECBase::ECDynArray<PartyMemberApproval *>(0)), unk320(0.0f),
      unk324(0.0f), unk328(0.0f), storedItems(PartyStoredItem()), formationSide(1), runWalk(1), inventoryFullFlag(0),
      inventoryFullTelemetrySent(false)
{
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    CGameObject_data.Set(objects->AddObject(CGameObject_data.Get(), reinterpret_cast<GameObject *>(this)));
    joinGroupId = 0;
    leader.Set(0xffffffff);
    hero.Set(0xffffffff);
    plotManager = 0;
    partyFollow = new PartyFollow();
    followAccumulator = 0.0f;
    owningPlayerId = playerId;
    inventory = new Inventory(CGameObject_data.Get(), 9, 12);

    AddNamedMember(L"Leader", &leader);
    AddNamedMember(L"Hero", &hero);
    AddNamedMember(L"Members", &members);
    AddNamedMember(L"MemberSelected", &memberSelected);
    AddNamedMember(L"Summons", &summons);
    AddNamedMember(L"SummonSelected", &summonSelected);
    AddNamedMember(L"PoolMembers", &poolMembers);
    AddNamedMember(L"SelectableMemberCount", &selectableMemberCount);
    AddNamedMember(L"SelectedCount", &selectedCount);
    AddNamedMember(L"InCamp", &inCamp);

    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> *membersAttr = &members;
    membersAttr->GetValueAddress()->resize(4);
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool> >, SmartData::IndexedMemberLookup>
        *memberSelectedAttr = &memberSelected;
    memberSelectedAttr->GetValueAddress()->Resize(4);
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> *summonsAttr = &summons;
    summonsAttr->GetValueAddress()->resize(4);
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool> >, SmartData::IndexedMemberLookup>
        *summonSelectedAttr = &summonSelected;
    summonSelectedAttr->GetValueAddress()->Resize(4);

    AddNamedMember(L"Backpack", &inventory->backpack);
    AddNamedMember(L"BackpackSize", &inventory->backpack.Get()->itemCount);
    AddNamedMember(L"BackpackMaxSize", &inventory->backpack.Get()->maxItems);
    AddNamedMember(L"BackpackSort", &inventory->backpack.Get()->sortMode);
    AddNamedMember(L"PlotItems", &inventory->plotItems);
    AddNamedMember(L"Money", &inventory->money);
    AddNamedMember(L"TrackedCreatures", &trackedCreatures);
    AddNamedMember(L"Alerts", &notifications.alerts);
    AddNamedMember(L"UberAlerts", &notifications.uberAlerts);
    AddNamedMember(L"CapturedOnDeath", &capturedOnDeath);
    AddNamedMember(L"AutoLevelDefault", &autoLevelDefault);
    AddNamedMember(L"QuickbarLocked", &quickbarLocked);
    AddNamedMember(L"HoldPositions", &holdPositions);
    AddNamedMember(L"QuickbarExpandValue", &quickbarExpandValue);
    AddNamedMember(L"PartyPickerList", &partyPickerList);
    AddNamedMember(L"PartyPickerGUIStatus", &partyPickerGuiStatus);
    AddNamedMember(L"MaxMembers", &maxMembers);
    AddNamedMember(L"SurvivalSkill", &survivalSkill);
    AddNamedMember(L"Approval", &approval);

    RegisterRootToken(L"SelectedChar", &selectedChar);

    MessageFactoryRegistry::Get()->RegisterText<HideAlertMessage>(L"HideAlertMessage");
    MessageFactoryRegistry::Get()->RegisterText<HideUberAlertMessage>(L"HideUberAlertMessage");

    heroEquipmentChanged = 1;

    C2DASource *limitsTable = g_rules->gdaStore->FindTable(0x62);
    C2DASource *thresholdTable = g_rules->gdaStore->FindTable(0xa4);
    if (limitsTable != 0 && thresholdTable != 0)
    {
        float maximum;
        if (limitsTable->GetFloatByRowId(0x13, 0x61d4debf, &maximum))
        {
            int rowCount = thresholdTable->vf14();
            for (int i = 0; i < rowCount; ++i)
            {
                int threshold;
                if (!thresholdTable->GetIntByRowIndex(i, 0xa0f02e99, &threshold))
                {
                    break;
                }
                if (threshold > static_cast<int>(maximum))
                {
                    break;
                }
                maxLevel = i;
            }
        }
    }

    g_clientExoApp->keyboard.ShowLoading();
}

// FUNCTION: 0x0063B830
void CCParty::RegisterMessageHandlers()
{
    CCParty *self = (CCParty *)MessageRegistry::Get();
    self->RegisterHandler_SelectCharacterMessage();
    self = (CCParty *)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (CCParty *)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (CCParty *)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberIndexMessage();
    self = (CCParty *)MessageRegistry::Get();
    self->RegisterHandler_ToggleFullPartySelectMessage();
    self = (CCParty *)MessageRegistry::Get();
    self->RegisterHandler_ToggleHoldPartyMessage();
    self = (CCParty *)MessageRegistry::Get();
    self->RegisterHandler_HideAlertMessage();
    self = (CCParty *)MessageRegistry::Get();
    self->RegisterHandler_HideUberAlertMessage();
    self = (CCParty *)MessageRegistry::Get();
    self->RegisterHandler_ApplyPartyPickerChangesMessage();
    self = (CCParty *)MessageRegistry::Get();
    self->RegisterHandler_ToggleRunWalkMessage();
}

static __forceinline void RemoveSelectedRoot(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->RemoveRoot(tm->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void ClearPartyRoot(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

// FUNCTION: 0x0063B8B0
int CCParty::RemoveFromPartyPool(unsigned int id, bool force)
{
    ECBase::ECDynArray<unsigned int> *pool = GetArrayValue(poolMembers);
    if (!pool->VectorContains(id))
    {
        return 0;
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (!force)
    {
        if (pool->InlineSize() <= 1)
        {
            return 0;
        }
        if (creature != 0 && creature->charType == 1)
        {
            return 0;
        }
    }
    GetArrayValue(poolMembers)->RemoveValue(id);
    this->followerStates.erase(id);
    if (creature != 0)
    {
        creature->DestroyTactics();
        creature->CreateBackpack();
        CCCreatureStats *s = creature->stats.Get();
        s->UnregisterAttributes();
    }
    if (this->hero.Get() == id)
    {
        this->hero.Set((unsigned int)-1);
    }
    this->vf64();
    return 1;
}

// FUNCTION: 0x0063B9A0
void CCParty::SetFollowerState(unsigned int id, int state)
{
    switch (state)
    {
    case 0:
        if (Remove(id, 0))
        {
            RemoveFromPartyPool(id, false);
        }
        return;
    case 1:
    case 7:
        AddToPool(id, state);
        Add(id);
        return;
    case 2:
    case 3:
    case 5:
        if (Remove(id, 0))
        {
            AddToPool(id, state);
        }
        return;
    }
}

// FUNCTION: 0x0063BA30
void CCParty::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CCParty::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x0063BA50
CCParty::~CCParty()
{
    RemoveSelectedRoot(L"SelectedChar");
    ClearPartyRoot(L"Party");
    while (activePartyIds.InlineSize() != 0)
    {
        Remove(activePartyIds[0], true);
    }
    while (poolMembers.GetValueAddress()->InlineSize() != 0)
    {
        RemoveFromPartyPool((*poolMembers.GetValueAddress())[0], true);
    }
    if (inventory != 0)
    {
        delete inventory;
        inventory = 0;
    }
    if (plotManager != 0)
    {
        delete plotManager;
        plotManager = 0;
    }
    if (partyFollow != 0)
    {
        delete partyFollow;
        partyFollow = 0;
    }
    g_clientExoApp->keyboard.Refresh();
    memberRecords.DeleteAll(false);
    approval.GetValueAddress()->DestroyAll(0);
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    objects->RemoveObject(CGameObject_data.Get());
    ClearPartyPickerList();
}

MapWithDescriptor DAT_00c342dc((LocString()));

MapWithDescriptor DAT_00c34314((LocString()));

MapWithDescriptor DAT_00c3434c((LocString()));

MapWithDescriptor DAT_00c34384((LocString()));

// FUNCTION: 0x00AD0810 `dynamic initializer for 'DAT_00c342dc''
// FUNCTION: 0x00AD0840 `dynamic initializer for 'DAT_00c34314''
// FUNCTION: 0x00AD0870 `dynamic initializer for 'DAT_00c3434c''
// FUNCTION: 0x00AD08A0 `dynamic initializer for 'DAT_00c34384''
// FUNCTION: 0x00AD6BB0 `dynamic atexit destructor for 'DAT_00c342dc''
// FUNCTION: 0x00AD6BC0 `dynamic atexit destructor for 'DAT_00c34314''
// FUNCTION: 0x00AD6BD0 `dynamic atexit destructor for 'DAT_00c3434c''
// FUNCTION: 0x00AD6BE0 `dynamic atexit destructor for 'DAT_00c34384''

const float CCParty::s_replanSeconds = 0.5f;
