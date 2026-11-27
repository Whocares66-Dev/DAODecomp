#include "CreaturePropertySimple.h"
#include "CreatureProperty.h"
#include "CreatureProperties.h"
#include "DerivedFunctionality.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Template.h"

__declspec(noinline) bool CreatureProperty::IsModified()
{
    return minimum != minimumAsCleared || maximum != maximumAsCleared;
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

namespace Math {
float __cdecl Clamp(float value, float maximum, float minimum);
}


// FUNCTION: 0x00795A10
float CreaturePropertySimple::GetBase()
{
    return base;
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

// FUNCTION: 0x0079C600
int CreaturePropertySimple::GetSaveStructType()
{
    return s_saveTemplate;
}

// FUNCTION: 0x0079C610
__declspec(nothrow) CreaturePropertySimple::CreaturePropertySimple(void* source, void* stats)
    : CreatureProperty(source),
      DerivedFunctionality(static_cast<DerivedFunctionality*>(static_cast<CreaturePropertySimple*>(source)), stats)
{
    const CreaturePropertySimple* sourceObj = static_cast<CreaturePropertySimple*>(source);
    base = sourceObj->base;
    baseAsCleared = sourceObj->baseAsCleared;
}

// FUNCTION: 0x0079C660
CreaturePropertySimple::CreaturePropertySimple(void* stats, int linkIndex)
    : CreatureProperty(), DerivedFunctionality(stats, linkIndex), base(0.0f), baseAsCleared(0.0f)
{
}

// FUNCTION: 0x0079C6B0
void CreaturePropertySimple::SetBase(float value)
{
    base = value;
    CreatureProperties* t = owner;
    if (t != 0) {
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

// FUNCTION: 0x0079C9B0
void* CreaturePropertySimple::Clone(void* stats)
{
    void* storage = ::operator new(sizeof(CreaturePropertySimple));
    if (storage != 0) {
        CreaturePropertySimple* copy = static_cast<CreaturePropertySimple*>(storage);
        return &copy->CreaturePropertySimple::CreaturePropertySimple(this, stats);
    }
    return 0;
}

// FUNCTION: 0x0079C9E0
void CreaturePropertySimple::WriteToSave(void* structReaderOrWriter)
{
    reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->SetFloat(0x3fac, &base);
}

// FUNCTION: 0x0079D1E0
void CreaturePropertySimple::ReadFromSave(void* structReaderOrWriter)
{
    base = reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->GetFloat(0x3fac, base);
}

// FUNCTION: 0x0079D2A0
void CreaturePropertySimple::DefineSaveStruct(Gff4::Template* templ, void* registry)
{
    // This call site passes the registry as an additional cdecl argument.
    reinterpret_cast<void (__cdecl *)(Gff4::Template*, void*)>(
        &CreatureProperty::DefineSaveStruct)((Gff4::Template*)templ, registry);
    reinterpret_cast<Gff4::Template*>(templ)->AddField(0x3fac, Gff4::FieldType(8));
}
