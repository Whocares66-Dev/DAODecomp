// The original translation unit of the object 0x00713F00..0x00714770 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define NOMINMAX
#include <string.h>
#include <windows.h>
#include "GuiExternal.h"
#include "Ability.h"
#include "AbilityInstance.h"
#include "AddInsManager.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "Endian.h"
#include "GuiAbilityRecords.h"
#include "GuiMovie.h"
#include "GUI/ScaleformManager.h"
#include "GUTF8Util.h"
#include "LocString.h"
#include "MessageRegistry.h"
#include "Messages/Message.h"
#include "OnlineFeatures.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenManager.h"
#include "gfx/GFxPlayer.h"

extern AddInsManager g_addInsManager;

extern GUI::ScaleformManager *g_scaleformManager;

void ReplaceDesignerTags(ECBase::ECString *text);

template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type count);

static __forceinline SmartData::IAttribute *FindAttribute(const char *name)
{
    return SmartData::TokenManager::Get()->Find(name, 0);
}

static __forceinline void SetReturnValue(GuiMovie *movie, const GFxValue &value)
{
    movie->GetMovieView()->SetExternalInterfaceRetVal(value);
}

static __forceinline unsigned int GetObjectId(const GFxValue &arg)
{
    return (unsigned int)arg.GetNumber();
}

static __forceinline bool TrySetModuleName(GuiMovie *movie)
{
    if (g_clientExoApp && g_clientExoApp->GetModule())
    {
        SetReturnValue(movie, GFxValue(g_clientExoApp->GetModule()->ForScript_GetName().c_str()));
        return true;
    }
    return false;
}

#include "dao_vc8_intrin.h"
#include <new>
#include "CCObject.h"
#include "CGameObject.h"
#include "CItem.h"
#include "CCArea.h"
#include "CCCreatureStats.h"
#include "CCParty.h"
#include "Inventory.h"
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
#include "TlkString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"
#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
#include "GUI/GUIManager.h"
#include "RepairItemMessage.h"
#include "AttachRuneToItemMessage.h"
#include "DetachRuneFromItemMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CAppearance.h"
#include "Resources.h"
#include "CExoGFF.h"
#include "ECFileAccess/Aliases.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "ECBase/ECDynArrayOps.h"

#ifdef GetClassInfo
#undef GetClassInfo
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif
#ifdef GetObject
#undef GetObject
#endif

inline Messages::Private::MessageHandler::MessageHandler()
{
}

extern CRules *g_rules;

extern CClientExoApp *g_clientExoApp;

extern unsigned int g_inventoryFlags;

extern const unsigned char DAT_00B593FD;

extern "C" void __cdecl _invalid_parameter_noinfo();

template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() const throw()
{
    return this->value;
}

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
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

// Defined in src/Data/Attribute.cpp; keeps VC8 from CSE-ing the two
// nameAttribute.GetValueAddress() calls in ReadFields.
template <> TlkString *SmartData::Attribute<TlkString>::GetValueAddress();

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
    matchers.push_back(m);
}

__forceinline void AddSchemaField(Gff4::Template *schema, unsigned int id, int word)
{
    schema->AddField(id, Gff4::FieldType(word));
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
    SetHandlerFn(&CCItem::HandleMessage_RepairItemMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, AttachRuneToItemMessage, &CCItem::HandleMessage>
    AttachRuneHandler;

template <> inline AttachRuneHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCItem::HandleMessage_AttachRuneToItemMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, DetachRuneFromItemMessage, &CCItem::HandleMessage>
    DetachRuneHandler;

template <> inline DetachRuneHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCItem::HandleMessage_DetachRuneFromItemMessage);
}

typedef ECBase::ECDynArray<SmartData::Attribute<int> > PropertyArray;

struct PropertyArrayReserve : PropertyArray
{
    void ReserveIfLarger(unsigned int count);
};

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

// FUNCTION: 0x00713F00
void GuiExternal::IgnoreItemRequirements(GuiMovie *movie, const GFxValue *args, int flag)
{
    if (flag == 1)
    {
        double number = args->GetNumber();
        CClientExoApp *app = g_clientExoApp;
        unsigned int id = (unsigned int)number;
        CCItem *item = app->GetItemById(id);
        if (item)
        {
            GFxValue value;
            value.SetBoolean(item->IgnoresRequirements());
            movie->GetMovieView()->SetExternalInterfaceRetVal(value);
        }
    }
}

