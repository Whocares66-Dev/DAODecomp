#include "dao_vc8_intrin.h"
#include <windows.h>
#include <new>
#include "CCItem.h"
#include "CCObject.h"
#include "CGameObject.h"
#include "CItem.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCModule.h"
#include "CCParty.h"
#include "Inventory.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CRules.h"
#include "Clock.h"
#include "ObjectTimer.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Equipment.h"
#include "SlotItemLocation.h"
#include "ItemLocation.h"
#include "ItemPossessor.h"
#include "ItemMove.h"
#include "CreatureProperty.h"
#include "CGameEffect.h"
#include "EffectList.h"
#include "EffectMatcherVector.h"
#include "CScriptEvent.h"
#include "CResGFF.h"
#include "CResRef.h"
#include "ResRef.h"
#include "LocString.h"
#include "TlkString.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"
#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
#include "GUI/GUIManager.h"
#include "MessageRegistry.h"
#include "RepairItemMessage.h"
#include "AttachRuneToItemMessage.h"
#include "DetachRuneFromItemMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Stub.h"
#include "CAppearance.h"
#include "Resources.h"
#include "CExoGFF.h"
#include "ECFileAccess/Aliases.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"

Messages::ClassInfo CCItem::s_classInfo = {-1, 0};

#define NOMINMAX

#ifdef GetClassInfo
#undef GetClassInfo
#endif

#ifdef RegisterClass
#undef RegisterClass
#endif

#ifdef GetObject
#undef GetObject
#endif

__forceinline Messages::Private::MessageHandler::MessageHandler()
{
}

extern CRules *g_rules;

extern CClientExoApp *g_clientExoApp;

extern unsigned int g_inventoryFlags;

extern const unsigned char DAT_00B593FD;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData
{
bool operator==(Attribute<int> &, Attribute<int> &);
}

template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() throw()
{
    return this->value;
}

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() throw()
{
    return this->value;
}

template <>
inline __declspec(noinline) ECBase::ECDynArray<SmartData::Attribute<int> > *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup>::GetValueAddress()
{
    return &this->value;
}

template <>
inline __declspec(noinline) ECBase::ECDynArray<unsigned int> *SmartData::Attribute<
    ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::GetValueAddress()
{
    return &this->value;
}

template <> ECBase::ECDynArray<SmartData::Attribute<int> >::ECDynArray(unsigned int);

template <> void ECBase::ECDynArray<int>::Clear(bool release);

template <> void ECBase::ECDynArray<SmartData::Attribute<int> >::Clear(bool release);

template <> bool ECBase::ECDynArray<SmartData::Attribute<int> >::Contains(const SmartData::Attribute<int> &value);

template <> int ECBase::ECDynArray<SmartData::Attribute<int> >::IndexOf(const SmartData::Attribute<int> &value);

template <> void std::vector<unsigned int>::push_back(const unsigned int &value);
template <> void std::vector<int>::push_back(const int &value);

template <>
inline __declspec(noinline) std::vector<int>::iterator std::vector<int>::insert(std::vector<int>::iterator _Where,
                                                                                const int &_Val)
{
    size_type _Off = size() == 0 ? 0 : _Where - begin();
    const int saved = _Val;
    insert(_Where, (size_type)1, saved);
    return (begin() + _Off);
}

template <> inline __declspec(noinline) void std::vector<CCItem *>::push_back(CCItem *const &value)
{
    CCItem *saved = value;
    this->insert(this->end(), saved);
}

template <> void std::vector<SmartData::Attribute<int> >::push_back(const SmartData::Attribute<int> &value);

template <> std::vector<SmartData::Attribute<int> >::size_type std::vector<SmartData::Attribute<int> >::size() const;

template <> std::vector<CGameEffect *>::size_type std::vector<CGameEffect *>::size() const;

template <>
ECBase::ECDynArray<SmartData::Attribute<int> > &ECBase::ECDynArray<SmartData::Attribute<int> >::operator=(
    const ECBase::ECDynArray<SmartData::Attribute<int> > &other);

namespace
{

__forceinline void GetWearer(unsigned int id, CCCreature *&out)
{
    out = g_clientExoApp->GetCreatureById(id);
}

__forceinline bool HasRunes(ScriptVariableTable *table)
{
    if (!table)
        return false;
    int key[2] = {0, 13};
    return table->ForScript_GetLocalInt((const ScriptVariableKey *)key) != 0;
}

inline bool ItemMatchesWearer(CCItem *item, CCItem *self)
{
    return item->CGameObject_data.Get() == self->CGameObject_data.Get();
}

__forceinline float GetCreaturePropertyValue(CreatureProperties &props, unsigned int index)
{
    if (index < props.InlineSize() && *props.GetOrDefault(index) != 0)
        return (*props.GetProperty(index))->GetTotal();
    return 0.0f;
}

__forceinline void PushBackMatcher(EffectMatcherVector &matchers, EffectMatcher::Predicate fn, unsigned int id,
                                   bool flag)
{
    EffectMatcher m;
    m.fn = (void *)fn;
    m.arg = id;
    m.flag = flag;
    matchers.PushBack(&m);
}

typedef void (Gff4::Template::*SchemaAddField)(unsigned int, Gff4::TypeWord);
__forceinline void AddSchemaField(Gff4::Template *schema, unsigned int id, int word)
{
    (schema->*reinterpret_cast<SchemaAddField>(static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(
                  &Gff4::Template::AddField)))(id, Gff4::TypeWord(word));
}

__forceinline void SetIntAttr(SmartData::Attribute<int> &attr, int v)
{
    attr.Set(v);
}

__forceinline unsigned char GetItemVariation(const CCItem *item)
{
    return item->variation;
}

__forceinline unsigned char GetItemHeraldry(const CCItem *item)
{
    return item->heraldry;
}

typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::NoMemberLookup> PropAttrOpaque;
typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, SmartData::NoMemberLookup> RuneAttrOpaque;

__forceinline ECBase::ECDynArray<SmartData::Attribute<int> > *GetPropArrayOpaque(
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup> &attr)
{
    return reinterpret_cast<PropAttrOpaque *>(&attr)->GetValueAddress();
}

__forceinline ECBase::ECDynArray<unsigned int> *GetRuneArrayOpaque(
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> &attr)
{
    return reinterpret_cast<RuneAttrOpaque *>(&attr)->GetValueAddress();
}

typedef SmartData::Attribute<int, SmartData::PointerMemberLookup> IntAttrOpaque;

__forceinline int GetIntAttrOpaque(SmartData::Attribute<int> &attr)
{
    return reinterpret_cast<IntAttrOpaque *>(&attr)->Get();
}

__forceinline void PushBackInt(ECBase::ECDynArray<int> &v, const int &val)
{
    if (v.InlineSize() < v.capacity())
    {
        int *p = v.RawLast();
        *p = val;
        v.RawLastRef() = p + 1;
    }
    else
    {
        v.insert(v.end(), val);
    }
}

} // namespace

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, RepairItemMessage, &CCItem::HandleMessage>
    RepairItemHandler;

