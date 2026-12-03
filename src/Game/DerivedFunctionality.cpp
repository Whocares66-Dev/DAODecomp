#include <string>
#include <vector>
#include "CreatureProperty.h"
#include "CreatureProperties.h"
#include "DerivedFunctionality.h"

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

// From src/Game/0x0079C560_DerivedFunctionality_DerivedFunctionality.cpp
// FUNCTION: 0x0079C560
DerivedFunctionality::DerivedFunctionality(void *stats, int linkIndex)
{
    engineLink = linkIndex;
    owner = (CreatureProperties *)stats;
    evaluating = false;
}

// From src/Game/0x0079C580_DerivedFunctionality_DerivedFunctionality_copy.cpp
// FUNCTION: 0x0079C580
DerivedFunctionality::DerivedFunctionality(void *source, void *stats)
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
    static void *s_engineLinkFunctions[12] = {(void *)&DerivedFunctionality::Formula_Zero,
                                              (void *)&DerivedFunctionality::Formula_Attack,
                                              (void *)&DerivedFunctionality::Formula_Defense,
                                              (void *)&DerivedFunctionality::Formula_Zero,
                                              (void *)&DerivedFunctionality::Formula_ApBonus,
                                              (void *)&DerivedFunctionality::Formula_SpellPower,
                                              (void *)&DerivedFunctionality::Formula_Health,
                                              (void *)&DerivedFunctionality::Formula_ManaStamina,
                                              (void *)&DerivedFunctionality::Formula_ResistanceMind,
                                              (void *)&DerivedFunctionality::Formula_ResistancePhysical,
                                              0,
                                              0};
    CreatureProperties *pCVar1 = owner;
    if (pCVar1 != 0 && engineLink < 12 && s_engineLinkFunctions[engineLink] != 0 && !evaluating)
    {
        evaluating = true;
        float r = ((float (*)(CreatureProperties *))s_engineLinkFunctions[engineLink])(pCVar1);
        evaluating = false;
        return r;
    }
    return 0.0f;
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
float __cdecl DerivedFunctionality::Formula_ResistanceMind(void *properties)
{
    CreatureProperties &p = *(CreatureProperties *)properties;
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
float __cdecl DerivedFunctionality::Formula_ResistancePhysical(void *properties)
{
    CreatureProperties &p = *(CreatureProperties *)properties;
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
