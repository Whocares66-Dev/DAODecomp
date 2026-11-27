#include "CreaturePropertyDepletable.h"
#include "CreatureProperties.h"
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

__declspec(noinline) bool CreaturePropertyAttribute::IsModified()
{
    return false;
}

__declspec(noinline) void CreatureProperty::ClearModified()
{
    minimumAsCleared = minimum;
    maximumAsCleared = maximum;
}

__declspec(noinline) void CreaturePropertySimple::ClearModified() {
    CreatureProperty::ClearModified();
    baseAsCleared = base;
}

__declspec(noinline) void CreaturePropertyAttribute::ClearModified()
{
    CreaturePropertySimple::ClearModified();
    modifierAsCleared = modifier;
}


namespace Math {
float __cdecl Clamp(float value, float maximum, float minimum);
}

namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
    void SetFloat(unsigned int fieldId, float* value);
float GetFloat(unsigned int fieldId, float* value);
int GetRawDword(unsigned int fieldId, int* value);
};
}



// From src/Game/0x0079C490_CreaturePropertyDepletable_SetMinimumCurrent.cpp

__declspec(noinline) void CreaturePropertySimple::SetBase(float value)
{
    base = value;
    if (owner != 0) {
        *((char*)owner + 0x20) = 1;
    }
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

// From src/Game/0x0079C4D0_CreaturePropertyDepletable_SetRegenerationParameter.cpp
// FUNCTION: 0x0079C4D0
void CreaturePropertyDepletable::SetRegenerationParameter(int kind, int value)
{
    if (kind == 0) {
        regenerationPropertyNonCombat = value;
        return;
    }
    if (kind == 1) {
        regenerationPropertyCombat = value;
        return;
    }
    if (kind == 2) {
        noRegeneration = value != 0;
    }
}

// From src/Game/0x0079C510_CreaturePropertyDepletable_IsModified.cpp
// FUNCTION: 0x0079C510
bool CreaturePropertyDepletable::IsModified()
{
    if (CreaturePropertyAttribute::IsModified())
        return true;
    if (current == currentAsCleared
        && regenerationPropertyNonCombat == regenerationPropertyNonCombatAsCleared
        && regenerationPropertyCombat == regenerationPropertyCombatAsCleared)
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

// From src/Game/0x0079C7C0_CreaturePropertyDepletable_GetSaveStructType.cpp
// FUNCTION: 0x0079C7C0
int CreaturePropertyDepletable::GetSaveStructType()
{
    return s_saveTemplate;
}

// From src/Game/0x0079C7D0_CreaturePropertyDepletable_CreaturePropertyDepletable_constCreaturePropertyDeple.cpp
// FUNCTION: 0x0079C7D0
CreaturePropertyDepletable::CreaturePropertyDepletable(void* source, void* stats)
    : CreaturePropertyAttribute(source, stats)
{
    CreaturePropertyDepletable* src = (CreaturePropertyDepletable*)source;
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
void* CreaturePropertyDepletable::Clone(void* stats)
{
    void* mem = ::operator new(0x7c);
    if (mem != 0) {
        return &((CreaturePropertyDepletable*)mem)->CreaturePropertyDepletable::CreaturePropertyDepletable((void*)this, stats);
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
    if (owner != 0) {
        *((char*)owner + 0x20) = 1;
    }
}

// From src/Game/0x0079CA30_CreaturePropertyDepletable_CreaturePropertyDepletable.cpp
// FUNCTION: 0x0079CA30
CreaturePropertyDepletable::CreaturePropertyDepletable(void* stats, int linkIndex)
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
void CreaturePropertyDepletable::WriteToSave(void* structReaderOrWriter)
{
    CreaturePropertyAttribute::WriteToSave(structReaderOrWriter);
    reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->SetFloat(0x3fae, &current);
    reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->SetInt32(0x3fb0, &regenerationPropertyNonCombat);
    reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->SetInt32(0x3faf, &regenerationPropertyCombat);
}

// From src/Game/0x0079CAD0_CreaturePropertyDepletable_Regenerate.cpp
// FUNCTION: 0x0079CAD0
void CreaturePropertyDepletable::Regenerate(int param_1)
{
    CreatureProperties* props = owner;
    if (props != 0 && !noRegeneration) {
        if (param_1 == 0) {
            int n = regenerationPropertyNonCombat;
            if (n > 0) {
                AddCurrent(props->GetTotal(n));
                return;
            }
        }
        else if (param_1 == 1) {
            int n = regenerationPropertyCombat;
            if (n > 0) {
                AddCurrent(props->GetTotal(n));
            }
        }
    }
}

// From src/Game/0x0079D230_CreaturePropertyDepletable_ReadFromSave.cpp
// FUNCTION: 0x0079D230
void CreaturePropertyDepletable::ReadFromSave(void* structReaderOrWriter)
{
    CreaturePropertyAttribute::ReadFromSave(structReaderOrWriter);
    Gff4::BlockRef* r = reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter);
    current = r->GetFloat(0x3fae, &current);
    regenerationPropertyNonCombat = r->GetRawDword(0x3fb0, &regenerationPropertyNonCombat);
    regenerationPropertyCombat = r->GetRawDword(0x3faf, &regenerationPropertyCombat);
}

namespace {

__forceinline void AddSaveField(Gff4::Template* schema, unsigned int id, unsigned int word)
{
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypedField)(unsigned int, Gff4::FieldType);
    AddField addField = &Gff4::Template::AddField;
    (schema->*reinterpret_cast<AddTypedField>(addField))(id, Gff4::FieldType(word));
}
}

// From src/Game/0x0079D300_CreaturePropertyDepletable_DefineSaveStruct.cpp
// FUNCTION: 0x0079D300
void CreaturePropertyDepletable::DefineSaveStruct(void* templ, void* registry)
{
    CreaturePropertyAttribute::DefineSaveStruct(static_cast<Gff4::Template*>(templ), registry);
    Gff4::Template* schema = static_cast<Gff4::Template*>(templ);
    AddSaveField(schema, 0x3fae, 8);
    AddSaveField(schema, 0x3faf, 5);
    AddSaveField(schema, 0x3fb0, 5);
}
