// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxColorTransform.h"
#include "gfx/GFxNumber.h"

// FUNCTION: 0x009C7E10 GASColorTransformObject::GetMember
bool GASColorTransformObject::GetMember(GASEnvironment *env, const GASString &prop, GASValue *out)
{
    const GASColorTransform &cx = ColorTransform;
    if (prop == "redMultiplier")
    {
        *out = cx.M_[0][0];
        return true;
    }
    else if (prop == "greenMultiplier")
    {
        *out = cx.M_[1][0];
        return true;
    }
    else if (prop == "blueMultiplier")
    {
        *out = cx.M_[2][0];
        return true;
    }
    else if (prop == "alphaMultiplier")
    {
        *out = cx.M_[3][0];
        return true;
    }
    else if (prop == "redOffset")
    {
        *out = cx.M_[0][1];
        return true;
    }
    else if (prop == "greenOffset")
    {
        *out = cx.M_[1][1];
        return true;
    }
    else if (prop == "blueOffset")
    {
        *out = cx.M_[2][1];
        return true;
    }
    else if (prop == "alphaOffset")
    {
        *out = cx.M_[3][1];
        return true;
    }
    else if (prop == "rgb")
    {
        GASValue ro, go, bo;
        UInt8 rc = (UInt8)cx.M_[0][1];
        UInt8 gc = (UInt8)cx.M_[1][1];
        UInt8 bc = (UInt8)cx.M_[2][1];
        UInt32 p = (rc << 16) | (gc << 8) | bc;
        *out = GASNumber(p);
        return true;
    }
    return GASObject::GetMember(env, prop, out);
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
void GFxObject_GetColorTransformProperties(GASEnvironment *env, GASObject *object,
                                           GASValue props[GFxColorTransform_NumProperties])
{
    GASStringContext *sc = env->GetSC();
    object->GetConstMemberRaw(sc, "redMultiplier", &(props[GFxColorTransform_RedMultiplier]));
    object->GetConstMemberRaw(sc, "greenMultiplier", &(props[GFxColorTransform_GreenMultiplier]));
    object->GetConstMemberRaw(sc, "blueMultiplier", &(props[GFxColorTransform_BlueMultiplier]));
    object->GetConstMemberRaw(sc, "alphaMultiplier", &(props[GFxColorTransform_AlphaMultiplier]));
    object->GetConstMemberRaw(sc, "redOffset", &(props[GFxColorTransform_RedOffset]));
    object->GetConstMemberRaw(sc, "greenOffset", &(props[GFxColorTransform_GreenOffset]));
    object->GetConstMemberRaw(sc, "blueOffset", &(props[GFxColorTransform_BlueOffset]));
    object->GetConstMemberRaw(sc, "alphaOffset", &(props[GFxColorTransform_AlphaOffset]));
}

// FUNCTION: 0x009C8A00 GASColorTransformObject::GASColorTransformObject
GASColorTransformObject::GASColorTransformObject(GASEnvironment *env)
{
    Set__proto__(env->GetSC(), env->GetPrototype(GASBuiltin_ColorTransform));
}
