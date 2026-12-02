// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxColorTransform.h"
#include "gfx/GFxNumber.h"

// FUNCTION: 0x009C7E10 GASColorTransformObject::GetMember
bool GASColorTransformObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    if (name == "redMultiplier")
    {
        *val = ColorTransform.M_[0][0];
        return true;
    }
    else if (name == "greenMultiplier")
    {
        *val = ColorTransform.M_[1][0];
        return true;
    }
    else if (name == "blueMultiplier")
    {
        *val = ColorTransform.M_[2][0];
        return true;
    }
    else if (name == "alphaMultiplier")
    {
        *val = ColorTransform.M_[3][0];
        return true;
    }
    else if (name == "redOffset")
    {
        *val = ColorTransform.M_[0][1];
        return true;
    }
    else if (name == "greenOffset")
    {
        *val = ColorTransform.M_[1][1];
        return true;
    }
    else if (name == "blueOffset")
    {
        *val = ColorTransform.M_[2][1];
        return true;
    }
    else if (name == "alphaOffset")
    {
        *val = ColorTransform.M_[3][1];
        return true;
    }
    else if (name == "rgb")
    {
        GASValue ro, go, bo;
        UInt8 rc = (UInt8)ColorTransform.M_[0][1];
        UInt8 gc = (UInt8)ColorTransform.M_[1][1];
        UInt8 bc = (UInt8)ColorTransform.M_[2][1];
        UInt32 p = (rc << 16) | (gc << 8) | bc;
        *val = GASNumber(p);
        return true;
    }
    return GASObject::GetMember(penv, name, val);
}

// FUNCTION: 0x009C8060
bool GASColorTransformObject::SetMember(GASEnvironment *env, const GASString &name, const GASValue &value,
                                        const GASPropFlags &flags)
{
    if (name == "redMultiplier")
    {
        ColorTransform.M_[0][0] = Float(value.ToNumber(env));
        return true;
    }
    if (name == "greenMultiplier")
    {
        ColorTransform.M_[1][0] = Float(value.ToNumber(env));
        return true;
    }
    if (name == "blueMultiplier")
    {
        ColorTransform.M_[2][0] = Float(value.ToNumber(env));
        return true;
    }
    if (name == "alphaMultiplier")
    {
        ColorTransform.M_[3][0] = Float(value.ToNumber(env));
        return true;
    }
    if (name == "redOffset")
    {
        ColorTransform.M_[0][1] = Float(value.ToNumber(env));
        return true;
    }
    if (name == "greenOffset")
    {
        ColorTransform.M_[1][1] = Float(value.ToNumber(env));
        return true;
    }
    if (name == "blueOffset")
    {
        ColorTransform.M_[2][1] = Float(value.ToNumber(env));
        return true;
    }
    if (name == "alphaOffset")
    {
        ColorTransform.M_[3][1] = Float(value.ToNumber(env));
        return true;
    }
    if (name == "rgb")
    {
        ColorTransform.M_[0][0] = 0;
        ColorTransform.M_[1][0] = 0;
        ColorTransform.M_[2][0] = 0;
        UInt red = 0, green = 0, blue = 0;
        if (!GASNumberUtil::IsNaN(value.ToNumber(env)))
        {
            UInt rgb = UInt(value.ToNumber(env));
            red = (rgb >> 16) & 255;
            green = (rgb >> 8) & 255;
            blue = rgb & 255;
        }
        ColorTransform.M_[0][1] = Float(red);
        ColorTransform.M_[1][1] = Float(green);
        ColorTransform.M_[2][1] = Float(blue);
        return true;
    }
    return GASObject::SetMember(env, name, value, flags);
}

// FUNCTION: 0x009C89F0 GASColorTransformObject::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASColorTransformObjectGetObjectType(const GASColorTransformObject *p)
{
    return p->GASColorTransformObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009C8350 GFxObject_GetColorTransformProperties
void GFxObject_GetColorTransformProperties(GASEnvironment *penv, GASObject *pobj,
                                           GASValue params[GFxColorTransform_NumProperties])
{
    GASStringContext *psc = penv->GetSC();
    pobj->GetConstMemberRaw(psc, "redMultiplier", &(params[GFxColorTransform_RedMultiplier]));
    pobj->GetConstMemberRaw(psc, "greenMultiplier", &(params[GFxColorTransform_GreenMultiplier]));
    pobj->GetConstMemberRaw(psc, "blueMultiplier", &(params[GFxColorTransform_BlueMultiplier]));
    pobj->GetConstMemberRaw(psc, "alphaMultiplier", &(params[GFxColorTransform_AlphaMultiplier]));
    pobj->GetConstMemberRaw(psc, "redOffset", &(params[GFxColorTransform_RedOffset]));
    pobj->GetConstMemberRaw(psc, "greenOffset", &(params[GFxColorTransform_GreenOffset]));
    pobj->GetConstMemberRaw(psc, "blueOffset", &(params[GFxColorTransform_BlueOffset]));
    pobj->GetConstMemberRaw(psc, "alphaOffset", &(params[GFxColorTransform_AlphaOffset]));
}

// FUNCTION: 0x009C8A00 GASColorTransformObject::GASColorTransformObject
GASColorTransformObject::GASColorTransformObject(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_ColorTransform));
}
