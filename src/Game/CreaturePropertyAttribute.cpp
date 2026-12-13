// The original translation unit of the object 0x0079C330..0x0079D360 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "CreatureProperty.h"
#include "DerivedFunctionality.h"
#include "CreaturePropertySimple.h"
#include "CreaturePropertyAttribute.h"
#include "CreaturePropertyDepletable.h"
#include "CreaturePropertyDerived.h"
#include "ECBase/ECString.h"
#include "Math/Math.h"
#include "CreatureProperties.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"
#include "Gff4/Template.h"
#include "Game/ScriptConstants.h"

// VC8 emits these save template IDs in reverse order in .bss.
int CreaturePropertyDepletable::s_saveTemplate;
int CreaturePropertyAttribute::s_saveTemplate;
int CreaturePropertySimple::s_saveTemplate;

template <typename T> static inline void LookupValue(CreatureProperties &props, unsigned int id, T &out)
{
    if (id < props.InlineSize() && props[id] != 0)
        out = (*props.GetProperty(id))->GetTotal();
    else
        out = 0.0f;
}

static inline double AttributeDelta(CreatureProperties *properties, unsigned int id, volatile float &result)
{
    LookupValue(*properties, id, result);
    return result - 10.0;
}

// From src/Game/0x0079C330_CreatureProperty_CreatureProperty.cpp
// FUNCTION: 0x0079C330
CreatureProperty::CreatureProperty(CreatureProperty *source)
    : minimum(source->minimum), minimumAsCleared(source->minimumAsCleared), maximum(source->maximum),
      maximumAsCleared(source->maximumAsCleared)
{
    wcsncpy(name, source->name, _countof(name));
}

// From src/Game/0x0079C370_CreatureProperty_SetLimits.cpp
// FUNCTION: 0x0079C370
void CreatureProperty::SetLimits(float maximum, float minimum)
{
    this->maximum = maximum;
    this->minimum = minimum;
}

// From src/Game/0x0079C390_CreatureProperty_SetLimitsFromRow.cpp
// FUNCTION: 0x0079C390
void CreatureProperty::SetLimitsFromRow(C2DASource *table, unsigned int row)
{
    float maximum;
    float minimum;
    table->GetFloatByRowIndex(row, 0x61d4debf, &maximum);
    table->GetFloatByRowIndex(row, 0xb8f84387, &minimum);
    SetLimits(maximum, minimum);
}

// FUNCTION: 0x0079C3F0
bool CreatureProperty::IsModified()
{
    if (minimum == minimumAsCleared && maximum == maximumAsCleared)
        return false;
    return true;
}

// FUNCTION: 0x0079C420
void CreatureProperty::ClearModified()
{
    minimumAsCleared = minimum;
    maximumAsCleared = maximum;
}

// FUNCTION: 0x0079C430
bool CreaturePropertySimple::IsModified()
{
    if (CreatureProperty::IsModified() || base != baseAsCleared)
        return true;
    return false;
}

// FUNCTION: 0x0079C450
void CreaturePropertySimple::ClearModified()
{
    CreatureProperty::ClearModified();
    baseAsCleared = base;
}

// From src/Game/0x0079C460_CreaturePropertyAttribute_IsModified.cpp
// FUNCTION: 0x0079C460
bool CreaturePropertyAttribute::IsModified()
{
    if (CreaturePropertySimple::IsModified() || modifier != modifierAsCleared)
        return true;
    return false;
}

// From src/Game/0x0079C480_CreaturePropertyAttribute_ClearModified.cpp
// FUNCTION: 0x0079C480
void CreaturePropertyAttribute::ClearModified()
{
    CreaturePropertySimple::ClearModified();
    modifierAsCleared = modifier;
}

// FUNCTION: 0x0079C490
void CreaturePropertyDepletable::SetMinimumCurrent(float value)
{
    minimumCurrent = value;
}

// From src/Game/0x0079C4A0_CreaturePropertyDepletable_AddCurrent.cpp
// FUNCTION: 0x0079C4A0
void CreaturePropertyDepletable::AddCurrent(float value)
{
    SetCurrent(GetCurrent() + value);
}

