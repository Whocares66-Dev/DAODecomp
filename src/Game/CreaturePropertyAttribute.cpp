// The original translation unit of the object 0x0079C330..0x0079D360 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CreatureProperty.h"
#include "DerivedFunctionality.h"
#include "CreaturePropertySimple.h"
#include "CreaturePropertyAttribute.h"
#include "CreaturePropertyDepletable.h"
#include "CreaturePropertyDerived.h"
#include "ECBase/ECString.h"
#include <stddef.h>

extern "C" wchar_t *__cdecl wcsncpy(wchar_t *, const wchar_t *, size_t);

__forceinline void PushProperty(std::vector<CreatureProperty *> *list, CreatureProperty *obj, std::wstring *a2)
{
    wcsncpy(obj->name, a2->c_str(), 20);
    list->push_back(obj);
}

// The literals convert at the call (ECString(const char*) 0x004C4140): a temporary bound to
// const ECString& is no /GS buffer, so it sits below the shadow copy of the list parameter.
__forceinline bool NotEqualType(ECBase::ECString &upper, const ECBase::ECString &type)
{
    return upper.operator!=(const_cast<ECBase::ECString *>(&type));
}

class RowTable
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void GetRowValue(unsigned int row, unsigned int key, float *out);
};

namespace
{
typedef CreatureProperty StdLayoutClass0;

typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x4 ? 1 : -1];

typedef char StdOffset0_minimum[offsetof(StdLayoutClass0, minimum) == 0x2C ? 1 : -1];

typedef char StdOffset0_minimumAsCleared[offsetof(StdLayoutClass0, minimumAsCleared) == 0x30 ? 1 : -1];

typedef char StdOffset0_maximum[offsetof(StdLayoutClass0, maximum) == 0x34 ? 1 : -1];

typedef char StdOffset0_maximumAsCleared[offsetof(StdLayoutClass0, maximumAsCleared) == 0x38 ? 1 : -1];

} // namespace

#include <new>
#include "CreatureProperties.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Template.h"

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

#include <string>
#include <vector>

extern "C" void __cdecl _invalid_parameter_noinfo();

// the element or the static default, the range test then the checked access
// (the ECDynArray<T*> lookup as the exe expands it here) the exe treats the
// default element of this array type as the constant 0 here (the null test
// folds away)
static CreatureProperty *const s_none = 0;

__forceinline CreatureProperty *const *PropertyPtr(CreatureProperties &props, unsigned int index)
{
    if (index < props.size())
    {
        if (!(index < props.size()))
            _invalid_parameter_noinfo();
        return props.RawFirst() + index;
    }
    return &s_none;
}

__forceinline void LookupValue(CreatureProperties &props, unsigned int id, volatile float &out)
{
    CreatureProperty *const *e = PropertyPtr(props, id);
    if (*e != 0)
        out = (*props.GetProperty(id))->GetTotal();
    else
        out = 0.0f;
}

__forceinline float value(CreatureProperties *cp, unsigned int id, volatile float &v)
{
    LookupValue(*cp, id, v);
    return v;
}

__forceinline float value2(CreatureProperties *cp, volatile float &v)
{
    LookupValue(*cp, 2, v);
    return v;
}

__forceinline float value5(CreatureProperties *cp, volatile float &v)
{
    LookupValue(*cp, 5, v);
    return v;
}

__forceinline float value4(CreatureProperties *cp, volatile float &v)
{
    LookupValue(*cp, 4, v);
    return v;
}

__forceinline float value6(CreatureProperties *cp, volatile float &v)
{
    LookupValue(*cp, 6, v);
    return v;
}

__forceinline float value3(CreatureProperties *cp, volatile float &v)
{
    LookupValue(*cp, 3, v);
    return v;
}

__forceinline void LookupValue(CreatureProperties &props, unsigned int id, float &out)
{
    CreatureProperty *const *e = PropertyPtr(props, id);
    if (*e != 0)
        out = (*props.GetProperty(id))->GetTotal();
    else
        out = 0.0f;
}

namespace Math
{
float __cdecl Clamp(float value, float maximum, float minimum);

}

