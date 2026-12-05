// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxAction.h"

#pragma inline_depth(0)
void EmitGASValueDtor(GASValue *v)
{
    v->~GASValue();
}
#pragma inline_depth()

// FUNCTION: 0x0091F990 GASValue::~GASValue

// FUNCTION: 0x0091F9A0 GASValue::SetString
void (GASValue::*SetActionString())(const GASString &)
{
    return &GASValue::SetString;
}

// FUNCTION: 0x0091F9D0 GASValue::SetNumber
void (GASValue::*SetActionNumber())(GASNumber)
{
    return &GASValue::SetNumber;
}

// FUNCTION: 0x0091F9F0 GASValue::SetBool
void (GASValue::*SetActionBoolean())(bool)
{
    return &GASValue::SetBool;
}

// FUNCTION: 0x0092A5A0 GASValue::SetInt
void (GASValue::*SetActionInteger())(int)
{
    return &GASValue::SetInt;
}

// FUNCTION: 0x0092FA20 GASValue::IsFunction
bool (GASValue::*EmitActionValueIsFunction())() const
{
    return &GASValue::IsFunction;
}

// FUNCTION: 0x0092FA40 GASValue::IsNumber
bool (GASValue::*EmitActionValueIsNumber())() const
{
    return &GASValue::IsNumber;
}

// FUNCTION: 0x0092FA60 GASValue::Sub
void (GASValue::*EmitActionValueSub())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Sub;
}

// FUNCTION: 0x0092FAB0 GASValue::Mul
void (GASValue::*EmitActionValueMul())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Mul;
}

// FUNCTION: 0x0092FB00 GASValue::Div
void (GASValue::*EmitActionValueDiv())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Div;
}

// FUNCTION: 0x0092FB50 GASValue::And
void (GASValue::*EmitActionValueAnd())(GASEnvironment *, const GASValue &)
{
    return &GASValue::And;
}

// FUNCTION: 0x0092FB90 GASValue::Or
void (GASValue::*EmitActionValueOr())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Or;
}

// FUNCTION: 0x0092FBD0 GASValue::Xor
void (GASValue::*EmitActionValueXor())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Xor;
}

// FUNCTION: 0x0092FC10 GASValue::Shl
void (GASValue::*EmitActionValueShl())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Shl;
}

// FUNCTION: 0x0092FC50 GASValue::Asr
void (GASValue::*EmitActionValueAsr())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Asr;
}

// FUNCTION: 0x0092FC90 GASValue::Lsr
void (GASValue::*EmitActionValueLsr())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Lsr;
}