// From
// src/Game/0x0079C4D0_CreaturePropertyDepletable_SetRegenerationParameter.cpp
// FUNCTION: 0x0079C4D0
void CreaturePropertyDepletable::SetRegenerationParameter(int kind, int value)
{
    if (kind == 0)
    {
        regenerationPropertyNonCombat = value;
        return;
    }
    if (kind == 1)
    {
        regenerationPropertyCombat = value;
        return;
    }
    if (kind == 2)
    {
        noRegeneration = value != 0;
    }
}

// From src/Game/0x0079C510_CreaturePropertyDepletable_IsModified.cpp
// FUNCTION: 0x0079C510
bool CreaturePropertyDepletable::IsModified()
{
    if (CreaturePropertyAttribute::IsModified())
        return true;
    if (current == currentAsCleared && regenerationPropertyNonCombat == regenerationPropertyNonCombatAsCleared &&
        regenerationPropertyCombat == regenerationPropertyCombatAsCleared)
        return false;
    return true;
}

// From src/Game/0x0079C540_CreaturePropertyDepletable_ClearModified.cpp
// FUNCTION: 0x0079C540
void CreaturePropertyDepletable::ClearModified()
{
    CreaturePropertyAttribute::ClearModified();
    currentAsCleared = current;
    regenerationPropertyNonCombatAsCleared = regenerationPropertyNonCombat;
    regenerationPropertyCombatAsCleared = regenerationPropertyCombat;
}

// FUNCTION: 0x0079C560
DerivedFunctionality::DerivedFunctionality(CreatureProperties *stats, int linkIndex)
    : engineLink(linkIndex), owner(stats), evaluating(false)
{
}

// FUNCTION: 0x0079C580
DerivedFunctionality::DerivedFunctionality(DerivedFunctionality *source, CreatureProperties *stats)
    : engineLink(source->engineLink), owner(source->owner), evaluating(source->evaluating)
{
    if (stats != 0)
    {
        owner = stats;
    }
}

// From src/Game/0x0079C5B0_DerivedFunctionality_Evaluate.cpp
// FUNCTION: 0x0079C5B0
float DerivedFunctionality::Evaluate()
{
    typedef float(__cdecl * FormulaFn)(CreatureProperties *);
    const int FormulaCount = 12;
    static FormulaFn s_engineLinkFunctions[FormulaCount] = {&DerivedFunctionality::Formula_Zero,
                                                            &DerivedFunctionality::Formula_Attack,
                                                            &DerivedFunctionality::Formula_Defense,
                                                            &DerivedFunctionality::Formula_Zero,
                                                            &DerivedFunctionality::Formula_ApBonus,
                                                            &DerivedFunctionality::Formula_SpellPower,
                                                            &DerivedFunctionality::Formula_Health,
                                                            &DerivedFunctionality::Formula_ManaStamina,
                                                            &DerivedFunctionality::Formula_ResistanceMind,
                                                            &DerivedFunctionality::Formula_ResistancePhysical,
                                                            0,
                                                            0};
    if (owner != 0 && engineLink < FormulaCount && s_engineLinkFunctions[engineLink] != 0 && !evaluating)
    {
        evaluating = true;
        float result = s_engineLinkFunctions[engineLink](owner);
        evaluating = false;
        return result;
    }
    return 0.0f;
}

// FUNCTION: 0x0079C600
int CreaturePropertySimple::GetSaveStructType()
{
    return s_saveTemplate;
}

// FUNCTION: 0x0079C610
CreaturePropertySimple::CreaturePropertySimple(CreaturePropertySimple *source, CreatureProperties *stats)
    : CreatureProperty(source), DerivedFunctionality(source, stats), base(source->base),
      baseAsCleared(source->baseAsCleared)
{
}

// FUNCTION: 0x0079C660
CreaturePropertySimple::CreaturePropertySimple(CreatureProperties *stats, int linkIndex)
    : CreatureProperty(), DerivedFunctionality(stats, linkIndex), base(0.0f), baseAsCleared(0.0f)
{
}

// FUNCTION: 0x0079C6B0
void CreaturePropertySimple::SetBase(float value)
{
    base = value;
    if (owner != 0)
    {
        owner->dirty = true;
    }
}

// FUNCTION: 0x0079C6D0
float CreaturePropertySimple::GetTotal()
{
    float lo = minimum;
    float hi = maximum;
    return Math::Clamp(DerivedFunctionality::Evaluate() + base, hi, lo);
}