// FUNCTION: 0x00713FE0
void GuiExternal::CanLevelUpFromCharacterSheet(GuiMovie *movie, const GFxValue *args, int mode)
{
    if (mode == 1)
    {
        CClientExoApp *app = g_clientExoApp;
        unsigned int id = (unsigned int)(int)args->GetNumber();
        CCCreature *creature = app->GetCreatureById(id);
        if (creature != 0)
        {
            GFxValue value;
            value.SetBoolean(creature->CanLevelUp());
            movie->GetMovieView()->SetExternalInterfaceRetVal(value);
        }
    }
}

// FUNCTION: 0x007140C0
void GuiExternal::GetGender(GuiMovie *movie, const GFxValue *args, unsigned int count)
{
    if (count >= 1)
    {
        CClientExoApp *app = g_clientExoApp;
        unsigned int id = GetObjectId(*args);
        CCCreature *creature = app->GetCreatureById(id);
        int gender = 0;
        if (creature)
        {
            gender = creature->GetGender();
        }
        SetReturnValue(movie, GFxValue((double)gender));
    }
}

// FUNCTION: 0x007141A0
LocString CCItem::GetDescription()
{
    return *description.GetValueAddress();
}

// 0x007A83C0 CCItem::AddReservationIfAbsent left standalone: genuine
// TU-boundary COMDAT mismatch (in its original TU at 0x007A8xxx,
// std::vector<unsigned int>::push_back folded to 0x006F1340, whereas in
// CCItem.cpp's TU std::vector<unsigned int>::push_back is 0x0049D170).

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x007141F0
void GuiExternal::GetItemAttributes(GuiMovie *movie, const GFxValue *args)
{
    CCItem *item = g_clientExoApp->GetItemById((unsigned int)args->GetNumber());
    if (item)
    {
        GFxValue values[17];
        values[0].SetNumber((double)item->CGameObject_data.Get());
        values[1].SetStringW(item->tagText.c_str());
        values[2].SetStringW(item->nameAttribute.GetValueAddress()->GetText()->c_str());
        values[3].SetStringW(item->GetDescription().GetText()->c_str());
        values[4].SetStringW(item->iconName.c_str());
        values[5].SetNumber((double)item->GetBaseItem());
        values[6].SetNumber((double)item->GetEquippableSlots());
        values[7].SetNumber((double)item->stackSize.Get());
        values[8].SetNumber((double)item->abilityId.Get());
        values[9].SetNumber((double)item->cost.Get());
        values[10].SetNumber((double)item->storeFlag.Get());
        values[11].SetBoolean(item->damaged.Get() != 0);
        values[12].SetNumber((double)item->GetRuneSlotCount());
        values[13].SetNumber((double)item->GetRuneSlotMask());
        values[14].SetBoolean(item->newlyAcquired.Get());
        values[15].SetBoolean(item->irremovable.Get());
        values[16].SetBoolean(item->indestructible.Get());
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Value, "_root.ReturnedItemAttributes", 0, values, 17,
                                                GFxMovie::SV_Sticky);
    }
}

// The folded icon accessor at 0x00403C70 stays out of line, but VC8 needs
// its body here to reproduce the caller's stack-slot allocation.
template <> inline __declspec(noinline) ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress()
{
    return &value;
}

static __forceinline AbilityInstance *ResolveAbilityInstance(const SmartData::TokenPath &path)
{
    return static_cast<AbilityInstance *>(SmartData::TokenManager::Get()->ResolvePath(path, 0));
}

// FUNCTION: 0x00714570
void GuiExternal::GetAbilityAttributes(GuiMovie *movie, const GFxValue *args)
{
    AbilityInstance *instance = ResolveAbilityInstance(SmartData::TokenPath(args->GetString(), '.'));
    if (instance != 0)
    {
        Ability *ability = instance->abilityTemplate.Get();
        GFxValue values[6];
        values[0].SetNumber(static_cast<double>(ability->abilityId.Get()));
        values[1].SetNumber(static_cast<double>(ability->m078.Get()));
        values[2].SetStringW(ability->m0D0.GetValueAddress()->c_str());
        values[3].SetNumber(static_cast<double>(ability->type.Get()));
        values[4].SetNumber(static_cast<double>(ability->m168.Get()));
        values[5].SetNumber(static_cast<double>(static_cast<int>(instance->error.Get())));
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Value, "_root.ReturnedAbilityAttributes", 0, values, 6,
                                                GFxMovie::SV_Sticky);
    }
}