// From src/Game/0x0079C330_CreatureProperty_CreatureProperty.cpp
// FUNCTION: 0x0079C330
CreatureProperty::CreatureProperty(void *source)
{
    char *src = (char *)source;
    minimum = *(float *)(src + 0x2c);
    minimumAsCleared = *(float *)(src + 0x30);
    maximum = *(float *)(src + 0x34);
    maximumAsCleared = *(float *)(src + 0x38);
    wcsncpy(name, (wchar_t *)(src + 4), 0x14);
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
void CreatureProperty::SetLimitsFromRow(void *table, unsigned int row)
{
    RowTable *t = (RowTable *)table;
    float maximum;
    float minimum;
    t->GetRowValue(row, 0x61d4debf, &maximum);
    t->GetRowValue(row, 0xb8f84387, &minimum);
    SetLimits(maximum, minimum);
}

// FUNCTION: 0x0079C3F0
__declspec(noinline) bool CreatureProperty::IsModified()
{
    if (minimum == minimumAsCleared && maximum == maximumAsCleared)
        return false;
    return true;
}

// FUNCTION: 0x0079C420
__declspec(noinline) void CreatureProperty::ClearModified()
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
__declspec(noinline) DerivedFunctionality::DerivedFunctionality(void *stats, int linkIndex)
{
    engineLink = linkIndex;
    owner = (CreatureProperties *)stats;
    evaluating = false;
}

// FUNCTION: 0x0079C580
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

// From src/Game/0x0079C5B0_DerivedFunctionality_Evaluate.cpp
// FUNCTION: 0x0079C5B0
float DerivedFunctionality::Evaluate()
{
    typedef float(__cdecl * FormulaFn)(CreatureProperties *);
    static FormulaFn s_engineLinkFunctions[12] = {&DerivedFunctionality::Formula_Zero,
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
    CreatureProperties *pCVar1 = owner;
    if (pCVar1 != 0 && engineLink < 12 && s_engineLinkFunctions[engineLink] != 0 && !evaluating)
    {
        evaluating = true;
        float r = s_engineLinkFunctions[engineLink](pCVar1);
        evaluating = false;
        return r;
    }
    return 0.0f;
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

// From src/Game/0x0079C910_CreaturePropertyDerived_Clone.cpp
// FUNCTION: 0x0079C910
void *CreaturePropertyDerived::Clone(void *stats)
{
    return new CreaturePropertyDerived(this, stats);
}

// From src/Game/0x0079C970_CreaturePropertyDerived_GetTotal.cpp
// FUNCTION: 0x0079C970
float CreaturePropertyDerived::GetTotal()
{
    struct Range
    {
        float lo;
        float hi;
    };
    Range r;
    r.lo = this->minimum;
    r.hi = this->maximum;
    return Math::Clamp(DerivedFunctionality::Evaluate(), r.hi, r.lo);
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
    static_cast<Gff4::BlockRef *>(structReaderOrWriter)->SetFloat(0x3fac, &base);
}

// From src/Game/0x0079CA00_CreaturePropertyAttribute_WriteToSave.cpp
// FUNCTION: 0x0079CA00
void CreaturePropertyAttribute::WriteToSave(void *structReaderOrWriter)
{
    CreaturePropertySimple::WriteToSave(structReaderOrWriter);
    static_cast<Gff4::BlockRef *>(structReaderOrWriter)->SetFloat(0x3fad, &modifier);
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
    static_cast<Gff4::BlockRef *>(structReaderOrWriter)->SetFloat(0x3fae, &current);
    static_cast<Gff4::BlockRef *>(structReaderOrWriter)->SetInt32(0x3fb0, &regenerationPropertyNonCombat);
    static_cast<Gff4::BlockRef *>(structReaderOrWriter)->SetInt32(0x3faf, &regenerationPropertyCombat);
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

// From src/Game/0x0079CB30_DerivedFunctionality_Formula_Attack.cpp
// FUNCTION: 0x0079CB30
float DerivedFunctionality::Formula_Attack(CreatureProperties *volatile properties)
{
    volatile float v;
    double a = (value(properties, 1, v) - 10.0) * 0.5 > 0.0
                   ? (value((CreatureProperties *&)properties, 1, v) - 10.0) * 0.5
                   : 0.0;
    double b = (value((CreatureProperties *&)properties, 2, v) - 10.0) * 0.5 > 0.0
                   ? (value((CreatureProperties *&)properties, 2, v) - 10.0) * 0.5
                   : 0.0;
    v = (float)(a + b);
    return v;
}

// From src/Game/0x0079CC90_DerivedFunctionality_Formula_Defense.cpp
// FUNCTION: 0x0079CC90
float DerivedFunctionality::Formula_Defense(CreatureProperties *volatile properties)
{
    volatile float v;
    v = (value2(properties, v) - 10.0) > 0.0 ? (value2((CreatureProperties *&)properties, v) - 10.0) : 0.0;
    return v;
}

// From src/Game/0x0079CD40_DerivedFunctionality_Formula_ApBonus.cpp
// FUNCTION: 0x0079CD40
float DerivedFunctionality::Formula_ApBonus(CreatureProperties *volatile properties)
{
    volatile float v;
    v = (value5(properties, v) - 10.0) > 0.0 ? (value5((CreatureProperties *&)properties, v) - 10.0) : 0.0;
    v = (float)(v / 7.0);
    return v;
}

// From src/Game/0x0079CDF0_DerivedFunctionality_Formula_SpellPower.cpp
// FUNCTION: 0x0079CDF0
float __cdecl DerivedFunctionality::Formula_SpellPower(CreatureProperties *volatile properties)
{
    volatile float v;
    v = (value4(properties, v) - 10.0) > 0.0 ? (value4((CreatureProperties *&)properties, v) - 10.0) : 0.0;
    return v;
}

// From src/Game/0x0079CEA0_DerivedFunctionality_Formula_Health.cpp
// FUNCTION: 0x0079CEA0
float DerivedFunctionality::Formula_Health(CreatureProperties *volatile properties)
{
    volatile float v;
    v = (value6(properties, v) - 10.0) > 0.0 ? (value6((CreatureProperties *&)properties, v) - 10.0) : 0.0;
    v = (float)(v * 5.0);
    return v;
}

// From src/Game/0x0079CF50_DerivedFunctionality_Formula_ManaStamina.cpp
// FUNCTION: 0x0079CF50
float DerivedFunctionality::Formula_ManaStamina(CreatureProperties *volatile properties)
{
    volatile float v;
    v = (value3(properties, v) - 10.0) > 0.0 ? (value3((CreatureProperties *&)properties, v) - 10.0) : 0.0;
    v = (float)(v * 5.0);
    return v;
}

// From src/Game/0x0079D000_DerivedFunctionality_Formula_ResistanceMind.cpp
// FUNCTION: 0x0079D000
float __cdecl DerivedFunctionality::Formula_ResistanceMind(CreatureProperties *properties)
{
    CreatureProperties &p = *properties;
    float v[3];
    LookupValue(p, 4, v[1]);
    LookupValue(p, 3, v[0]);
    LookupValue(p, 5, v[2]);
    float &c = v[2];
    c = (((v[1] - 10.0) + (v[0] - 10.0)) + c) - 10.0;
    c = c * 0.5;
    return c;
}

// From src/Game/0x0079D0F0_DerivedFunctionality_Formula_ResistancePhysical.cpp
// FUNCTION: 0x0079D0F0
float __cdecl DerivedFunctionality::Formula_ResistancePhysical(CreatureProperties *properties)
{
    CreatureProperties &p = *properties;
    float v[3];
    LookupValue(p, 1, v[1]);
    LookupValue(p, 6, v[0]);
    LookupValue(p, 2, v[2]);
    float &c = v[2];
    c = ((v[1] - 10.0) + (v[0] - 10.0)) + (c - 10.0);
    c = c * 0.5;
    return c;
}

// folded in the exe with Stub::ReturnZeroFloat (0x0083A430)
__declspec(noinline) float __cdecl DerivedFunctionality::Formula_Zero(CreatureProperties *)
{
    return 0.0f;
}

// FUNCTION: 0x0079D1E0
void CreaturePropertySimple::ReadFromSave(void *structReaderOrWriter)
{
    base = static_cast<Gff4::BlockRef *>(structReaderOrWriter)->GetFloat(0x3fac, base);
}

// From src/Game/0x0079D200_CreaturePropertyAttribute_ReadFromSave.cpp
// FUNCTION: 0x0079D200
void CreaturePropertyAttribute::ReadFromSave(void *structReaderOrWriter)
{
    CreaturePropertySimple::ReadFromSave(structReaderOrWriter);
    modifier = static_cast<Gff4::BlockRef *>(structReaderOrWriter)->GetFloat(0x3fad, modifier);
}

// From src/Game/0x0079D230_CreaturePropertyDepletable_ReadFromSave.cpp
// FUNCTION: 0x0079D230
void CreaturePropertyDepletable::ReadFromSave(void *structReaderOrWriter)
{
    CreaturePropertyAttribute::ReadFromSave(structReaderOrWriter);
    Gff4::BlockRef *r = static_cast<Gff4::BlockRef *>(structReaderOrWriter);
    current = r->GetFloat(0x3fae, current);
    regenerationPropertyNonCombat = r->GetRawDword(0x3fb0, (unsigned int *)&regenerationPropertyNonCombat);
    regenerationPropertyCombat = r->GetRawDword(0x3faf, (unsigned int *)&regenerationPropertyCombat);
}

// From src/Game/0x0079D280_CreatureProperty_DefineSaveStruct.cpp
// FUNCTION: 0x0079D280
void CreatureProperty::DefineSaveStruct(Gff4::Template *templ)
{
    templ->AddField(0x3fe1, Gff4::FieldType(2));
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

namespace
{
__forceinline void AddSaveField(Gff4::Template *schema, unsigned int id, unsigned int word)
{
    schema->AddField(id, Gff4::FieldType(word));
}

} // namespace

// FUNCTION: 0x0079D2A0
void CreaturePropertySimple::DefineSaveStruct(Gff4::Template *templ, void *registry)
{
    // This call site passes the registry as an additional cdecl argument.
    reinterpret_cast<void(__cdecl *)(Gff4::Template *, void *)>(&CreatureProperty::DefineSaveStruct)(
        (Gff4::Template *)templ, registry);
    templ->AddField(0x3fac, Gff4::FieldType(8));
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