template <> inline RepairItemHandler::MemberFunctionMessageHandler()
{
    typedef bool (CCItem::*Callback)(void *);
    *reinterpret_cast<Callback *>(&handlerFn) = &CCItem::HandleMessage_RepairItemMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, AttachRuneToItemMessage, &CCItem::HandleMessage>
    AttachRuneHandler;

template <> inline AttachRuneHandler::MemberFunctionMessageHandler()
{
    typedef bool (CCItem::*Callback)(AttachRuneToItemMessage *);
    *reinterpret_cast<Callback *>(&handlerFn) = &CCItem::HandleMessage_AttachRuneToItemMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, DetachRuneFromItemMessage, &CCItem::HandleMessage>
    DetachRuneHandler;

template <> inline DetachRuneHandler::MemberFunctionMessageHandler()
{
    typedef bool (CCItem::*Callback)(DetachRuneFromItemMessage *);
    *reinterpret_cast<Callback *>(&handlerFn) = &CCItem::HandleMessage_DetachRuneFromItemMessage;
}

typedef ECBase::ECDynArray<SmartData::Attribute<int> > PropertyArray;

struct PropertyArrayReserve : PropertyArray
{
    void FUN_00756510(unsigned int count);
};

template <> void std::vector<unsigned int>::resize(unsigned int count, unsigned int value);

template <> void ECBase::ECDynArray<int>::ReserveIfAboveSize(unsigned int count);

template <> void *ECBase::ECDynArray<unsigned int>::At(unsigned int index);

__forceinline unsigned ReadDword(Gff4::BlockRef *source, unsigned id, unsigned initial, unsigned &storage)
{
    storage = initial;
    return source->GetRawDword(id, &storage);
}

__forceinline bool ReadByte(Gff4::BlockRef *source, unsigned id, unsigned initial, unsigned &storage)
{
    storage = initial;
    unsigned char *byte = reinterpret_cast<unsigned char *>(&storage);
    *byte = source->GetUInt8(id, byte) != 0;
    return *reinterpret_cast<bool *>(&storage);
}

__forceinline CResRef MakeResRef(const ECBase::ECString *name)
{
    return CResRef(*name);
}

__forceinline CCItem *CreateItemFromTemplate(const CResRef &rr, const ECBase::ECString &empty)
{
    return CCItem::CreateFromTemplate((void *)&rr, (void *)&empty);
}

// FUNCTION: 0x0069EC40
void CCItem::RemoveAllEffectsCallback(void *item)
{
    static_cast<CCItem *>(item)->RemoveAllEffects();
}

// FUNCTION: 0x0069EC50
void CCItem::ApplyAllEffectsCallback(void *item)
{
    static_cast<CCItem *>(item)->ApplyAllEffects(0);
}

// FUNCTION: 0x006A4440
unsigned char CCItem::IsDroppableByte(CCItem *item)
{
    return item->droppable;
}

// FUNCTION: 0x006A9600
int CCItem::GetReservationCount()
{
    unsigned int *p = reservations.RawFirst();
    if (p == 0)
        return 0;
    return (int)(reservations.RawLast() - p);
}

// FUNCTION: 0x006AEC10
void CCItem::ReleaseReservation(unsigned int creatureId)
{
    reservations.RemoveValue(creatureId);
}

// FUNCTION: 0x007141A0
LocString CCItem::GetDescription()
{
    return *description.GetValueAddress();
}

// FUNCTION: 0x00743990
ECBase::ECString CCItem::GetIconName()
{
    return *icon.GetValueAddress();
}

// FUNCTION: 0x00752B10
void CCItem::SetBaseItem(unsigned short baseItem)
{
    CItem::SetBaseItem(baseItem);
    this->vf64();
}

// FUNCTION: 0x00752B40
void CCItem::Update()
{
    unsigned __int64 t = Clock::Microseconds();
    objectTimer->Update();
    static_cast<SEffectsHolder *>(this)->UpdateEffects();
    StepCommands((int)t, (int)(t >> 32));
}

// FUNCTION: 0x00752B80
void CCItem::ReleaseAnimation()
{
    AnimBase *anim = (AnimBase *)GetAnimation();
    if (anim != 0)
    {
        anim->Unload();
    }
}

// FUNCTION: 0x00752BA0
void CCItem::SetStackSize(int size)
{
    stackSize.Set(size);
    vf64();
}

// FUNCTION: 0x00752BD0
void CCItem::SetUnique(int unique)
{
    this->unique.Set(unique);
}

// FUNCTION: 0x00752BF0
void CCItem::SetIrremovable(bool value)
{
    irremovable.Set(value);
    if (location != 0)
    {
        location->ReAddItem(this);
    }
}

// FUNCTION: 0x00752C30
void CCItem::SetIndestructible(bool value)
{
    indestructible.Set(value);
    if (location != 0)
    {
        location->ReAddItem(this);
    }
    vf64();
}

// FUNCTION: 0x00752C70
int CCItem::GetBaseItemType()
{
    return baseItemType;
}

// FUNCTION: 0x00752C80
bool CCItem::GetShowMaterial()
{
    return showMaterial != 0;
}

// FUNCTION: 0x00752C90
void CCItem::ForScript_DestroyObject(int param_1)
{
    if (param_1 == 0)
    {
        ItemLocation::RemoveItemFromItsLocation(this, -1);
    }
    CCObject::ForScript_DestroyObject(param_1);
}

// FUNCTION: 0x00752CD0
bool CCItem::HandleMessage_RepairItemMessage(void *message)
{
    {
        GUI::GUIManager::Get()->PlayGUISound(0x4d, L"Click");
    }
    damaged.Set(0);
    return true;
}

// FUNCTION: 0x00752D60
bool CCItem::IsCurrentVfxProperty(int propertyId)
{
    return propertyId == currentVfxPropertyId;
}

// FUNCTION: 0x00752D80
void CCItem::SetAbilityId(unsigned int id)
{
    abilityId.Set(id);
    if (location != 0)
    {
        location->ReAddItem(this);
    }
    vf64();
}

// FUNCTION: 0x00752DC0 CCItem::StaticClassInfo

// FUNCTION: 0x00752E20
void CCItem::SetDescription(LocString description)
{
    this->description.Set(description);
}

// FUNCTION: 0x00752E90
void CCItem::InitDefaults(int baseItem)
{
    vf68();
    static_cast<SmartData::SmartObject *>(this)->RegisterClass();
    static_cast<CItem *>(this)->SetBaseItem((unsigned short)baseItem);
    abilityId.Set(200000);
    if (location != 0)
    {
        location->ReAddItem(this);
    }
    vf64();
    recipeId.Set(0);
    infiniteStock.Set(false);
    droppable = 0;
    stealable = 0;
    materialType.Set(0);
    materialProgression.Set(0);
    location = 0;
    wearerId = 0xffffffff;
    unk4AC = 0;
    defaultAmmo.Set(false);
    damaged.Set(0);
    unique.Set(0);
    newlyAcquired.Set(false);
    irremovable.Set(false);
    indestructible.Set(false);
    currentVfxPropertyId = 200000;
    currentVfxPower = 0;
    cost.Set(0);
    baseCost = 0;
    storeFlag.Set(0);
    bodyTintMaskOverride = 0;
    bodyTintOverride = 0;
    recipeId.Set(0);
    invSubgroup = 0;
}

// FUNCTION: 0x00753030
CCArea *CCItem::GetArea()
{
    CCArea *area = 0;
    if (location != 0)
    {
        CCObject *obj = g_clientExoApp->GetObjectById(location->ownerId);
        if (obj != 0)
        {
            area = obj->GetArea();
        }
    }
    return area;
}

// FUNCTION: 0x00753070
int CCItem::GetMaxStackSize()
{
    int local = 0;
    g_rules->GetInt(6, baseItemRow, 0x39974122, &local);
    return local;
}

// FUNCTION: 0x007530A0
unsigned int CCItem::GetStatColumnHash(int statId)
{
    C2DASource *table = g_rules->gdaStore->FindTable(0x6d);
    unsigned int result = 0;
    if (table != 0)
    {
        ECBase::ECString s;
        table->GetStringByRowId(statId, 0xb49ca166, &s);
        result = ((ECBase::ECString *)&s)->ToLowerAscii().Crc32();
    }
    return result;
}

// FUNCTION: 0x00753170
int CCItem::GetSoundVariation()
{
    int result = 0;
    C2DASource *table = g_rules->gdaStore->FindTable(6);
    if (table != 0)
    {
        table->GetIntByRowId(baseItemRow, 0xec2488dc, &result);
    }
    return result;
}

// FUNCTION: 0x007531C0
int CCItem::GetRequirementCount()
{
    int count = 0;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(6);
    if (table)
    {
        int firstProperty = 0;
        table->GetIntByRowId(GetBaseItem(), 0x4f10f824, &firstProperty);
        if (firstProperty)
        {
            ++count;
            int secondProperty = 0;
            table->GetIntByRowId(GetBaseItem(), 0x643dabe7, &secondProperty);
            if (secondProperty)
                ++count;
        }
    }
    return count;
}

// FUNCTION: 0x00753250
void CCItem::SetDamaged(int value)
{
    if (wearerId == 0xffffffff)
    {
        damaged.Set(value);
        if (location != 0)
        {
            location->ReAddItem(this);
        }
        vf64();
    }
}

// FUNCTION: 0x007532A0
int CCItem::GetPiercingType()
{
    int result = 0;
    if (g_rules != 0)
    {
        g_rules->GetInt(6, baseItemRow, 0x97f088c1, &result);
    }
    return result;
}

// FUNCTION: 0x007532D0
unsigned int CCItem::GetRuneSlotMask()
{
    return runeSlotMask.Get();
}

// FUNCTION: 0x00753670
void CCItem::SetPropertyEffectId(unsigned index, int effectId)
{
    propertyEffectIds[index] = effectId;
}

// FUNCTION: 0x007536C0
void CCItem::SetPropertyVfxId(unsigned index, int vfxId)
{
    propertyVfxIds[index] = vfxId;
}

// FUNCTION: 0x00753710
int CCItem::ReadEntryFields(CResGFF *gff, unsigned int *structHandle)
{
    int success = 0;
    int stackSizeValue = stackSize.Get();
    SetStackSize(gff->ReadFieldINT(structHandle, "StackSize", &success, stackSizeValue));
    unsigned char dropDef = droppable;
    unsigned char dropRead = gff->ReadFieldBYTE(structHandle, "Droppable", &success, dropDef);
    droppable = dropRead != 0;
    unsigned char stealRead = gff->ReadFieldBYTE(structHandle, "Stealable", &success, stealable);
    stealable = stealRead != 0;
    unsigned char infiniteDefault = infiniteStock.Get();
    unsigned char infinite = gff->ReadFieldBYTE(structHandle, "Infinite", &success, infiniteDefault);
    bool infiniteFlag = infinite != 0;
    infiniteStock.Set(infiniteFlag);
    vf64();
    return 1;
}

// FUNCTION: 0x00753800
int CCItem::LoadFromListEntry(CResGFF *gff, unsigned int *entry)
{
    int success = 0;
    struct Buffers
    {
        char pad;
        char tmp[0x41];
        char out[0x41];
        char res2[0x41];
        char res1[0x43];
    } buffers;
    char *tmp = buffers.tmp, *out = buffers.out, *res2 = buffers.res2, *res1 = buffers.res1;
    ((CResRef *)tmp)->FromCString("");
    gff->ReadFieldCResRef((ResRef *)res1, (unsigned int *)entry, "TemplateResRef", &success, *(CResRef *)tmp);
    if (success == 0)
    {
        ((CResRef *)tmp)->FromCString("");
        void *src =
            gff->ReadFieldCResRef((ResRef *)res2, (unsigned int *)entry, "InventoryRes", &success, *(CResRef *)tmp);
        ((CResRef *)res1)->CopyLowered((CResRef *)out, (const CResRef *)src);
        if (success == 0)
            goto fields;
    }
    if (((CResRef *)res1)->GetLength() > 0)
    {
        int ok = LoadTemplate(res1, false, 0);
        success = ok;
        if (!ok)
            return false;
        ECBase::ECString text(((ResRef *)res1)->ToCString());
        wsA = text;
    }
fields:
    ReadEntryFields(gff, entry);
    int b = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, b);
    vf64();
    return true;
}

// FUNCTION: 0x007539B0
int CCItem::LoadModel(void *modelName, int unused)
{
    CreateAnimBase(1);
    AnimBase *anim = GetAnimation();
    Graphics::IBaseObject *cur = anim->modelLods->currentModel;
    if (cur != 0)
    {
        if (((ECBase::ECString *)cur->GetModelName())->operator==(*(const ECBase::ECString *)modelName))
        {
            return 1;
        }
        anim->Unload();
    }
    unsigned int g1 = CGameObject_data.Get();
    unsigned int g2 = CGameObject_data.Get();
    bool ok = anim->LoadModel(modelName, g2, g1, 1, &position, &placementRotation, 0);
    if (ok == true)
    {
        return 1;
    }
    ECBase::ECString tmp;
    unsigned short bi = baseItemRow;
    bool r = g_rules->GetString(6, bi, 0xe7779c8c, &tmp);
    if (r == true && tmp.size() > 0u)
    {
        unsigned int b = CGameObject_data.Get();
        anim->LoadModel(&tmp, CGameObject_data.Get(), b, 1, &position, &placementRotation, 0);
    }
    return 0;
}

// FUNCTION: 0x00753B10
void CCItem::EventHandler(int type, int a, void *data, int b, int c)
{
    if (type == 0x10)
    {
        g_clientExoApp->GetCreatureById(ownerId);
        if (1 < stackSize.Get())
        {
            SetStackSize(stackSize.Get() - 1);
        }
        else
        {
            ForScript_DestroyObject(0);
        }
    }
    else if (type == 0xb)
    {
        if (destroyable != 0)
        {
            ItemPossessor *loc = g_clientExoApp->GetItemPossessorById(ownerId);
            if (loc != 0)
            {
                int buf[sizeof(ItemMove) / 4];
                ItemMove *move = (ItemMove *)buf;
                loc->RemoveItemFromItsLocation(move, this, -1);
                move->~ItemMove();
            }
        }
    }
    CCObject::EventHandler(type, a, data, b, c);
}

// FUNCTION: 0x00753BE0
void CCItem::ClearPropertyEffectIds()
{
    for (unsigned i = 0; i < propertyEffectIds.size(); ++i)
    {
        propertyEffectIds[i] = -1;
        propertyVfxIds[i] = -1;
    }
}

// FUNCTION: 0x00753C60
bool CCItem::IsStackable()
{
    return !defaultAmmo.Get() && GetMaxStackSize() > 1;
}

// FUNCTION: 0x00753C90
int CCItem::GetMaterialTypeMaterial()
{
    SmartData::Attribute<int> *a = &materialType;
    int local_4 = 0;
    C2DASource *table = g_rules->gdaStore->FindTable(0x59);
    if (table != 0)
    {
        table->GetIntByRowId(a->Get(), 0x56bce3d9, &local_4);
    }
    return local_4;
}

// FUNCTION: 0x00753CE0
float CCItem::GetStat(int statId)
{
    unsigned int columnHash = GetStatColumnHash(statId);
    float value = 0.0f;
    C2DASource *table = g_rules->gdaStore->FindTable(0x6e);
    if (table != 0)
    {
        table->GetFloatByRowId(baseItemRow, columnHash, &value);
    }
    float mult = 1.0f;
    int rowId = GetMaterialTypeMaterial();
    if (rowId != 0)
    {
        table = g_rules->gdaStore->FindTable(0x9f);
        if (table != 0)
        {
            table->GetFloatByRowId(rowId, columnHash, &mult);
        }
    }
    if (mult <= 0.0f)
    {
        mult = 1.0f;
    }
    return mult * value;
}

// FUNCTION: 0x00753D90
unsigned int CCItem::GetRuneSlotCount()
{
    int slots = 0;
    if (HasRunes(&scriptVariables))
    {
        int baseSlots = 0;
        int materialSlots = 0;
        GdaStore *store = g_rules->gdaStore;
        C2DASource *baseTable = store->FindTable(6);
        C2DASource *materialTable = g_rules->gdaStore->FindTable(0x9f);
        if (baseTable != 0 && materialTable != 0)
        {
            if (baseTable->GetIntByRowId(GetBaseItem(), 0x17132ec, &baseSlots))
                slots = baseSlots;
            if (materialTable->GetIntByRowId(GetMaterialTypeMaterial(), 0x17132ec, &materialSlots))
                slots += materialSlots;
        }
    }
    int bounded = ((slots <= 0) - 1) & slots;
    return bounded < 5 ? bounded : 5;
}

// FUNCTION: 0x00753E70
void *CCItem::GetModelObject()
{
    if (wearerId == 0xffffffff)
    {
        return 0;
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(wearerId);
    Equipment *eq0 = creature->equipment.Get();
    CCItem *i0 = eq0->slots.ItemIn(0);
    Equipment *eq1 = creature->equipment.Get();
    CCItem *i1 = eq1->slots.ItemIn(1);
    Equipment *eq2 = creature->equipment.Get();
    CCItem *i2 = eq2->slots.ItemIn(2);
    int slot = -1;
    if (i0 != 0 && ItemMatchesWearer(i0, this))
    {
        slot = 3;
    }
    else if (i1 != 0 && ItemMatchesWearer(i1, this))
    {
        slot = 4;
    }
    else if (i2 != 0 && ItemMatchesWearer(i2, this))
    {
        slot = 4;
    }
    AnimBaseWield *anim = (AnimBaseWield *)creature->GetAnimation();
    if (anim == 0)
    {
        return 0;
    }
    if (slot != -1 && (anim->flags & 2) != 0)
    {
        return (void *)anim->GetWeapon(slot);
    }
    return creature->CCObject::GetCurrentModel();
}

// FUNCTION: 0x00753FA0
void CCItem::RegisterHandler_RepairItemMessage()
{
    RepairItemHandler *h = new RepairItemHandler();
    if ((RepairItemMessage::GetType::s_guard & 1) == 0)
    {
        RepairItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RepairItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&RepairItemMessage::s_classInfo, (unsigned int)h);
}

// FUNCTION: 0x00754020
void CCItem::SaveToStruct(void *saveBlock)
{
    Gff4::BlockRef *block = static_cast<Gff4::BlockRef *>(saveBlock);
    if (!block->block)
        return;
    CCObject::SaveToStruct(block);
    unsigned char byte = droppable != 0;
    block->SetUInt8(Gff4::FieldId::SavegameItemDroppable, &byte);
    if (block->HasField(Gff4::FieldId::SavegameItemStealable))
    {
        byte = stealable != 0;
        block->SetUInt8(Gff4::FieldId::SavegameItemStealable, &byte);
    }
    {
        int early = stackSize.Get();
        block->SetInt32(Gff4::FieldId::ItemStackSize, &early);
    }
    {
        unsigned int early = abilityId.Get();
        block->SetUInt32(Gff4::FieldId::ItemAbilityID, &early);
    }
    {
        if (block->HasField(Gff4::FieldId::ItemCraftingRecipeID))
        {
            int early = recipeId.Get();
            block->SetInt32(Gff4::FieldId::ItemCraftingRecipeID, &early);
        }
        if (block->HasField(Gff4::FieldId::SavegameItemDamaged))
        {
            byte = (unsigned char)damaged.Get();
            block->SetUInt8(Gff4::FieldId::SavegameItemDamaged, &byte);
        }
    }
    Gff4::Field *field = static_cast<Gff4::Field *>(block->GetField(Gff4::FieldId::ItemSubitemsResRefs));
    if (field && (field->typeWord & 0xffff) == 14)
    {
        Gff4::BlockRef list;
        block->GetStructFieldRef(&list, Gff4::FieldId::ItemSubitemsResRefs);
        if (list.block)
        {
            ECBase::ECDynArray<unsigned int> *runes = runeSlots.GetValueAddress();
            unsigned int count = runes->InlineSize();
            unsigned int i;
            bool hasRune = false;
            for (i = 0; i < count; i++)
            {
                if ((*runes)[i] != ~0u)
                {
                    hasRune = true;
                    break;
                }
            }
            if (!hasRune)
            {
                list.ResizeList(0);
            }
            else
            {
                list.ResizeList(count);
                i = 0;
                do
                {
                    {
                        ECBase::ECString str;
                        CCItem *item = g_clientExoApp->GetItemById((*runes)[i]);
                        if (item)
                            str = item->wsA;
                        list.SetListElementString(i, &str);
                    }
                    ++i;
                } while (i < count);
            }
        }
    }
    int value;
    Gff4::BlockRef powerList, effectList, propertyList, vfxList;
    block->GetStructFieldRef(&propertyList, Gff4::FieldId::ItemProperties);
    block->GetStructFieldRef(&powerList, Gff4::FieldId::ItemPropertyPowers);
    block->GetStructFieldRef(&effectList, Gff4::FieldId::ItemPropertyEffectID);
    block->GetStructFieldRef(&vfxList, Gff4::FieldId::ItemPropertyVFXID);
    if (propertyList.block && powerList.block && effectList.block && vfxList.block)
    {
        ECBase::ECDynArray<SmartData::Attribute<int> > *props = properties.GetValueAddress();
        unsigned int count = props->InlineSize();
        propertyList.ResizeList(count);
        powerList.ResizeList(count);
        effectList.ResizeList(count);
        vfxList.ResizeList(count);
        unsigned int i = 0;
        if (i < count)
        {
            ECBase::ECDynArray<SmartData::Attribute<int> > *powers = propertyPowers.GetValueAddress();
            do
            {
                value = (*props)[i].Get();
                propertyList.SetListElementDword(i, &value);
                value = (*powers)[i].Get();
                powerList.SetListElementDword(i, &value);
                effectList.SetListElementDword(i, (int *)&propertyEffectIds[i]);
                vfxList.SetListElementDword(i, (int *)&propertyVfxIds[i]);
                ++i;
            } while (i < count);
        }
    }
    if (block->HasField(Gff4::FieldId::SavegameItemCurrentVFXPropertyID))
        block->SetInt32(Gff4::FieldId::SavegameItemCurrentVFXPropertyID, &currentVfxPropertyId);
    if (block->HasField(Gff4::FieldId::SavegameItemCurrentVFXPropertyPower))
        block->SetUInt32(Gff4::FieldId::SavegameItemCurrentVFXPropertyPower, &currentVfxPower);
    if (block->HasField(Gff4::FieldId::ItemBaseCost))
    {
        value = baseCost;
        block->SetInt32(Gff4::FieldId::ItemBaseCost, &value);
    }
    value = cost.Get();
    block->SetInt32(Gff4::FieldId::ItemCost, &value);
    if (block->HasField(Gff4::FieldId::SavegameItemIrremovable))
    {
        byte = irremovable.Get();
        block->SetUInt8(Gff4::FieldId::SavegameItemIrremovable, &byte);
    }
    if (block->HasField(Gff4::FieldId::SavegameItemIndestructible))
    {
        byte = indestructible.Get();
        block->SetUInt8(Gff4::FieldId::SavegameItemIndestructible, &byte);
    }
    if (block->HasField(Gff4::FieldId::SavegameItemMaterialType))
    {
        value = materialType.Get();
        block->SetInt32(Gff4::FieldId::SavegameItemMaterialType, &value);
    }
    if (block->HasField(Gff4::FieldId::SavegameItemInfinite))
    {
        byte = infiniteStock.Get() != 0;
        block->SetUInt8(Gff4::FieldId::SavegameItemInfinite, &byte);
    }
    if (block->HasField(0x3f6d))
    {
        byte = heraldry;
        block->SetUInt8(0x3f6d, &byte);
    }
}

// FUNCTION: 0x007545F0
unsigned char CCItem::LoadPlacementFromStruct(void *gff4Struct, int b)
{
    if (!CCObject::LoadPlacementFromStruct(gff4Struct, b))
    {
        return 0;
    }
    Gff4::StructReader *reader = (Gff4::StructReader *)gff4Struct;
    b = baseItemRow;
    int viewBuf[4];
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(viewBuf))->FindFieldById(1000);
    int v = reader->ReadDword((unsigned int *)field, (unsigned int *)&b);
    ((CItem *)this)->SetBaseItem(v);
    C2DASource *table = g_rules->gdaStore->FindTable(6);
    if (table != 0)
    {
        unsigned short row = baseItemRow;
        if (table->FindRow(row) != -1)
        {
            b = stackSize.Get();
            typedef int (__thiscall Gff4::StructReader::*ReadDwordResult)(unsigned int, unsigned int *);
            SetStackSize((reader->*reinterpret_cast<ReadDwordResult>(&Gff4::StructReader::ReadDwordById))(
                Gff4::FieldId::ItemStackSize, (unsigned int *)&b));
            *(unsigned char *)&b = variation;
            ((CItem *)this)->SetVariation(reader->ReadByteById(Gff4::FieldId::ItemModelVariation, (unsigned char *)&b));
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x007546F0
void CCItem::RegisterDataTree()
{
    if (!dataTreeRegistered)
    {
        dataTreeRegistered = true;
        struct
        {
            int x, y;
        } size;
        GetInventorySize(&size.x);
        SmartData::Attribute<int> *base = &baseItemId;
        base->Set(GetBaseItem());
        sizeX.Set(size.x);
        sizeY.Set(size.y);
        icon.Set(iconName);
        equippableSlots.Set(GetEquippableSlots());
        int mask = 0;
        g_rules->GetInt(6, base->Get(), 0x7af8b426, &mask);
        runeSlotMask.Set(mask);
        baseItemType = 0;
        g_rules->GetInt(6, base->Get(), 0x12a02374, &baseItemType);
        showMaterial = 0;
        g_rules->GetInt(6, base->Get(), 0x66f63962, &showMaterial);
        AddNamedMember(L"BaseItemID", &baseItemId);
        AddNamedMember(L"MaterialType", &materialType);
        AddNamedMember(L"MaterialProgression", &materialProgression);
        AddNamedMember(L"Description", &description);
        AddNamedMember(L"SizeX", &sizeX);
        AddNamedMember(L"SizeY", &sizeY);
        AddNamedMember(L"Icon", &icon);
        AddNamedMember(L"EquippableSlots", &equippableSlots);
        AddNamedMember(L"StackSize", &stackSize);
        AddNamedMember(L"StackingGroupID", &stackingGroupId);
        AddNamedMember(L"AbilityID", &abilityId);
        AddNamedMember(L"Cost", &cost);
        AddNamedMember(L"StoreFlag", &storeFlag);
        AddNamedMember(L"DefaultAmmo", &defaultAmmo);
        AddNamedMember(L"Damaged", &damaged);
        AddNamedMember(L"Unique", &unique);
        AddNamedMember(L"Properties", &properties);
        AddNamedMember(L"PropertyPowers", &propertyPowers);
        AddNamedMember(L"RuneSlots", &runeSlots);
        AddNamedMember(L"RuneSlotMask", &runeSlotMask);
        AddNamedMember(L"NewlyAcquired", &newlyAcquired);
        AddNamedMember(L"Irremovable", &irremovable);
        AddNamedMember(L"Indestructible", &indestructible);
        AddNamedMember(L"InfiniteStock", &infiniteStock);
        AddNamedMember(L"RecipeID", &recipeId);
    }
    vf64();
}

// FUNCTION: 0x00755270
void CCItem::GetRequirement(int index, int *property, float *value, CCCreature *creature)
{
    *property = 0;
    *value = 0.0f;
    C2DASource *table = g_rules->gdaStore->FindTable(6);
    if (table != 0)
    {
        unsigned int h1, h2;
        switch (index)
        {
        case 0:
            h1 = 0x4f10f824;
            h2 = 0xe9cd3a6c;
            break;
        case 1:
            h1 = 0x643dabe7;
            h2 = 0x67423d8f;
            break;
        default:
            return;
        }
        table->GetIntByRowId(baseItemRow, h1, property);
        table->GetFloatByRowId(baseItemRow, h2, value);
        int material = GetMaterialTypeMaterial();
        if (material != 0)
        {
            C2DASource *t2 = g_rules->gdaStore->FindTable(0x9f);
            if (t2 != 0)
            {
                float tmp = 0.0f;
                t2->GetFloatByRowId(material, 0xa8da350f, &tmp);
                *value = *value + tmp;
            }
        }
        if (creature != 0 && *property == 1)
        {
            SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *attr = &creature->stats;
            CCCreatureStats *stats = attr->Get();
            if (stats->HasAbility(0x427f, 2))
            {
                float b;
                float a = GetCreaturePropertyValue(attr->Get()->properties, 1);
                b = GetCreaturePropertyValue(attr->Get()->properties, 4);
                if (b > a)
                    *property = 4;
            }
        }
    }
}

// FUNCTION: 0x00755430
void CCItem::RecalculateCost()
{
    float scale = 1.0f;
    int row = 1;
    C2DASource *t = g_rules->gdaStore->FindTable(0x59);
    if (t)
        t->GetIntByRowId(materialType.Get(), 0x56bce3d9, &row);
    t = g_rules->gdaStore->FindTable(0x9f);
    if (t)
        t->GetFloatByRowId(row, 0x74e8ea95, &scale);
    SmartData::Attribute<int> *costAttr = &this->cost;
    costAttr->Set((int)(baseCost * scale));
    ECBase::ECDynArray<SmartData::Attribute<int> > *props = properties.GetValueAddress();
    unsigned int n = props->InlineSize();
    ECBase::ECDynArray<SmartData::Attribute<int> > *powers = propertyPowers.GetValueAddress();
    unsigned int m = powers->InlineSize();
    if (n == m)
    {
        unsigned int i = 0;
        if (i < n)
        {
            do
            {
                int mult = 0;
                t = g_rules->gdaStore->FindTable(0x6b);
                if (t)
                    t->GetIntByRowId((*props)[i].Get(), 0xb28db889, &mult);
                int amount = (*powers)[i].Get();
                amount *= mult;
                *costAttr += amount;
            } while (++i < n);
        }
        if (GetBaseItemType() == 7 && costAttr->Get() > 0)
        {
            int v = (int)(costAttr->Get() * 0.33);
            if (v > 1)
                v = (int)(costAttr->Get() * 0.33);
            else
                v = 1;
            costAttr->Set(v);
        }
    }
    ECBase::ECDynArray<unsigned int> *runes = runeSlots.GetValueAddress();
    unsigned int rn = runes->InlineSize();
    for (unsigned int i = 0; i < rn; ++i)
    {
        unsigned int id = (*runes)[i];
        if (id != 0xffffffff)
        {
            CCItem *item = g_clientExoApp->GetItemById(id);
            if (item)
                *costAttr += item->cost.Get();
        }
    }
}

// FUNCTION: 0x007556D0
void CCItem::SumPropertyPower(int propertyId, int *sum, char includeRunes)
{
    unsigned int i = 0;
    for (; i < properties.GetValueAddress()->InlineSize(); ++i)
    {
        if ((*properties.GetValueAddress())[i].Get() == propertyId)
            *sum += (*propertyPowers.GetValueAddress())[i].Get();
    }
    if (includeRunes == 1)
    {
        for (i = 0; i < runeSlots.GetValueAddress()->InlineSize(); ++i)
        {
            CCItem *item = g_clientExoApp->GetItemById((*runeSlots.GetValueAddress())[i]);
            if (item)
                item->SumPropertyPower(propertyId, sum, 1);
        }
    }
}

extern const unsigned int DAT_00AF046C;

// FUNCTION: 0x00755820
int CCItem::LoadTemplate(void *resref, bool flag, void *tagInfo)
{
    ECBase::ECString *tag = static_cast<ECBase::ECString *>(tagInfo);
    if (tag != 0 && tag->size() != 0)
        SetTag(tag);
    ECBase::ECString name;
    static_cast<ResRef *>(resref)->ToString(&name);
    if (!(char)ECFileAccess::Aliases::Get()->HasExtensionOfThree(&name))
    {
        name.append(L".");
        int type = 0x7e9;
        name.append(ECFileAccess::Aliases::Get()->GetExtensionForType(&type));
    }
    Resources res = Resources::Find(name, DAT_00AF046C);
    if (res.resource == 0)
        return 0;
    Gff4::ImageView view(res.Data(), res.Size());
    if (view.IsValid())
    {
        Gff4::StructReader reader;
        if (!LoadPlacementFromStruct(view.GetRootStructReader(&reader), flag ? 9 : 1))
            return 0;
    }
    else
    {
        CExoGFF *gff = new CExoGFF(resref, 0x7e9);
        if (!gff->loaded)
        {
            delete gff;
            return 0;
        }
        unsigned int root;
        gff->GetRootStruct(&root);
        if (!ReadFields(gff, &root, flag ? 9 : 1))
        {
            delete gff;
            return 0;
        }
        delete gff;
    }
    return 1;
}

// FUNCTION: 0x00755A70
bool CCItem::CanMergeWith(CCItem *other)
{
    if (!(tagText == other->tagText))
        goto fail;
    int t = other->materialType.Get();
    if (materialType.Get() != t)
        goto fail;
    t = other->abilityId.Get();
    if ((int)abilityId.Get() != t)
        goto fail;
    t = other->storeFlag.Get();
    if ((int)storeFlag.Get() != t)
        goto fail;
    t = other->damaged.Get();
    if (damaged.Get() != t)
        goto fail;
    bool b = other->indestructible.Get();
    if (indestructible.Get() != b)
        goto fail;
    b = other->irremovable.Get();
    if (irremovable.Get() != b)
        goto fail;

    bool result = false;
    int count = 0;
    ECBase::ECDynArray<SmartData::Attribute<int> > *a = GetPropArrayOpaque(properties);
    if (a->RawFirst() == 0)
        count = 0;
    else
        count = (int)(a->RawLast() - a->RawFirst());
    ECBase::ECDynArray<SmartData::Attribute<int> > *o = GetPropArrayOpaque(other->properties);
    int ocount = 0;
    if (o->RawFirst() == 0)
        ocount = 0;
    else
        ocount = (int)(o->RawLast() - o->RawFirst());
    if (count != ocount)
        return (volatile bool &)result;

    result = true;
    ECBase::ECDynArray<SmartData::Attribute<int> > *thisVec = GetPropArrayOpaque(properties);
    ECBase::ECDynArray<SmartData::Attribute<int> > *otherProps = GetPropArrayOpaque(other->properties);
    ECBase::ECDynArray<SmartData::Attribute<int> > *thisPP = GetPropArrayOpaque(propertyPowers);
    ECBase::ECDynArray<SmartData::Attribute<int> > *otherPP = GetPropArrayOpaque(other->propertyPowers);
    unsigned int idx = 0;
    if (idx >= thisVec->size())
        return (volatile bool &)result;
    while (true)
    {
        int i = otherProps->IndexOf((*thisVec)[idx]);
        if (i == -1 || !((*thisPP)[idx] == (*otherPP)[i]))
        {
            result = false;
            break;
        }
        ++idx;
        if (idx >= thisVec->size())
            break;
    }
    return (volatile bool &)result;
fail:
    return false;
}

// FUNCTION: 0x00755CB0
int CCItem::CanStack(void *other)
{
    CCItem *o = (CCItem *)other;
    if (o->IsStackable())
    {
        if (IsStackable())
        {
            int a = o->stackSize.Get();
            int b = o->GetMaxStackSize();
            if (a < b)
            {
                if (CanMergeWith(o))
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00755D10
bool CCItem::MergeStack(CCItem *other)
{
    if ((unsigned char)other->CanStack(this) != 0)
    {
        if (infiniteStock.Get())
        {
            return true;
        }
        C2DASource *table = g_rules->gdaStore->FindTable(6);
        if (table != 0)
        {
            if (table->FindRow(GetBaseItem()) == -1)
                return false;
            {
                struct
                {
                    int maxStack;
                    int first;
                } values;
                values.maxStack = 0;
                if (table->GetIntByRowId(GetBaseItem(), 0x39974122, &values.maxStack) == true)
                {
                    SmartData::Attribute<int> *otherStack = &other->stackSize;
                    values.first = stackSize.Get();
                    int second = otherStack->Get();
                    int first = (volatile int &)values.first;
                    int limit = (volatile int &)values.maxStack;
                    if (first + second > limit)
                    {
                        int thisSize = stackSize.Get();
                        SetStackSize(limit);
                        CCItem *remaining = (CCItem *volatile &)other;
                        remaining->SetStackSize(otherStack->Get() + (thisSize - values.maxStack));
                        return false;
                    }
                    SetStackSize(stackSize.Get() + otherStack->Get());
                    vf64();
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x00755E50
bool CCItem::IgnoresRequirements()
{
    int raw[sizeof(SmartData::Attribute<int>) / 4];
    int v = (int)CRules::GetGlobalFloat(0x12, 0x3fc13de1, 0.0f);
    new (&raw) SmartData::Attribute<int>(v);
    SmartData::Attribute<int> *attr = (SmartData::Attribute<int> *)&raw;
    bool r = properties.GetValueAddress()->Contains(*attr);
    attr->SmartData::Attribute<int>::~Attribute();
    return r;
}

// FUNCTION: 0x00755F60
CCItem::~CCItem()
{
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        int id = CGameObject_data.Get();
        module->RemoveNamedSlot(&tagText, id);
    }
    ECBase::ECDynArray<unsigned int> *arr = runeSlots.GetValueAddress();
    unsigned int n = arr->InlineSize();
    for (unsigned int i = 0; i < n; ++i)
    {
        unsigned int id = (*arr)[i];
        if (id != 0xffffffff)
        {
            CCItem *item = g_clientExoApp->GetItemById(id);
            if (item != 0)
            {
                delete item;
            }
        }
    }
    if (GetArea() != 0)
    {
        RemoveFromArea();
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
    ReleaseAnimation();
}

// FUNCTION: 0x00756270
Messages::ClassInfo *CCItem::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x007562E0
void CCItem::RemoveProperty(int propertyId)
{
    // the key lives in raw storage and is destroyed by hand: the original
    // registers no unwind state for it (no EH frame; see IgnoresRequirements)
    int raw[sizeof(SmartData::Attribute<int>) / 4];
    SmartData::Attribute<int> *key = static_cast<SmartData::Attribute<int> *>(static_cast<void *>(raw));
    new (raw) SmartData::Attribute<int>(propertyId);
    ECBase::ECDynArray<SmartData::Attribute<int> > *props = properties.GetValueAddress();
    bool found = props->Contains(*key);
    key->SmartData::Attribute<int>::~Attribute();
    if (found)
    {
        new (raw) SmartData::Attribute<int>(propertyId);
        unsigned int index = props->IndexOf(*key);
        key->SmartData::Attribute<int>::~Attribute();
        properties.GetValueAddressForChange()->RemoveAt(index);
        properties.NotifyObservers();
        propertyPowers.GetValueAddressForChange()->RemoveAt(index);
        propertyPowers.NotifyObservers();
        propertyEffectIds.RemoveAt(index);
        propertyVfxIds.RemoveAt(index);
        if (location)
        {
            _ReadWriteBarrier();
            location->ReAddItem(this);
        }
        vf64();
    }
}

template <> void std::vector<unsigned int>::resize(size_type count, unsigned int value);

// FUNCTION: 0x00756510
void PropertyArrayReserve::FUN_00756510(unsigned int count)
{
    if (count > InlineSize())
    {
        reserve(count);
    }
}

// FUNCTION: 0x00756540
void CCItem::SetMaterialType(int type)
{
    ECBase::ECDynArray<unsigned int> *runes = runeSlots.GetValueAddress();
    unsigned int oldCount = runes->InlineSize();
    CCCreature *wearer;
    GetWearer(wearerId, wearer);
    if (wearer)
        wearer->stats.Get()->ApplyItemStats(this, -1.0f);
    materialType.Set(type);
    if (wearer)
    {
        wearer->stats.Get()->ApplyItemStats(this, 1.0f);
        CAppearance *appearance = wearer->appearance;
        if (appearance)
        {
            Equipment *equipment = wearer->equipment.Get();
            unsigned char slot = CAppearance::SlotOfInventorySlot(equipment->slots.GetSlotOfItem(this));
            if (slot < 7)
            {
                appearance->SetSlotMaterialType(slot, materialType.Get());
                wearer->SetAppearance(appearance, false, false, false);
                wearer->RecheckWeaponsDrawn(true, true);
            }
        }
    }
    unsigned int newCount = GetRuneSlotCount();
    if (oldCount != newCount)
    {
        if (oldCount > newCount)
        {
            for (unsigned int i = newCount; i < oldCount; ++i)
            {
                unsigned int id = (*runes)[i];
                if (id != ~0u)
                {
                    CCItem *rune = g_clientExoApp->GetItemById(id);
                    if (rune)
                        delete rune;
                }
            }
        }
        GetRuneArrayOpaque(runeSlots)->resize(newCount, ~0u);
        runeSlots.NotifyObservers();
    }
    if (location)
        location->ReAddItem(this);
    RecalculateCost();
    vf64();
}

// FUNCTION: 0x00756800
bool CCItem::AddProperty(int propertyId, int power, int effectId, int vfxId)
{
    bool added = false;
    bool canAdd;
    {
        int raw[sizeof(SmartData::Attribute<int>) / 4];
        SmartData::Attribute<int> *a = (SmartData::Attribute<int> *)raw;
        new (a) SmartData::Attribute<int>(propertyId);
        canAdd = !reinterpret_cast<PropAttrOpaque *>(&properties)->GetValueAddress()->Contains(*a);
        a->SmartData::Attribute<int>::~Attribute();
    }
    if (canAdd)
    {
        {
            SmartData::Attribute<int> a2(propertyId);
            ECBase::ECDynArray<SmartData::Attribute<int> > *v = GetPropArrayOpaque(properties);
            v->push_back(a2);
        }
        properties.NotifyObservers();
        {
            SmartData::Attribute<int> c(power);
            ECBase::ECDynArray<SmartData::Attribute<int> > *v = GetPropArrayOpaque(propertyPowers);
            v->push_back(c);
        }
        propertyPowers.NotifyObservers();
        reinterpret_cast<std::vector<unsigned int> *>(&propertyEffectIds)
            ->push_back(*reinterpret_cast<const unsigned int *>(&effectId));
        reinterpret_cast<std::vector<unsigned int> *>(&propertyVfxIds)
            ->push_back(*reinterpret_cast<const unsigned int *>(&vfxId));
        if (location)
        {
            _ReadWriteBarrier();
            location->ReAddItem(this);
        }
        added = true;
    }
    vf64();
    return added;
}

// FUNCTION: 0x00756950
void CCItem::CollectProperties(ECBase::ECDynArray<int> *out, char includeRunes)
{
    unsigned int i = 0;
    for (; i < properties.GetValueAddress()->InlineSize(); ++i)
    {
        int id = (*properties.GetValueAddress())[i].Get();
        if (out->IndexOf(id) == -1)
            out->push_back(id);
    }
    if (includeRunes == 1)
    {
        for (i = 0; i < runeSlots.GetValueAddress()->InlineSize(); ++i)
        {
            CCItem *item = g_clientExoApp->GetItemById((*runeSlots.GetValueAddress())[i]);
            if (item != 0)
                item->CollectProperties(out, 1);
        }
    }
}

// FUNCTION: 0x00756A40
CCItem::CCItem(int id, int baseItem)
    : CCObject(DAT_00B593FD, id), CItem(), runeSlots(ECBase::ECDynArray<unsigned int>(0)),
      runeSlotMask((unsigned int &)(id = 0)), location(0), baseItemId((int &)(id = 0)), materialType((int &)(id = 0)),
      materialProgression((int &)(id = 0)), description(LocString()), sizeX((int &)(id = 0)), sizeY((int &)(id = 0)),
      icon(ECBase::ECString()), equippableSlots((unsigned int &)(id = 0)), cost((int &)(id = 0)),
      storeFlag((unsigned int &)(id = 0)), defaultAmmo((*(bool *)&id = false)), damaged((int &)(id = 0)),
      stackSize((int &)(id = 1)), stackingGroupId((unsigned int &)(id = 0)), unique((int &)(id = 0)),
      newlyAcquired((*(bool *)&id = false)), irremovable((*(bool *)&id = false)),
      indestructible((*(bool *)&id = false)), infiniteStock((*(bool *)&id = false)),
      abilityId((unsigned int &)(id = 200000)), recipeId((int &)(id = 0)),
      properties(ECBase::ECDynArray<SmartData::Attribute<int> >(0)),
      propertyPowers(ECBase::ECDynArray<SmartData::Attribute<int> >(0)), propertyEffectIds(0), propertyVfxIds(0),
      dataTreeRegistered(false), reservations(0)
{
    InitDefaults(baseItem);
}

// FUNCTION: 0x00756DA0
CCItem::CCItem(const CCItem &other)
    : CCObject(DAT_00B593FD, -1), CItem(other), runeSlots(ECBase::ECDynArray<unsigned int>(0)), runeSlotMask(0u),
      location(0), baseItemId(0), materialType(0), materialProgression(0), description(LocString()), sizeX(0), sizeY(0),
      icon(ECBase::ECString()), equippableSlots(0u), cost(0), storeFlag(0u), defaultAmmo(false), damaged(0),
      stackSize(other.stackSize), stackingGroupId(other.stackingGroupId), unique(0), newlyAcquired(false),
      irremovable(false), indestructible(false), infiniteStock(false), abilityId(0u), recipeId(0),
      properties(ECBase::ECDynArray<SmartData::Attribute<int> >(0)),
      propertyPowers(ECBase::ECDynArray<SmartData::Attribute<int> >(0)), propertyEffectIds(0), propertyVfxIds(0),
      dataTreeRegistered(false), reservations(0)
{
}

// FUNCTION: 0x007570F0
void __cdecl CCItem::SaveSchema(Gff4::Template *schema, void *arg2)
{
    CCObject::SaveSchema_IdTagPosition(schema, (int)arg2);
    CCObject::SaveSchema_TemplateResRef(schema, (int)arg2);
    CCObject::SaveSchema_Plot(schema, (int)arg2);
    CCObject::SaveSchema_ScriptVarTable(schema, (int)arg2);
    CCObject::SaveSchema_EffectList(schema, arg2);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemDroppable, 0);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemStealable, 0);
    AddSchemaField(schema, Gff4::FieldId::ItemStackSize, 5);
    AddSchemaField(schema, Gff4::FieldId::ItemAbilityID, 4);
    AddSchemaField(schema, Gff4::FieldId::ItemCraftingRecipeID, 5);
    AddSchemaField(schema, Gff4::FieldId::ItemProperties, 0x80000005);
    AddSchemaField(schema, Gff4::FieldId::ItemPropertyPowers, 0x80000005);
    AddSchemaField(schema, Gff4::FieldId::ItemPropertyEffectID, 0x80000005);
    AddSchemaField(schema, Gff4::FieldId::ItemPropertyVFXID, 0x80000005);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemCurrentVFXPropertyID, 5);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemCurrentVFXPropertyPower, 4);
    AddSchemaField(schema, Gff4::FieldId::ItemSubitemsResRefs, 0x8000000e);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemDamaged, 0);
    AddSchemaField(schema, Gff4::FieldId::ItemBaseCost, 5);
    AddSchemaField(schema, Gff4::FieldId::ItemCost, 5);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemIrremovable, 0);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemIndestructible, 0);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemMaterialType, 5);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemInfinite, 0);
    AddSchemaField(schema, 0x3f6d, 0);
}

// 0x007572D0 CCItem::ReadFields left standalone: address library misnames
// 0x00756510 as std::vector::ReserveIfLarger.

// FUNCTION: 0x007572D0
int CCItem::ReadFields(CResGFF *gff, unsigned int *gffStruct, unsigned int flags)
{
    int success;
    ECBase::ECString initialName(L"<CCItem>");
    nameAttribute.GetValueAddress()->SetText(initialName);
    nameAttribute.NotifyObservers();
    CCObject::ReadFields(gff, gffStruct, flags);
    SetBaseItem(gff->ReadFieldINT(gffStruct, "BaseItem", &success, GetBaseItem()));
    ForScript_SetLocName(
        gff->ReadFieldCExoLocString(gffStruct, "LocalizedName", &success, *nameAttribute.GetValueAddress()));
    SetDescription(gff->ReadFieldCExoLocString(gffStruct, "Description", &success, *description.GetValueAddress()));
    SetInvSubgroup(gff->ReadFieldINT(gffStruct, "InvSubgroup", &success, GetInvSubgroup()));
    C2DASource *table = g_rules->gdaStore->FindTable(6);
    if (!table || table->FindRow(GetBaseItem()) == -1)
    {
        return 0;
    }
    else
    {
        unsigned int entry;
        ECBase::ECString tag;
        ECBase::ECString::Format(&tag, L"(%u)%ls", CGameObject_data.Get(), tagText.c_str());
        vf70(tag.c_str());
        int defaultStackSize = stackSize.Get();
        SetStackSize(gff->ReadFieldINT(gffStruct, "StackSize", &success, defaultStackSize));
        SetVariation(gff->ReadFieldBYTE(gffStruct, "ModelVariation", &success, GetVariation()));
        SetMaterialType(gff->ReadFieldINT(gffStruct, "Material", &success, materialType.Get()));
        int progression = gff->ReadFieldINT(gffStruct, "MaterialProgress", &success, materialProgression.Get());
        materialProgression.Set(progression);
        heraldry = gff->ReadFieldBYTE(gffStruct, "Heraldry", &success, GetHeraldry());
        tintOverride = gff->ReadFieldINT(gffStruct, "TintOverride", &success, GetTintOverride());
        int ability = gff->ReadFieldINT(gffStruct, "AbilityID", &success, abilityId.Get());
        if (ability < 0)
        {
            ability = 200000;
        }
        SetAbilityId(ability);
        int recipe = gff->ReadFieldINT(gffStruct, "CraftingRecipeID", &success, recipeId.Get());
        recipeId.Set(recipe);
        int onHit = gff->ReadFieldINT(gffStruct, "OnHitEffectID", &success, 200000);
        int onHitPower = gff->ReadFieldINT(gffStruct, "OnHitPower", &success, 0);
        unsigned int hasOnHit = onHit != 200000 && onHitPower > 0;
        char list[20];
        if (gff->GetList(list, gffStruct, "PropertiesList"))
        {
            PropertyArray *ids = properties.GetValueAddress();
            ids->Clear(false);
            properties.NotifyObservers();
            PropertyArray *powers = propertyPowers.GetValueAddress();
            powers->Clear(false);
            propertyPowers.NotifyObservers();
            propertyEffectIds.Clear(false);
            propertyVfxIds.Clear(false);
            unsigned int count = gff->GetListCount(list) + hasOnHit;
            static_cast<PropertyArrayReserve *>(ids)->FUN_00756510(count);
            static_cast<PropertyArrayReserve *>(powers)->FUN_00756510(count);
            propertyEffectIds.ReserveIfAboveSize(count);
            propertyVfxIds.ReserveIfAboveSize(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                if (gff->GetListElement(&entry, list, i))
                {
                    int id = gff->ReadFieldINT(&entry, "PropertyID", &success, -1);
                    int power = gff->ReadFieldINT(&entry, "PropertyPower", &success, -1);
                    if (id != -1 && power != -1)
                    {
                        AddProperty(id, power, -1, -1);
                    }
                }
            }
            if (hasOnHit > 0)
            {
                AddProperty(onHit, onHitPower, -1, -1);
            }
        }
        ECBase::ECString iconText = gff->ReadFieldCExoString(gffStruct, "Icon", &success, L"");
        if (iconText.size())
        {
            iconText = iconText.Left(iconText.rfind(L'.'));
            iconName = iconText;
        }
        SetDroppable(gff->ReadFieldBYTE(gffStruct, "Droppable", &success, 0) != 0);
        stealable = gff->ReadFieldBYTE(gffStruct, "Stealable", &success, 0) != 0;
        SetDamaged(gff->ReadFieldBYTE(gffStruct, "Damaged", &success, 0));
        baseCost = gff->ReadFieldINT(gffStruct, "Cost", &success, cost.Get());
        SetUnique(gff->ReadFieldBYTE(gffStruct, "Unique", &success, 0));
        bodyTintMaskOverride = gff->ReadFieldINT(gffStruct, "BodyTintMask", &success, bodyTintMaskOverride);
        bodyTintOverride = gff->ReadFieldINT(gffStruct, "BodyTint", &success, bodyTintOverride);
        RegisterDataTree();
        RecalculateCost();
        vf64();
        return 1;
    }
}

// FUNCTION: 0x007579F0
void CCItem::RemovePropertyVfx(CCItem *item)
{
    if (item->currentVfxPropertyId != 200000)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
        int dummy = 0;
        table->GetIntByRowId(item->currentVfxPropertyId, 0x4fe5e973, &dummy);
        void *found = 0;
        table->GetIntByRowId(item->currentVfxPropertyId, 0x9512145e, (int *)&found);
        if (found)
        {
            EffectMatcherVector matchers(0);
            {
                EffectMatcher m;
                m.fn = (void *)EffectMatcher::CreatorIs;
                m.arg = item->CGameObject_data.Get();
                m.flag = false;
                matchers.PushBack(&m);
            }
            {
                EffectMatcher m;
                m.fn = (void *)EffectMatcher::DurationTypeIs;
                m.arg = 4;
                m.flag = false;
                matchers.PushBack(&m);
            }
            {
                EffectMatcher m;
                m.fn = (void *)EffectMatcher::AbilityIs;
                m.arg = item->currentVfxPropertyId;
                m.flag = false;
                matchers.PushBack(&m);
            }
            item->immediate = 1;
            item->RemoveMatchingEffects(&matchers, true);
            item->immediate = 0;
            int index;
            {
                int tmpRaw[sizeof(SmartData::Attribute<int>) / 4];
                SmartData::Attribute<int> *tmp = (SmartData::Attribute<int> *)tmpRaw;
                new (tmp) SmartData::Attribute<int>(this->currentVfxPropertyId);
                index = this->properties.GetValueAddress()->IndexOf(*tmp);
                tmp->SmartData::Attribute<int>::~Attribute();
            }
            if (index >= 0)
            {
                this->SetPropertyVfxId(index, -1);
            }
            item->currentVfxPropertyId = 200000;
            item->currentVfxPower = 0;
        }
    }
}

// FUNCTION: 0x00757B90
void CCItem::RemoveCreatedEffects(CCObject *wearer, unsigned int creatorId)
{
    if (creatorId == 0xffffffff)
        creatorId = CGameObject_data.Get();
    EffectMatcher m;
    EffectMatcherVector matchers(0);
    m.fn = (void *)&EffectMatcher::CreatorIs;
    m.arg = creatorId;
    m.flag = false;
    matchers.PushBack(&m);
    m.fn = (void *)&EffectMatcher::DurationTypeIs;
    m.arg = 4;
    m.flag = false;
    matchers.PushBack(&m);
    wearer->RemoveMatchingEffects(&matchers, true);
    immediate = 1;
    RemoveMatchingEffects(&matchers, true);
    immediate = 0;
    RemovePropertyVfx(this);
    ClearPropertyEffectIds();
    unsigned int i = 0;
    ECBase::ECDynArray<unsigned int> *slots = runeSlots.GetValueAddress();
    for (; i < slots->InlineSize(); ++i)
    {
        unsigned int *runeId;
        if (i < runeSlots.GetValueAddress()->InlineSize())
        {
            runeId = &runeSlots.GetValueAddress()->RawFirst()[i];
        }
        else
        {
            runeId = &ECBase::ECDynArray<unsigned int>::s_default;
        }
        CCItem *item = g_clientExoApp->GetItemById(*runeId);
        if (item)
            item->RemoveCreatedEffects(wearer, creatorId);
    }
    this->vf64();
}

// FUNCTION: 0x00757CF0
void CCItem::RemovePropertyEffects(CCObject *creature, unsigned index)
{
    EffectMatcherVector matchers(0);
    PushBackMatcher(matchers, &EffectMatcher::IdIs, propertyEffectIds[index], false);
    creature->RemoveMatchingEffects(&matchers, true);
    propertyEffectIds[index] = -1;
    matchers.ECBase::ECDynArray<EffectMatcher>::Clear(false);
    PushBackMatcher(matchers, &EffectMatcher::IdIs, propertyVfxIds[index], false);
    immediate = 1;
    RemoveMatchingEffects(&matchers, true);
    immediate = 0;
    propertyVfxIds[index] = -1;
    if ((*properties.GetValueAddress())[index].Get() == currentVfxPropertyId)
    {
        currentVfxPropertyId = 200000;
        currentVfxPower = 0;
    }
    vf64();
}

// FUNCTION: 0x00757EB0
CCItem *CCItem::CreateFromTemplate(void *resref, void *tagStruct)
{
    CCItem *obj = new CCItem(-1, 0);
    if (obj->LoadTemplate(resref, false, 0))
    {
        if (static_cast<ECBase::ECString *>(tagStruct)->size() != 0)
        {
            int attr;
            CCModule *module = g_clientExoApp->GetModule();
            SmartData::Attribute<unsigned int> *base = &obj->CGameObject_data;
            attr = base->Get();
            CCObject *p = reinterpret_cast<CCObject *>(obj->AsObject());
            module->RemoveNamedSlot(&p->tagText, attr);
            obj->SetTag(tagStruct);
            attr = base->Get();
            p = reinterpret_cast<CCObject *>(obj->AsObject());
            module->SetNamedSlot(&p->tagText, attr);
        }
        return obj;
    }
    delete obj;
    return 0;
}

// FUNCTION: 0x00757FC0
void CCItem::BuildOnHitEvents(std::vector<CScriptEvent *> *param_1, unsigned int *param_2, unsigned int param_3)
{
    CCItem *self = this;
    _ReadWriteBarrier();
    C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
    unsigned int i = 0;
    if (table == 0)
    {
        return;
    }
    ECBase::ECDynArray<SmartData::Attribute<int> > *arr = self->properties.GetValueAddress();
    unsigned int count = arr->InlineSize();
    _ReadWriteBarrier();
    if (i >= count)
    {
        return;
    }
    do
    {
        int rowId = (*arr)[i].Get();
        unsigned int hit = 0;
        table->GetIntByRowId(rowId, 0x4fe5e973, (int *)&hit);
        if (hit == 2)
        {
            CScriptEvent *ev = new CScriptEvent();
            ev->type = ScriptConst::EVENT_TYPE_ITEM_ONHIT;
            ev->creator = param_3;
            ev->SetObject(0, param_3);
            ev->SetInteger(0, rowId);
            ECBase::ECDynArray<SmartData::Attribute<int> > *arr2 =
                ((CCItem *volatile &)self)->propertyPowers.GetValueAddress();
            int pw = (*arr2)[i].Get();
            ev->SetInteger(1, pw);
            unsigned int obj = ((CCItem *volatile &)self)->CGameObject_data.Get();
            ev->SetObject(1, obj);
            ev->target = param_2[1];
            param_1->push_back(ev);
        }
        i++;
    } while (i < count);
}

// FUNCTION: 0x00758180
void CCItem::QueueOnHitEvents(unsigned int param_1, unsigned int param_2)
{
    ECBase::ECDynArray<CScriptEvent *> local(0);
    BuildOnHitEvents(&local, (unsigned int *)param_1, param_2);
    for (unsigned int i = 0; i < local.InlineSize(); ++i)
    {
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, CGameObject_data.Get(), CGameObject_data.Get(), 10,
                                                    (int)local[i]);
    }
    reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&local)->Clear(false);
    ECBase::ECDynArray<unsigned int> *arr = runeSlots.GetValueAddress();
    unsigned int count = arr->InlineSize();
    for (unsigned int k = 0; k < count; ++k)
    {
        CCItem *item = g_clientExoApp->GetItemById((*arr)[k]);
        if (item)
            item->QueueOnHitEvents(param_1, param_2);
    }
    vf64();
}

// FUNCTION: 0x007582C0
CCItem *CCItem::Clone()
{
    // The covariant override's body sits in slot 5 of the table at +0x18 and
    // receives that subobject's pointer; VC8 also emits the return-adjuster thunk
    // 0x00758330 in slot 1 of the table at +0x18.
    return new CCItem(*this);
}

// FUNCTION: 0x00758330 CCItem::Clone

// 0x00758340 CCItem::LoadFromStruct left standalone: address library misnames
// 0x00756510 as std::vector::ReserveIfLarger.

// FUNCTION: 0x00758340
int CCItem::LoadFromStruct(void *sourceArg)
{
    Gff4::BlockRef *source = (Gff4::BlockRef *)sourceArg;
    struct
    {
        unsigned word;
        unsigned short pad4; // Spacing between the two address-taken defaults in the frame.
        unsigned char pad6;
        unsigned char byte;
    } defaults;
    struct
    {
        Gff4::BlockRef properties, runes, powers, vfx, effects;
    } lists;

    if (source->block)
    {
        CCObject::LoadFromStruct(source);
        defaults.byte = droppable;
        droppable = source->GetUInt8(Gff4::FieldId::SavegameItemDroppable, &defaults.byte) != 0;
        if (source->HasField(Gff4::FieldId::SavegameItemStealable))
        {
            defaults.byte = stealable;
            stealable = source->GetUInt8(Gff4::FieldId::SavegameItemStealable, &defaults.byte) != 0;
        }
        {
            unsigned oldSize = stackSize.Get();
            SetStackSize(source->GetRawDword(Gff4::FieldId::ItemStackSize, &oldSize));
        }
        if (source->HasField(Gff4::FieldId::SavegameItemDamaged))
        {
            defaults.byte = static_cast<unsigned char>(damaged.Get());
            SetDamaged(source->GetUInt8(Gff4::FieldId::SavegameItemDamaged, &defaults.byte));
        }

        if (source->HasField(Gff4::FieldId::ItemAbilityID))
        {
            {
                unsigned oldAbility = abilityId.Get();
                SetAbilityId(source->GetRawDword(Gff4::FieldId::ItemAbilityID, &oldAbility));
            }
            source->GetStructFieldRef(&lists.properties, Gff4::FieldId::ItemProperties);
            source->GetStructFieldRef(&lists.powers, Gff4::FieldId::ItemPropertyPowers);
            source->GetStructFieldRef(&lists.effects, Gff4::FieldId::ItemPropertyEffectID);
            source->GetStructFieldRef(&lists.vfx, Gff4::FieldId::ItemPropertyVFXID);
            if (lists.properties.block && lists.powers.block)
            {
                PropertyArray *ids = properties.GetValueAddress();
                ids->Clear(false);
                properties.NotifyObservers();
                PropertyArray *powers = propertyPowers.GetValueAddress();
                powers->Clear(false);
                propertyPowers.NotifyObservers();
                propertyEffectIds.Clear(false);
                propertyVfxIds.Clear(false);

                unsigned count = lists.properties.GetListCount();
                static_cast<PropertyArrayReserve *>(ids)->FUN_00756510(count);
                static_cast<PropertyArrayReserve *>(powers)->FUN_00756510(count);
                propertyEffectIds.ReserveIfAboveSize(count);
                propertyVfxIds.ReserveIfAboveSize(count);
                for (unsigned i = 0; i < lists.properties.GetListCount(); ++i)
                {
                    unsigned property = lists.properties.GetListElementDword(i);
                    defaults.word = lists.powers.GetListElementDword(i);
                    unsigned effect = lists.effects.GetListElementDword(i);
                    unsigned vfx = lists.vfx.GetListElementDword(i);
                    AddProperty(property, defaults.word, effect, vfx);
                }
            }
        }

        if (source->HasField(Gff4::FieldId::SavegameItemCurrentVFXPropertyID) &&
            !source->IsFieldUnset(Gff4::FieldId::SavegameItemCurrentVFXPropertyID))
        {
            currentVfxPropertyId = source->GetRawDword(Gff4::FieldId::SavegameItemCurrentVFXPropertyID,
                                                       (unsigned int *)&currentVfxPropertyId);
        }
        if (source->HasField(Gff4::FieldId::SavegameItemCurrentVFXPropertyPower) &&
            !source->IsFieldUnset(Gff4::FieldId::SavegameItemCurrentVFXPropertyPower))
        {
            currentVfxPower = source->GetRawDword(Gff4::FieldId::SavegameItemCurrentVFXPropertyPower, &currentVfxPower);
        }
        recipeId.Set(ReadDword(source, Gff4::FieldId::ItemCraftingRecipeID, recipeId.Get(), defaults.word));
        if (source->HasField(Gff4::FieldId::ItemBaseCost))
        {
            baseCost = ReadDword(source, Gff4::FieldId::ItemBaseCost, baseCost, defaults.word);
        }
        cost.Set(ReadDword(source, Gff4::FieldId::ItemCost, cost.Get(), defaults.word));

        if (source->HasField(Gff4::FieldId::SavegameItemIrremovable))
        {
            SetIrremovable(ReadByte(source, Gff4::FieldId::SavegameItemIrremovable, 0, defaults.word));
        }
        if (source->HasField(Gff4::FieldId::SavegameItemIndestructible))
        {
            SetIndestructible(ReadByte(source, Gff4::FieldId::SavegameItemIndestructible, 0, defaults.word));
        }
        if (source->HasField(Gff4::FieldId::SavegameItemMaterialType))
        {
            SetMaterialType(ReadDword(source, Gff4::FieldId::SavegameItemMaterialType, 0, defaults.word));
        }
        if (source->HasField(Gff4::FieldId::SavegameItemInfinite) &&
            !source->IsFieldUnset(Gff4::FieldId::SavegameItemInfinite))
        {
            infiniteStock.Set(ReadByte(source, Gff4::FieldId::SavegameItemInfinite, 0, defaults.word));
        }
        if (source->HasField(0x3f6d) && !source->IsFieldUnset(0x3f6d))
        {
            defaults.word = 0;
            heraldry = source->GetUInt8(0x3f6d, reinterpret_cast<unsigned char *>(&defaults.word));
        }

        Gff4::Field *field = (Gff4::Field *)source->GetField(Gff4::FieldId::ItemSubitemsResRefs);
        if (field && (field->typeWord & 0xFFFF) == 14)
        {
            source->GetStructFieldRef(&lists.runes, Gff4::FieldId::ItemSubitemsResRefs);
            if (lists.runes.block)
            {
                unsigned count = lists.runes.GetListCount();
                ECBase::ECDynArray<unsigned> *slots = runeSlots.GetValueAddress();
                unsigned size;
                if (!slots->RawFirst())
                {
                    size = 0;
                }
                else
                {
                    size = (unsigned)(slots->RawLast() - slots->RawFirst());
                }
                if (count > size)
                {
                    slots->resize(count, -1);
                }
                for (unsigned i = 0; i < count; ++i)
                {
                    ECBase::ECString name = lists.runes.GetListElementString(i);
                    if (name.size())
                    {
                        CCItem *rune = CreateItemFromTemplate(MakeResRef(&name), "");
                        if (rune)
                        {
                            rune->wsD = name;
                            int runeId = rune->CGameObject_data.Get();
                            *(unsigned int *)slots->At(i) = runeId;
                        }
                    }
                }
                runeSlots.NotifyObservers();
            }
        }

        if (g_clientExoApp->GetModule())
        {
            int objectId = CGameObject_data.Get();
            g_clientExoApp->GetModule()->SetNamedSlot(&tagText, objectId);
        }
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007589D0
int CCItem::CopyFrom(CCItem *src, int flag)
{
    if (src == 0)
    {
        return 0;
    }
    if (tagText.size() != 0)
        g_clientExoApp->GetModule()->RemoveNamedSlot(&this->tagText, CGameObject_data.Get());
    this->tagText = src->tagText;
    g_clientExoApp->GetModule()->SetNamedSlot(&this->tagText, CGameObject_data.Get());
    this->nameAttribute = src->nameAttribute;
    this->wsA = src->wsA;
    unsigned char plotValue = src->plot;
    this->plot = plotValue;
    if (1 == flag)
        this->scriptVariables.CopyFrom(&src->scriptVariables);
    EffectList *source = src->effectList;
    EffectList *dst = this->effectList;
    if (source && dst)
    {
        ECBase::ECDynArray<CGameEffect *> *a = const_cast<ECBase::ECDynArray<CGameEffect *> *>(&source->GetEffects());
        for (unsigned int i = 0; i < a->size(); i++)
        {
            CGameEffect *effect = (*a)[i];
            if (effect && !effect->invalid)
                dst->AddEffect(new CGameEffect(*effect));
        }
    }
    this->wsB = src->wsB;
    this->wearerId = 0xffffffff;
    this->unk4AC = src->unk4AC;
    this->infiniteStock = src->infiniteStock;
    this->droppable = src->droppable;
    this->stealable = src->stealable;
    this->bodyTintMaskOverride = src->bodyTintMaskOverride;
    this->bodyTintOverride = src->bodyTintOverride;
    this->recipeId = src->recipeId;
    location = 0;
    reinterpret_cast<CItem *>(reinterpret_cast<char *>(this) + 0x440)->SetBaseItem(src->baseItemRow);
    SetStackSize(src->stackSize.Get());
    SetMaterialType(src->materialType.Get());
    this->materialProgression = src->materialProgression;
    this->description = src->description;
    this->damaged = src->damaged;
    this->unique = src->unique;
    this->newlyAcquired = src->newlyAcquired;
    this->irremovable = src->irremovable;
    this->indestructible = src->indestructible;
    this->abilityId.Set(src->abilityId.Get());
    if (this->location)
        this->location->ReAddItem(this);
    vf64();
    this->cost = src->cost;
    this->baseCost = src->baseCost;
    this->storeFlag = src->storeFlag;
    this->invSubgroup = src->invSubgroup;
    this->properties = src->properties;
    this->propertyPowers = src->propertyPowers;
    ECBase::ECDynArray<SmartData::Attribute<int> > *props = GetPropArrayOpaque(this->properties);
    unsigned int n = props->InlineSize();
    ECBase::ECDynArray<int> &effs = this->propertyEffectIds;
    effs.Clear(false);
    ECBase::ECDynArray<int> &vfx = this->propertyVfxIds;
    vfx.Clear(false);
    effs.ReserveIfAboveSize(n);
    vfx.ReserveIfAboveSize(n);
    if (n > 0)
    {
        const int effectId = -1;
        const int vfxId = -1;
        for (unsigned int i = n; i > 0; --i)
        {
            PushBackInt(effs, effectId);
            PushBackInt(vfx, vfxId);
        }
    }
    RegisterDataTree();
    return 1;
}

// FUNCTION: 0x00758FD0
void CCItem::ApplyPropertyVfx(void *itemArg, int index, unsigned int propertyId, int power)
{
    CCItem *item = (CCItem *)itemArg;
    if (item->wearerId != 0xffffffff)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(item->wearerId);
        if (creature != 0)
        {
            if (creature->stealthMode != 0)
            {
                if (creature->InPartyByte())
                {
                    return;
                }
            }
            unsigned int rowId = propertyId;
            if (rowId != (unsigned int)item->currentVfxPropertyId)
            {
                unsigned char flag = 0;
                unsigned int base = item->baseItemRow;
                g_rules->GetBool(6, (unsigned short)base, 0x6e6f65b3, &flag);
                if ((unsigned int)power < item->currentVfxPower || flag != 0)
                {
                    this->SetPropertyVfxId(index, -1);
                    return;
                }
                C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
                int tmp = 0;
                table->GetIntByRowId(rowId, 0x4fe5e973, &tmp);
                propertyId = 0;
                table->GetIntByRowId(rowId, 0x9512145e, (int *)&propertyId);
                if (propertyId == 0)
                {
                    return;
                }
                CGameEffect *effect = new CGameEffect(4);
                if (effect == 0)
                {
                    return;
                }
                this->RemovePropertyVfx(item);
                effect->durationType = 4;
                effect->SetInteger(0, propertyId);
                effect->abilityId = rowId;
                int creatorId = item->CGameObject_data.Get();
                CGameEffect::SetCreatorFromObjectId(effect, creatorId);
                item->AddEffect(effect);
                int id = effect->id;
                item->currentVfxPropertyId = rowId;
                item->currentVfxPower = power;
                this->SetPropertyVfxId(index, id);
            }
        }
    }
}

// FUNCTION: 0x00759190
void CCItem::ApplyProperty(CCObject *target, CCObject *item, int index)
{
    unsigned int propertyId = (*properties.GetValueAddress())[index].Get();
    C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
    int applyType = 0;
    table->GetIntByRowId(propertyId, 0x4fe5e973, &applyType);
    switch (applyType)
    {
    case 1: {
        int effectId = -1;
        int effectType = 0;
        table->GetIntByRowId(propertyId, 0x3ba07a8a, &effectType);
        if (effectType != 0)
        {
            CGameEffect *effect = new CGameEffect(effectType);
            effect->SetCreator(item->CGameObject_data.Get());
            effect->durationType = 4;
            float f0 = 0.0f;
            float f1 = 0.0f;
            int i0 = 0;
            int i1 = 0;
            table->GetIntByRowId(propertyId, 0xa3630beb, &i0);
            table->GetIntByRowId(propertyId, 0xba783aaa, &i1);
            table->GetFloatByRowId(propertyId, 0x861984a9, &f0);
            table->GetFloatByRowId(propertyId, 0x9f02b5e8, &f1);
            ECBase::ECString str;
            table->GetStringByRowId(propertyId, 0x36001b03, &str);
            unsigned int crc = str.ToLowerAscii().Crc32();
            if (crc == 0x861984a9)
            {
                f0 *= (float)static_cast<SmartData::Attribute<int> *>(propertyPowers.GetValueAddress()->GetAt(index))
                          ->Get();
            }
            else if (crc == 0x9f02b5e8)
            {
                f1 *= (float)static_cast<SmartData::Attribute<int> *>(propertyPowers.GetValueAddress()->GetAt(index))
                          ->Get();
            }
            effect->SetInteger(0, i0);
            effect->SetInteger(1, i1);
            effect->SetFloat(0, f0);
            effect->SetFloat(1, f1);
            target->AddEffect(effect);
            effectId = effect->id;
        }
        SetPropertyEffectId(index, effectId);
        int vfxId = -1;
        int vfxType = 0;
        table->GetIntByRowId(propertyId, 0x9512145e, &vfxType);
        if (vfxType != 0)
        {
            CGameEffect *vfxEffect = new CGameEffect(4);
            if (vfxEffect != 0)
            {
                vfxEffect->durationType = 4;
                vfxEffect->SetInteger(0, vfxType);
                vfxEffect->abilityId = propertyId;
                CGameEffect::SetCreatorFromObjectId(vfxEffect, item->CGameObject_data.Get());
                AddEffect(vfxEffect);
                vfxId = vfxEffect->id;
            }
        }
        SetPropertyVfxId(index, vfxId);
        break;
    }
    case 2: {
        ApplyPropertyVfx(item, index, propertyId, (*propertyPowers.GetValueAddress())[index].Get());
        break;
    }
    }
    vf64();
}

// FUNCTION: 0x007595A0
bool __cdecl CCItem::CreateItemsFromTemplate(void *resref, void *tag, int stackSize, std::vector<CCItem *> *outItems)
{
    CCItem *item = CreateFromTemplate(resref, tag);
    {
        CCItem *local = item;
        if (item == 0)
            return false;
        outItems->push_back(local);
    }
    if (stackSize > 1)
    {
        if (item->IsStackable())
        {
            CCItem *cur = item;
            while (0 < stackSize)
            {
                if (stackSize <= item->GetMaxStackSize())
                {
                    cur->SetStackSize(stackSize);
                    break;
                }
                cur->SetStackSize(item->GetMaxStackSize());
                stackSize -= item->GetMaxStackSize();
                cur = new CCItem(*item);
                cur->CopyFrom(item, 0);
                outItems->push_back(cur);
            }
        }
        else
        {
            for (int i = 1; i < stackSize; ++i)
            {
                CCItem *const &copy = new CCItem(*item);
                copy->CopyFrom(item, 0);
                outItems->push_back(copy);
            }
        }
    }
    return true;
}

// FUNCTION: 0x00759740
CCItem *CCItem::SplitOff(int count)
{
    if (infiniteStock.Get())
    {
        CCItem *split = new CCItem(*this);
        split->CopyFrom(this, 0);
        split->SetStackSize(count);
        this->vf64();
        return split;
    }
    if (count > 0)
    {
        if (count < stackSize.Get())
        {
            CCItem *split = new CCItem(*this);
            split->CopyFrom(this, 0);
            SetStackSize(stackSize.Get() - count);
            split->SetStackSize(count);
            this->vf64();
            return split;
        }
    }
    return 0;
}

// FUNCTION: 0x00759880
bool CCItem::ApplyLastOnHitPropertyVfx(CCItem *outer_item)
{
    ECBase::ECDynArray<SmartData::Attribute<int> > *propertyArray;
    C2DASource *table;
    bool applied;

    int propertyType;
    table = g_rules->gdaStore->FindTable(0x6b);
    propertyArray = GetPropArrayOpaque(properties);
    ECBase::ECDynArray<SmartData::Attribute<int> > *savedProperties = propertyArray;
    int propertyCount = propertyArray->InlineSize();
    applied = false;
    unsigned int index = propertyCount - 1;
    if ((int)index >= 0)
    {
        while ((int)index >= 0)
        {
            if (applied)
                break;
            propertyType = 0;
            unsigned int propertyId = GetIntAttrOpaque((*propertyArray)[index]);
            table->GetIntByRowId(propertyId, 0x4fe5e973, &propertyType);
            switch (propertyType)
            {
            case 2: {
                propertyArray = GetPropArrayOpaque(propertyPowers);
                int power = GetIntAttrOpaque((*propertyArray)[index]);
                ApplyPropertyVfx(outer_item, index, propertyId, power);
                applied = true;
                propertyArray = savedProperties;
                break;
            }
            }
            --index;
        }
    }
    if (!applied)
    {
        ECBase::ECDynArray<unsigned int> *runeArray = GetRuneArrayOpaque(runeSlots);
        int runeCount = runeArray->InlineSize();
        unsigned int runeIndex = 0;
        for (; (int)runeIndex < runeCount && !applied;)
        {
            unsigned int *slot = &(*runeArray)[runeIndex];
            CCItem *rune = g_clientExoApp->GetItemById(*slot);
            if (rune != 0)
                applied = rune->ApplyLastOnHitPropertyVfx(outer_item);
            ++runeIndex;
        }
    }
    return applied;
}

// FUNCTION: 0x00759A40
void CCItem::ApplyProperties(CCObject *wearer, CCObject *outer_item)
{
    unsigned int i = 0;
    ECBase::ECDynArray<SmartData::Attribute<int> > *attr = properties.GetValueAddress();
    for (; i < attr->InlineSize(); ++i)
    {
        ApplyProperty(wearer, outer_item, (int)i);
    }

    unsigned long j = 0;
    for (; j < runeSlots.GetValueAddress()->InlineSize(); ++j)
    {
        ECBase::ECDynArray<unsigned int> *rs = runeSlots.GetValueAddress();
        unsigned int *first = rs->RawFirst();
        _ReadBarrier();
        unsigned int &id = (j < (first == 0 ? 0u : (unsigned int)(rs->RawLast() - first)))
                               ? (_ReadBarrier(), first[j])
                               : ECBase::ECDynArray<unsigned int>::s_default;
        CClientExoApp *app = g_clientExoApp;
        CCItem *item = app->GetItemById(id);
        if (item != 0)
            item->ApplyProperties(wearer, outer_item);
    }

    vf64();
}

// FUNCTION: 0x00759B00
bool CCItem::HandleMessage_AttachRuneToItemMessage(AttachRuneToItemMessage *msg)
{
    unsigned int slot = msg->slotIndex;
    bool success = false;
    ECBase::ECDynArray<unsigned int> *slots = runeSlots.GetValueAddress();
    CCCreature *creature;
    GetWearer(wearerId, creature);
    if (slot < slots->size() && *&(*slots)[slot] == ~0u)
    {
        CCItem *item = g_clientExoApp->GetItemById(msg->runeItemId);
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, -1);
        if (move.success == 1)
        {
            CCCreature *c = creature;
            if (c != 0)
            {
                RemoveCreatedEffects(reinterpret_cast<CCObject *>(c), 0xffffffff);
            }
            *static_cast<unsigned int *>(slots->At(msg->slotIndex)) = msg->runeItemId;
            if (c != 0)
            {
                ApplyProperties(reinterpret_cast<CCObject *>(c), this);
            }
            RecalculateCost();
            success = true;
        }
    }
    runeSlots.NotifyObservers();
    vf64();
    return success;
}

struct InventoryFlagsGuard
{
    unsigned int saved;
    __forceinline InventoryFlagsGuard(unsigned int flags) : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= flags;
    }
    __forceinline ~InventoryFlagsGuard()
    {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x00759C60
bool CCItem::HandleMessage_DetachRuneFromItemMessage(DetachRuneFromItemMessage *msg)
{
    unsigned int slot = msg->slotIndex;
    bool result = false;
    CCCreature *creature;
    GetWearer(wearerId, creature);
    ECBase::ECDynArray<unsigned int> *runes = runeSlots.GetValueAddress();
    if (slot < runes->size() && *&(*runes)[slot] != ~0u)
    {
        CCItem *item = g_clientExoApp->GetItemById((*runes)[msg->slotIndex]);
        if (item != 0)
        {
            CCParty *party = g_clientExoApp->GetParty();
            if (party != 0)
            {
                if (g_clientExoApp->GetParty()->inventory != 0)
                {
                    InventoryFlagsGuard flags(0x14);
                    {
                        ItemLocation *dest = g_clientExoApp->GetParty()->inventory;
                        ItemMove move = ItemLocation::AddItemTo(item, dest);
                        if (move.success == 1)
                        {
                            if (creature != 0)
                            {
                                RemoveCreatedEffects(creature, 0xffffffff);
                            }
                            *static_cast<unsigned int *>(runes->At(msg->slotIndex)) = 0xffffffff;
                            if (creature != 0)
                            {
                                ApplyProperties(creature, this);
                            }
                            RecalculateCost();
                            result = true;
                        }
                    }
                }
            }
        }
    }
    runeSlots.NotifyObservers();
    vf64();
    return result;
}

// FUNCTION: 0x00759E50
void CCItem::RegisterHandler_AttachRuneToItemMessage()
{
    AttachRuneHandler *h;
    void *mem = ::operator new(0x10);
    if (mem != 0)
    {
        h = new (mem) AttachRuneHandler;
    }
    else
    {
        h = 0;
    }
    if (!(AttachRuneToItemMessage::GetType::s_guard & 1))
    {
        AttachRuneToItemMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AttachRuneToItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&AttachRuneToItemMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x00759ED0
void CCItem::RegisterHandler_DetachRuneFromItemMessage()
{
    DetachRuneHandler *h = new DetachRuneHandler();
    if (!(DetachRuneFromItemMessage::GetType::s_guard & 1))
    {
        DetachRuneFromItemMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DetachRuneFromItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        (unsigned int *)StaticClassInfo(), reinterpret_cast<unsigned int *>(&DetachRuneFromItemMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00759F50
void CCItem::RegisterMessageHandlers()
{
    CCItem *self = (CCItem *)MessageRegistry::Get();
    self->RegisterHandler_RepairItemMessage();
    self = (CCItem *)MessageRegistry::Get();
    self->RegisterHandler_AttachRuneToItemMessage();
    self = (CCItem *)MessageRegistry::Get();
    self->RegisterHandler_DetachRuneFromItemMessage();
}

#pragma warning(push)
#pragma warning(disable : 4716)

// FUNCTION: 0x00759F80
int CCItem::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CCItem::RegisterMessageHandlers();
    }
}
#pragma warning(pop)

// 0x007A83C0 CCItem::AddReservationIfAbsent left standalone: genuine
// TU-boundary COMDAT mismatch (in its original TU at 0x007A8xxx,
// std::vector<unsigned int>::push_back folded to 0x006F1340, whereas in
// CCItem.cpp's TU std::vector<unsigned int>::push_back is 0x0049D170).
