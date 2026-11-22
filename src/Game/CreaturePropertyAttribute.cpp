#include "../../include/CreaturePropertyAttribute.h"

bool CreaturePropertySimple::IsModified()
{
    return *reinterpret_cast<int*>(this) != 0;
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

namespace Math {
float __cdecl Clamp(float value, float maximum, float minimum);
}

namespace Gff4 {
class BlockRef {
public:
    void SetFloat(unsigned int fieldId, float* value);
float GetFloat(unsigned int fieldId, float* value);
};
}

// From src/Game/0x00795990_CreaturePropertyAttribute_Clone.cpp
// FUNCTION: 0x00795990
void * CreaturePropertyAttribute::Clone(void*owner)
{
    return new CreaturePropertyAttribute(this, owner);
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

// From src/Game/0x0079C720_CreaturePropertyAttribute_CreaturePropertyAttribute_constCreaturePropertyAttribu.cpp
// FUNCTION: 0x0079C720
CreaturePropertyAttribute::CreaturePropertyAttribute(CreaturePropertyAttribute*source, void*stats)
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

// From src/Game/0x0079CA00_CreaturePropertyAttribute_WriteToSave.cpp
// FUNCTION: 0x0079CA00
void CreaturePropertyAttribute::WriteToSave(void* structReaderOrWriter)
{
    CreaturePropertySimple::WriteToSave(structReaderOrWriter);
    reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->SetFloat(0x3fad, &modifier);
}

// From src/Game/0x0079D200_CreaturePropertyAttribute_ReadFromSave.cpp
// FUNCTION: 0x0079D200
void CreaturePropertyAttribute::ReadFromSave(void* structReaderOrWriter)
{
    CreaturePropertySimple::ReadFromSave(structReaderOrWriter);
    modifier = reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->GetFloat(0x3fad, &modifier);
}

// From src/Game/0x0079D2D0_CreaturePropertyAttribute_DefineSaveStruct.cpp
// FUNCTION: 0x0079D2D0
void CreaturePropertyAttribute::DefineSaveStruct(Gff4::Template* templ, void* registry)
{
    CreaturePropertySimple::DefineSaveStruct(templ, registry);
    templ->AddField(0x3fad, Gff4::FieldType(8));
}

