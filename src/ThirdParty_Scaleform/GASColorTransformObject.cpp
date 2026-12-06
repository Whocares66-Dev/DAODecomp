// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxColorTransform.h"
#include "gfx/GASColorTransformCtorFunction.h"
#include "gfx/GFxNumber.h"

// FUNCTION: 0x009C7E10
bool GASColorTransformObject::GetMember(GASEnvironment *env, const GASString &name, GASValue *value)
{
    if (name == "redMultiplier")
    {
        *value = GASValue(GASNumber(ColorTransform.M_[0][0]));
        return true;
    }
    if (name == "greenMultiplier")
    {
        *value = GASValue(GASNumber(ColorTransform.M_[1][0]));
        return true;
    }
    if (name == "blueMultiplier")
    {
        *value = GASValue(GASNumber(ColorTransform.M_[2][0]));
        return true;
    }
    if (name == "alphaMultiplier")
    {
        *value = GASValue(GASNumber(ColorTransform.M_[3][0]));
        return true;
    }
    if (name == "redOffset")
    {
        *value = GASValue(GASNumber(ColorTransform.M_[0][1]));
        return true;
    }
    if (name == "greenOffset")
    {
        *value = GASValue(GASNumber(ColorTransform.M_[1][1]));
        return true;
    }
    if (name == "blueOffset")
    {
        *value = GASValue(GASNumber(ColorTransform.M_[2][1]));
        return true;
    }
    if (name == "alphaOffset")
    {
        *value = GASValue(GASNumber(ColorTransform.M_[3][1]));
        return true;
    }
    if (name == "rgb")
    {
        GASValue red, green, blue;
        UInt rgb = (UByte(ColorTransform.M_[0][1]) << 16) | (UByte(ColorTransform.M_[1][1]) << 8) |
                   UByte(ColorTransform.M_[2][1]);
        *value = GASValue(GASNumber(rgb));
        return true;
    }
    return GASObject::GetMember(env, name, value);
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

// FUNCTION: 0x009C82E0 GASPrototype<GASColorTransformObject,GASEnvironment>::SetConstructor
template bool GASPrototype<GASColorTransformObject, GASEnvironment>::SetConstructor(GASStringContext *,
                                                                                    const GASValue &);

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

// FUNCTION: 0x009C83F0
void GASColorTransformProto::Concat(const GASFnCall &fn)
{
    if (fn.NArgs > 0)
    {
        GASObject *object = fn.Arg(0).ToObject(fn.Env);
        if (object)
        {
            CHECK_THIS_PTR(fn, ColorTransform, "ColorTransform");
            GASColorTransformObject *target = static_cast<GASColorTransformObject *>(fn.ThisPtr);
            if (object->GetObjectType() == Object_ColorTransform)
                target->ColorTransform.Concatenate(static_cast<GASColorTransformObject *>(object)->ColorTransform);
            else
            {
                GASValue properties[GFxColorTransform_NumProperties];
                GFxObject_GetColorTransformProperties(fn.Env, object, properties);
                GASColorTransform transform;
                transform.M_[0][0] = Float(properties[GFxColorTransform_RedMultiplier].ToNumber(fn.Env));
                transform.M_[1][0] = Float(properties[GFxColorTransform_GreenMultiplier].ToNumber(fn.Env));
                transform.M_[2][0] = Float(properties[GFxColorTransform_BlueMultiplier].ToNumber(fn.Env));
                transform.M_[3][0] = Float(properties[GFxColorTransform_AlphaMultiplier].ToNumber(fn.Env));
                transform.M_[0][1] = Float(properties[GFxColorTransform_RedOffset].ToNumber(fn.Env));
                transform.M_[1][1] = Float(properties[GFxColorTransform_GreenOffset].ToNumber(fn.Env));
                transform.M_[2][1] = Float(properties[GFxColorTransform_BlueOffset].ToNumber(fn.Env));
                transform.M_[3][1] = Float(properties[GFxColorTransform_AlphaOffset].ToNumber(fn.Env));
                target->ColorTransform.Concatenate(transform);
            }
        }
    }
}

// FUNCTION: 0x009C8570
void GASColorTransformProto::ToString(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, ColorTransform, "ColorTransform");
    const GASColorTransform &transform = static_cast<GASColorTransformObject *>(fn.ThisPtr)->ColorTransform;
    GASString values[] = {
        GASValue(transform.M_[0][0]).ToString(fn.Env, 6), GASValue(transform.M_[1][0]).ToString(fn.Env, 6),
        GASValue(transform.M_[2][0]).ToString(fn.Env, 6), GASValue(transform.M_[3][0]).ToString(fn.Env, 6),
        GASValue(transform.M_[0][1]).ToString(fn.Env, 6), GASValue(transform.M_[1][1]).ToString(fn.Env, 6),
        GASValue(transform.M_[2][1]).ToString(fn.Env, 6), GASValue(transform.M_[3][1]).ToString(fn.Env, 6)};
    GFxString result;
    result += "(redMultiplier=";
    result += values[0].ToCStr();
    result += ", greenMultiplier=";
    result += values[1].ToCStr();
    result += ", blueMultiplier=";
    result += values[2].ToCStr();
    result += ", alphaMultiplier=";
    result += values[3].ToCStr();
    result += ", redOffset=";
    result += values[4].ToCStr();
    result += ", greenOffset=";
    result += values[5].ToCStr();
    result += ", blueOffset=";
    result += values[6].ToCStr();
    result += ", alphaOffset=";
    result += values[7].ToCStr();
    result += ")";
    fn.Result->SetString(fn.Env->CreateString(result));
}