// From
// src/Game/0x0079C720_CreaturePropertyAttribute_CreaturePropertyAttribute_constCreaturePropertyAttribu.cpp
// FUNCTION: 0x0079C720
CreaturePropertyAttribute::CreaturePropertyAttribute(CreaturePropertyAttribute *source, CreatureProperties *stats)
    : CreaturePropertySimple(source, stats), modifier(source->modifier), modifierAsCleared(source->modifierAsCleared)
{
}

// From src/Game/0x0079C760_CreaturePropertyAttribute_GetTotal.cpp
// FUNCTION: 0x0079C760
float CreaturePropertyAttribute::GetTotal()
{
    float lo = minimum;
    float hi = maximum;
    double derived = DerivedFunctionality::Evaluate();
    return Math::Clamp(GetBase() + derived + modifier, hi, lo);
}

// From src/Game/0x0079C7C0_CreaturePropertyDepletable_GetSaveStructType.cpp
// FUNCTION: 0x0079C7C0
int CreaturePropertyDepletable::GetSaveStructType()
{
    return s_saveTemplate;
}

// From
// src/Game/0x0079C7D0_CreaturePropertyDepletable_CreaturePropertyDepletable_constCreaturePropertyDeple.cpp
// FUNCTION: 0x0079C7D0
CreaturePropertyDepletable::CreaturePropertyDepletable(CreaturePropertyAttribute *source, CreatureProperties *stats)
    : CreaturePropertyAttribute(source, stats)
{
    const CreaturePropertyDepletable *src = static_cast<const CreaturePropertyDepletable *>(source);
    current = src->current;
    currentAsCleared = src->currentAsCleared;
    regenerationPropertyNonCombat = src->regenerationPropertyNonCombat;
    regenerationPropertyNonCombatAsCleared = src->regenerationPropertyNonCombatAsCleared;
    regenerationPropertyCombat = src->regenerationPropertyCombat;
    regenerationPropertyCombatAsCleared = src->regenerationPropertyCombatAsCleared;
    noRegeneration = src->noRegeneration;
    minimumCurrent = src->minimumCurrent;
}

// From src/Game/0x0079C830_CreaturePropertyDepletable_Clone.cpp
// FUNCTION: 0x0079C830
CreatureProperty *CreaturePropertyDepletable::Clone(CreatureProperties *stats)
{
    return new CreaturePropertyDepletable(this, stats);
}

// From src/Game/0x0079C860_CreaturePropertyDepletable_SetBase.cpp
// FUNCTION: 0x0079C860
void CreaturePropertyDepletable::SetBase(float value)
{
    CreaturePropertySimple::SetBase(value);
    SetCurrent(current);
}

// From src/Game/0x0079C890_CreaturePropertyDepletable_SetModifier.cpp
// FUNCTION: 0x0079C890
void CreaturePropertyDepletable::SetModifier(float value)
{
    modifier = value;
    SetCurrent(current);
}

// From src/Game/0x0079C8B0_CreaturePropertyDepletable_AddModifier.cpp
// FUNCTION: 0x0079C8B0
void CreaturePropertyDepletable::AddModifier(float value)
{
    modifier = modifier + value;
    SetCurrent(current);
}

// From src/Game/0x0079C8D0_CreaturePropertyDepletable_SetCurrent.cpp
// FUNCTION: 0x0079C8D0
void CreaturePropertyDepletable::SetCurrent(float value)
{
    current = Math::Clamp(value, GetTotal(), minimumCurrent);
    if (owner != 0)
    {
        owner->dirty = true;
    }
}

// From src/Game/0x0079C910_CreaturePropertyDerived_Clone.cpp
// FUNCTION: 0x0079C910
CreatureProperty *CreaturePropertyDerived::Clone(CreatureProperties *stats)
{
    return new CreaturePropertyDerived(this, stats);
}

// From src/Game/0x0079C970_CreaturePropertyDerived_GetTotal.cpp
// FUNCTION: 0x0079C970
float CreaturePropertyDerived::GetTotal()
{
    float lo = minimum;
    float hi = maximum;
    return Math::Clamp(DerivedFunctionality::Evaluate(), hi, lo);
}

