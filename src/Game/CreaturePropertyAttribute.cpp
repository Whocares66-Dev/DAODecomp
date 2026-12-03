#include <new>
#include "CreaturePropertyDepletable.h"
#include "CreaturePropertyAttribute.h"
#include "CreaturePropertySimple.h"
#include "CreatureProperty.h"
#include "CreatureProperties.h"
#include "DerivedFunctionality.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Template.h" // verified class header (tools/adopt.py)

// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.
namespace
{
enum InPlace
{
    inPlace
};
} // namespace
__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    return storage;
}

__declspec(noinline) bool CreatureProperty::IsModified()
{
    if (minimum == minimumAsCleared && maximum == maximumAsCleared)
        return false;
    return true;
}

__declspec(noinline) void CreatureProperty::ClearModified()
{
    minimumAsCleared = minimum;
    maximumAsCleared = maximum;
}

__declspec(noinline) DerivedFunctionality::DerivedFunctionality(void *stats, int linkIndex)
{
    engineLink = linkIndex;
    owner = (CreatureProperties *)stats;
    evaluating = false;
}

__declspec(noinline) DerivedFunctionality::DerivedFunctionality(void *source, void *stats)
{
    DerivedFunctionality *src = (DerivedFunctionality *)source;
    engineLink = src->engineLink;
    owner = src->owner;
    evaluating = src->evaluating;
    if (stats != 0)
    {
        owner = (CreatureProperties *)stats;
    }
}

namespace Math
{
float __cdecl Clamp(float value, float maximum, float minimum);
}

// From src/Game/0x00795990_CreaturePropertyAttribute_Clone.cpp
// FUNCTION: 0x00795990
void *CreaturePropertyAttribute::Clone(void *owner)
{
    return new CreaturePropertyAttribute(this, owner);
}

// FUNCTION: 0x00795A10
float CreaturePropertySimple::GetBase()
{
    return base;
}

// From src/Game/0x00795A20_CreaturePropertyAttribute_GetModifier.cpp
// FUNCTION: 0x00795A20
float CreaturePropertyAttribute::GetModifier()
{
    return unk54;
}

// From src/Game/0x00795A30_CreaturePropertyAttribute_AddModifier.cpp
// FUNCTION: 0x00795A30
void CreaturePropertyAttribute::AddModifier(float value)
{
    modifier = value + modifier;
}

// From src/Game/0x00795A40_CreaturePropertyAttribute_SetModifier.cpp
// FUNCTION: 0x00795A40
void CreaturePropertyAttribute::SetModifier(float value)
{
    modifier = value;
}