// FUNCTION: 0x009C88C0
void GASColorTransformProto::GlobalCtor(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == Object_ColorTransform)
    {
        GPtr<GASColorTransformObject> object = static_cast<GASColorTransformObject *>(fn.ThisPtr);
        fn.Result->SetAsObject(object);
        if (fn.NArgs > 7)
        {
            GASColorTransform &transform = object->ColorTransform;
            transform.M_[0][0] = fn.Arg(0).ToNumber(fn.Env);
            transform.M_[1][0] = fn.Arg(1).ToNumber(fn.Env);
            transform.M_[2][0] = fn.Arg(2).ToNumber(fn.Env);
            transform.M_[3][0] = fn.Arg(3).ToNumber(fn.Env);
            transform.M_[0][1] = fn.Arg(4).ToNumber(fn.Env);
            transform.M_[1][1] = fn.Arg(5).ToNumber(fn.Env);
            transform.M_[2][1] = fn.Arg(6).ToNumber(fn.Env);
            transform.M_[3][1] = fn.Arg(7).ToNumber(fn.Env);
        }
    }
}

// FUNCTION: 0x009C89F0 GASColorTransformObject::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASColorTransformObjectGetObjectType(const GASColorTransformObject *p)
{
    return p->GASColorTransformObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009C8A00 GASColorTransformObject::GASColorTransformObject
GASColorTransformObject::GASColorTransformObject(GASEnvironment *env)
{
    Set__proto__(env->GetSC(), env->GetPrototype(GASBuiltin_ColorTransform));
}

// FUNCTION: 0x009C8A60 GASPrototype<GASColorTransformObject,GASEnvironment>::GASPrototype
template GASPrototype<GASColorTransformObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                             const GASFunctionRef &);

// FUNCTION: 0x009C8F10 GASPrototype<GASColorTransformObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASColorTransformObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009C8FC0 GASColorTransformCtorFunction::CreateNewObject
GASObject *GASColorTransformCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASColorTransformObject(env);
}

// FUNCTION: 0x009C8FF0
GASColorTransformProto::GASColorTransformProto(GASStringContext *psc, GASObject *prototype,
                                               const GASFunctionRef &constructor)
    : GASPrototype<GASColorTransformObject>(psc, prototype, constructor)
{
    for (int i = 0; FunctionTable[i].Name; ++i)
    {
        GASColorTransformObject::SetMemberRaw(
            psc, psc->CreateConstString(FunctionTable[i].Name),
            GASFunctionRef(*new GASCFunctionObject(psc, prototype, FunctionTable[i].Function)),
            GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_ReadOnly);
    }
    SetMemberRaw(psc, psc->CreateConstString("redMultiplier"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("greenMultiplier"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("blueMultiplier"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("alphaMultiplier"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("redOffset"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("greenOffset"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("blueOffset"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("alphaOffset"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("rgb"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
}

// FUNCTION: 0x009C95B0 GASColorTransformCtorFunction::Register
GASFunctionRef GASColorTransformCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASColorTransformCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASColorTransformProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_ColorTransform, proto);
    gc->FlashGeomPackage->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_ColorTransform), GASValue(ctor));
    return ctor;
}

const GASNameFunction GASColorTransformProto::FunctionTable[] = {
    {"concat", &GASColorTransformProto::Concat}, {"toString", &GASColorTransformProto::ToString}, {0, 0}};

// FUNCTION: 0x009C8B70 GASPrototype<GASColorTransformObject,GASEnvironment>::GetMemberRaw

// FUNCTION: 0x009C8D30 GASPrototype<GASColorTransformObject,GASEnvironment>::DoesImplement

// FUNCTION: 0x009C8E00 GASPrototype<GASColorTransformObject,GASEnvironment>::AddInterface