// FUNCTION: 0x0079C9B0
CreatureProperty *CreaturePropertySimple::Clone(CreatureProperties *stats)
{
    return new CreaturePropertySimple(this, stats);
}

// FUNCTION: 0x0079C9E0
void CreaturePropertySimple::WriteToSave(Gff4::BlockRef *save)
{
    save->SetFloat(Gff4::FieldId::SavegameStatPropertyBase, base);
}

// From src/Game/0x0079CA00_CreaturePropertyAttribute_WriteToSave.cpp
// FUNCTION: 0x0079CA00
void CreaturePropertyAttribute::WriteToSave(Gff4::BlockRef *save)
{
    CreaturePropertySimple::WriteToSave(save);
    save->SetFloat(Gff4::FieldId::SavegameStatPropertyModifier, modifier);
}

// From
// src/Game/0x0079CA30_CreaturePropertyDepletable_CreaturePropertyDepletable.cpp
// FUNCTION: 0x0079CA30
CreaturePropertyDepletable::CreaturePropertyDepletable(CreatureProperties *stats, int linkIndex)
    : CreaturePropertyAttribute(stats, linkIndex)
{
    modifier = 0.0f;
    modifierAsCleared = 0.0f;
    regenerationPropertyNonCombat = 0;
    current = 0.0f;
    regenerationPropertyNonCombatAsCleared = 0;
    currentAsCleared = 0.0f;
    regenerationPropertyCombat = 0;
    regenerationPropertyCombatAsCleared = 0;
    minimumCurrent = 0.0f;
    noRegeneration = false;
}

// From src/Game/0x0079CA80_CreaturePropertyDepletable_WriteToSave.cpp
// FUNCTION: 0x0079CA80
void CreaturePropertyDepletable::WriteToSave(Gff4::BlockRef *save)
{
    CreaturePropertyAttribute::WriteToSave(save);
    save->SetFloat(Gff4::FieldId::SavegameStatPropertyCurrent, current);
    save->SetInt32(Gff4::FieldId::SavegameStatPropertyRegen, regenerationPropertyNonCombat);
    save->SetInt32(Gff4::FieldId::SavegameStatPropertyComRegen, regenerationPropertyCombat);
}

// From src/Game/0x0079CAD0_CreaturePropertyDepletable_Regenerate.cpp
// FUNCTION: 0x0079CAD0
void CreaturePropertyDepletable::Regenerate(int mode)
{
    CreatureProperties *props = owner;
    if (!props || noRegeneration)
        return;
    if (mode == 0)
    {
        int propertyId = regenerationPropertyNonCombat;
        if (propertyId > 0)
        {
            AddCurrent(props->GetTotal(propertyId));
            return;
        }
    }
    else if (mode == 1)
    {
        int propertyId = regenerationPropertyCombat;
        if (propertyId > 0)
        {
            AddCurrent(props->GetTotal(propertyId));
        }
    }
}

// From src/Game/0x0079CB30_DerivedFunctionality_Formula_Attack.cpp
// FUNCTION: 0x0079CB30
float DerivedFunctionality::Formula_Attack(CreatureProperties *volatile properties)
{
    const unsigned int strengthId = ScriptConst::PROPERTY_ATTRIBUTE_STRENGTH;
    const unsigned int dexterityId = ScriptConst::PROPERTY_ATTRIBUTE_DEXTERITY;
    float bonus;
    // Each positive test reads the property a second time to compute the bonus.
    double strengthBonus = AttributeDelta(properties, strengthId, bonus) * 0.5 > 0.0
                               ? AttributeDelta((CreatureProperties *&)properties, strengthId, bonus) * 0.5
                               : 0.0;
    double dexterityBonus = AttributeDelta((CreatureProperties *&)properties, dexterityId, bonus) * 0.5 > 0.0
                                ? AttributeDelta((CreatureProperties *&)properties, dexterityId, bonus) * 0.5
                                : 0.0;
    bonus = strengthBonus + dexterityBonus;
    return bonus;
}

// From src/Game/0x0079CC90_DerivedFunctionality_Formula_Defense.cpp
// FUNCTION: 0x0079CC90
float DerivedFunctionality::Formula_Defense(CreatureProperties *volatile properties)
{
    const unsigned int dexterityId = ScriptConst::PROPERTY_ATTRIBUTE_DEXTERITY;
    float bonus;
    bonus = AttributeDelta(properties, dexterityId, bonus) > 0.0
                ? AttributeDelta((CreatureProperties *&)properties, dexterityId, bonus)
                : 0.0;
    return bonus;
}