// From src/Game/0x00795A50_CreaturePropertyAttribute_GetSaveStructType.cpp
// FUNCTION: 0x00795A50
int CreaturePropertyAttribute::GetSaveStructType()
{
    return s_saveTemplate;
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

// From src/Game/0x0079C490_CreaturePropertyDepletable_SetMinimumCurrent.cpp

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

// FUNCTION: 0x0079C600
int CreaturePropertySimple::GetSaveStructType()
{
    return s_saveTemplate;
}

// FUNCTION: 0x0079C610
CreaturePropertySimple::CreaturePropertySimple(void *source, void *stats)
    : CreatureProperty(source),
      DerivedFunctionality(static_cast<DerivedFunctionality *>(static_cast<CreaturePropertySimple *>(source)), stats)
{
    const CreaturePropertySimple *sourceObj = static_cast<CreaturePropertySimple *>(source);
    base = sourceObj->base;
    baseAsCleared = sourceObj->baseAsCleared;
}

// FUNCTION: 0x0079C660
CreaturePropertySimple::CreaturePropertySimple(void *stats, int linkIndex)
    : CreatureProperty(), DerivedFunctionality(stats, linkIndex), base(0.0f), baseAsCleared(0.0f)
{
}

// FUNCTION: 0x0079C6B0
void CreaturePropertySimple::SetBase(float value)
{
    base = value;
    CreatureProperties *t = owner;
    if (t != 0)
    {
        t->dirty = true;
    }
}

// FUNCTION: 0x0079C6D0
float CreaturePropertySimple::GetTotal()
{
    float lo = this->minimum;
    float hi = this->maximum;
    return Math::Clamp(DerivedFunctionality::Evaluate() + this->base, hi, lo);
}

// From
// src/Game/0x0079C720_CreaturePropertyAttribute_CreaturePropertyAttribute_constCreaturePropertyAttribu.cpp
// FUNCTION: 0x0079C720
CreaturePropertyAttribute::CreaturePropertyAttribute(CreaturePropertyAttribute *source, void *stats)
    : CreaturePropertySimple(source, stats)
{
    modifier = source->modifier;
    modifierAsCleared = source->modifierAsCleared;
}

// From src/Game/0x0079C760_CreaturePropertyAttribute_GetTotal.cpp
// FUNCTION: 0x0079C760
float CreaturePropertyAttribute::GetTotal()
{
    float lo = this->minimum;
    float hi = this->maximum;
    double e = DerivedFunctionality::Evaluate();
    return Math::Clamp(this->GetBase() + e + this->modifier, hi, lo);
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
CreaturePropertyDepletable::CreaturePropertyDepletable(void *source, void *stats)
    : CreaturePropertyAttribute(static_cast<CreaturePropertyAttribute *>(source), stats)
{
    CreaturePropertyDepletable *src = (CreaturePropertyDepletable *)source;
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
void *CreaturePropertyDepletable::Clone(void *stats)
{
    void *mem = ::operator new(0x7c);
    if (mem != 0)
    {
        return ::new (mem, inPlace) CreaturePropertyDepletable(this, stats);
    }
    return 0;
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
        *((char *)owner + 0x20) = 1;
    }
}

// FUNCTION: 0x0079C9B0
void *CreaturePropertySimple::Clone(void *stats)
{
    void *storage = ::operator new(sizeof(CreaturePropertySimple));
    if (storage != 0)
    {
        return ::new (storage, inPlace) CreaturePropertySimple(this, stats);
    }
    return 0;
}

// FUNCTION: 0x0079C9E0
void CreaturePropertySimple::WriteToSave(void *structReaderOrWriter)
{
    reinterpret_cast<Gff4::BlockRef *>(structReaderOrWriter)->SetFloat(0x3fac, &base);
}

// From src/Game/0x0079CA00_CreaturePropertyAttribute_WriteToSave.cpp
// FUNCTION: 0x0079CA00
void CreaturePropertyAttribute::WriteToSave(void *structReaderOrWriter)
{
    CreaturePropertySimple::WriteToSave(structReaderOrWriter);
    reinterpret_cast<Gff4::BlockRef *>(structReaderOrWriter)->SetFloat(0x3fad, &modifier);
}

// From
// src/Game/0x0079CA30_CreaturePropertyDepletable_CreaturePropertyDepletable.cpp
// FUNCTION: 0x0079CA30
CreaturePropertyDepletable::CreaturePropertyDepletable(void *stats, int linkIndex)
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
void CreaturePropertyDepletable::WriteToSave(void *structReaderOrWriter)
{
    CreaturePropertyAttribute::WriteToSave(structReaderOrWriter);
    reinterpret_cast<Gff4::BlockRef *>(structReaderOrWriter)->SetFloat(0x3fae, &current);
    reinterpret_cast<Gff4::BlockRef *>(structReaderOrWriter)->SetInt32(0x3fb0, &regenerationPropertyNonCombat);
    reinterpret_cast<Gff4::BlockRef *>(structReaderOrWriter)->SetInt32(0x3faf, &regenerationPropertyCombat);
}

// From src/Game/0x0079CAD0_CreaturePropertyDepletable_Regenerate.cpp
// FUNCTION: 0x0079CAD0
void CreaturePropertyDepletable::Regenerate(int param_1)
{
    CreatureProperties *props = owner;
    if (props != 0 && !noRegeneration)
    {
        if (param_1 == 0)
        {
            int n = regenerationPropertyNonCombat;
            if (n > 0)
            {
                AddCurrent(props->GetTotal(n));
                return;
            }
        }
        else if (param_1 == 1)
        {
            int n = regenerationPropertyCombat;
            if (n > 0)
            {
                AddCurrent(props->GetTotal(n));
            }
        }
    }
}

// FUNCTION: 0x0079D1E0
void CreaturePropertySimple::ReadFromSave(void *structReaderOrWriter)
{
    base = reinterpret_cast<Gff4::BlockRef *>(structReaderOrWriter)->GetFloat(0x3fac, base);
}

// From src/Game/0x0079D200_CreaturePropertyAttribute_ReadFromSave.cpp
// FUNCTION: 0x0079D200
void CreaturePropertyAttribute::ReadFromSave(void *structReaderOrWriter)
{
    CreaturePropertySimple::ReadFromSave(structReaderOrWriter);
    modifier = reinterpret_cast<Gff4::BlockRef *>(structReaderOrWriter)->GetFloat(0x3fad, modifier);
}

// From src/Game/0x0079D230_CreaturePropertyDepletable_ReadFromSave.cpp
// FUNCTION: 0x0079D230
void CreaturePropertyDepletable::ReadFromSave(void *structReaderOrWriter)
{
    CreaturePropertyAttribute::ReadFromSave(structReaderOrWriter);
    Gff4::BlockRef *r = reinterpret_cast<Gff4::BlockRef *>(structReaderOrWriter);
    current = r->GetFloat(0x3fae, current);
    regenerationPropertyNonCombat = r->GetRawDword(0x3fb0, (unsigned int *)&regenerationPropertyNonCombat);
    regenerationPropertyCombat = r->GetRawDword(0x3faf, (unsigned int *)&regenerationPropertyCombat);
}

namespace
{

__forceinline void AddSaveField(Gff4::Template *schema, unsigned int id, unsigned int word)
{
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypedField)(unsigned int, Gff4::FieldType);
    AddField addField = &Gff4::Template::AddField;
    (schema->*reinterpret_cast<AddTypedField>(addField))(id, Gff4::FieldType(word));
}
} // namespace

// FUNCTION: 0x0079D2A0
void CreaturePropertySimple::DefineSaveStruct(Gff4::Template *templ, void *registry)
{
    // This call site passes the registry as an additional cdecl argument.
    reinterpret_cast<void(__cdecl *)(Gff4::Template *, void *)>(&CreatureProperty::DefineSaveStruct)(
        (Gff4::Template *)templ, registry);
    reinterpret_cast<Gff4::Template *>(templ)->AddField(0x3fac, Gff4::FieldType(8));
}

// From src/Game/0x0079D2D0_CreaturePropertyAttribute_DefineSaveStruct.cpp
// FUNCTION: 0x0079D2D0
void CreaturePropertyAttribute::DefineSaveStruct(Gff4::Template *templ, void *registry)
{
    CreaturePropertySimple::DefineSaveStruct(templ, registry);
    templ->AddField(0x3fad, Gff4::FieldType(8));
}

// From src/Game/0x0079D300_CreaturePropertyDepletable_DefineSaveStruct.cpp
// FUNCTION: 0x0079D300
void CreaturePropertyDepletable::DefineSaveStruct(void *templ, void *registry)
{
    CreaturePropertyAttribute::DefineSaveStruct(static_cast<Gff4::Template *>(templ), registry);
    Gff4::Template *schema = static_cast<Gff4::Template *>(templ);
    AddSaveField(schema, 0x3fae, 8);
    AddSaveField(schema, 0x3faf, 5);
    AddSaveField(schema, 0x3fb0, 5);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void CreatureProperty::ReadFromSave(void *)
{
}

void CreatureProperty::SetBase(float)
{
}

void CreatureProperty::WriteToSave(void *)
{
}
int CreaturePropertyAttribute::s_saveTemplate;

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