// From src/Game/0x0079CD40_DerivedFunctionality_Formula_ApBonus.cpp
// FUNCTION: 0x0079CD40
float DerivedFunctionality::Formula_ApBonus(CreatureProperties *volatile properties)
{
    const unsigned int intelligenceId = ScriptConst::PROPERTY_ATTRIBUTE_INTELLIGENCE;
    volatile float bonus;
    bonus = AttributeDelta(properties, intelligenceId, bonus) > 0.0
                ? AttributeDelta((CreatureProperties *&)properties, intelligenceId, bonus)
                : 0.0;
    bonus /= 7.0;
    return bonus;
}

// From src/Game/0x0079CDF0_DerivedFunctionality_Formula_SpellPower.cpp
// FUNCTION: 0x0079CDF0
float __cdecl DerivedFunctionality::Formula_SpellPower(CreatureProperties *volatile properties)
{
    const unsigned int magicId = ScriptConst::PROPERTY_ATTRIBUTE_MAGIC;
    float bonus;
    bonus = AttributeDelta(properties, magicId, bonus) > 0.0
                ? AttributeDelta((CreatureProperties *&)properties, magicId, bonus)
                : 0.0;
    return bonus;
}

// From src/Game/0x0079CEA0_DerivedFunctionality_Formula_Health.cpp
// FUNCTION: 0x0079CEA0
float DerivedFunctionality::Formula_Health(CreatureProperties *volatile properties)
{
    const unsigned int constitutionId = ScriptConst::PROPERTY_ATTRIBUTE_CONSTITUTION;
    volatile float bonus;
    bonus = AttributeDelta(properties, constitutionId, bonus) > 0.0
                ? AttributeDelta((CreatureProperties *&)properties, constitutionId, bonus)
                : 0.0;
    bonus *= 5.0;
    return bonus;
}

// From src/Game/0x0079CF50_DerivedFunctionality_Formula_ManaStamina.cpp
// FUNCTION: 0x0079CF50
float DerivedFunctionality::Formula_ManaStamina(CreatureProperties *volatile properties)
{
    const unsigned int willpowerId = ScriptConst::PROPERTY_ATTRIBUTE_WILLPOWER;
    volatile float bonus;
    bonus = AttributeDelta(properties, willpowerId, bonus) > 0.0
                ? AttributeDelta((CreatureProperties *&)properties, willpowerId, bonus)
                : 0.0;
    bonus *= 5.0;
    return bonus;
}

// From src/Game/0x0079D000_DerivedFunctionality_Formula_ResistanceMind.cpp
// FUNCTION: 0x0079D000
float __cdecl DerivedFunctionality::Formula_ResistanceMind(CreatureProperties *properties)
{
    float attributes[3];
    float &willpower = attributes[0];
    float &magic = attributes[1];
    float &intelligence = attributes[2];
    LookupValue(*properties, ScriptConst::PROPERTY_ATTRIBUTE_MAGIC, magic);
    LookupValue(*properties, ScriptConst::PROPERTY_ATTRIBUTE_WILLPOWER, willpower);
    LookupValue(*properties, ScriptConst::PROPERTY_ATTRIBUTE_INTELLIGENCE, intelligence);
    float &bonus = intelligence;
    bonus = (((magic - 10.0) + (willpower - 10.0)) + intelligence) - 10.0;
    bonus *= 0.5;
    return bonus;
}

// From src/Game/0x0079D0F0_DerivedFunctionality_Formula_ResistancePhysical.cpp
// FUNCTION: 0x0079D0F0
float __cdecl DerivedFunctionality::Formula_ResistancePhysical(CreatureProperties *properties)
{
    float attributes[3];
    float &constitution = attributes[0];
    float &strength = attributes[1];
    float &dexterity = attributes[2];
    LookupValue(*properties, ScriptConst::PROPERTY_ATTRIBUTE_STRENGTH, strength);
    LookupValue(*properties, ScriptConst::PROPERTY_ATTRIBUTE_CONSTITUTION, constitution);
    LookupValue(*properties, ScriptConst::PROPERTY_ATTRIBUTE_DEXTERITY, dexterity);
    float &bonus = dexterity;
    bonus = ((strength - 10.0) + (constitution - 10.0)) + (dexterity - 10.0);
    bonus *= 0.5;
    return bonus;
}

// folded in the exe with Stub::ReturnZeroFloat (0x0083A430)
float __cdecl DerivedFunctionality::Formula_Zero(CreatureProperties *)
{
    return 0.0f;
}

// FUNCTION: 0x0079D1E0
void CreaturePropertySimple::ReadFromSave(Gff4::BlockRef *save)
{
    base = save->GetFloat(Gff4::FieldId::SavegameStatPropertyBase, base);
}

// From src/Game/0x0079D200_CreaturePropertyAttribute_ReadFromSave.cpp
// FUNCTION: 0x0079D200
void CreaturePropertyAttribute::ReadFromSave(Gff4::BlockRef *save)
{
    CreaturePropertySimple::ReadFromSave(save);
    modifier = save->GetFloat(Gff4::FieldId::SavegameStatPropertyModifier, modifier);
}

// From src/Game/0x0079D230_CreaturePropertyDepletable_ReadFromSave.cpp
// FUNCTION: 0x0079D230
void CreaturePropertyDepletable::ReadFromSave(Gff4::BlockRef *save)
{
    CreaturePropertyAttribute::ReadFromSave(save);
    current = save->GetFloat(Gff4::FieldId::SavegameStatPropertyCurrent, current);
    regenerationPropertyNonCombat =
        save->GetInt32(Gff4::FieldId::SavegameStatPropertyRegen, regenerationPropertyNonCombat);
    regenerationPropertyCombat =
        save->GetInt32(Gff4::FieldId::SavegameStatPropertyComRegen, regenerationPropertyCombat);
}

// From src/Game/0x0079D280_CreatureProperty_DefineSaveStruct.cpp
// FUNCTION: 0x0079D280
void CreatureProperty::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    templ->AddField(Gff4::FieldId::SavegameStatPropertyIndex, Gff4::FieldType(Gff4::kFieldTypeUint16));
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int CreaturePropertySimple::vf00()
{
    return 2;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::AddCurrent(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::SetMinimumCurrent(float)
{
}

// FUNCTION: 0x0079D2A0
void CreaturePropertySimple::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    CreatureProperty::DefineSaveStruct(templ, registry);
    templ->AddField(Gff4::FieldId::SavegameStatPropertyBase, Gff4::FieldType(Gff4::kFieldTypeFloat32));
}

// From src/Game/0x0079D2D0_CreaturePropertyAttribute_DefineSaveStruct.cpp
// FUNCTION: 0x0079D2D0
void CreaturePropertyAttribute::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    CreaturePropertySimple::DefineSaveStruct(templ, registry);
    templ->AddField(Gff4::FieldId::SavegameStatPropertyModifier, Gff4::FieldType(Gff4::kFieldTypeFloat32));
}

// From src/Game/0x0079D300_CreaturePropertyDepletable_DefineSaveStruct.cpp
// FUNCTION: 0x0079D300
void CreaturePropertyDepletable::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    CreaturePropertyAttribute::DefineSaveStruct(templ, registry);
    AddField(*templ, Gff4::FieldId::SavegameStatPropertyCurrent, Gff4::kFieldTypeFloat32);
    AddField(*templ, Gff4::FieldId::SavegameStatPropertyComRegen, Gff4::kFieldTypeSint32);
    AddField(*templ, Gff4::FieldId::SavegameStatPropertyRegen, Gff4::kFieldTypeSint32);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void CreatureProperty::ReadFromSave(Gff4::BlockRef *)
{
}

void CreatureProperty::SetBase(float)
{
}

void CreatureProperty::WriteToSave(Gff4::BlockRef *)
{
}

// the exe folds this trivial body with Stub::ReturnThree (0x004CE240)
int CreaturePropertyDepletable::vf00()
{
    return 3;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int CreaturePropertyAttribute::vf00()
{
    return 1;
}

// folded in the exe with Stub::GetFloat_0x5C (0x0054F7B0)
float CreaturePropertyDepletable::GetCurrent()
{
    return current;
}
