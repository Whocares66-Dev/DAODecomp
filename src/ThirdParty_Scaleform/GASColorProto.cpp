// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxColor.h"
#include "gfx/GASColorCtorFunction.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

extern const GASNameFunction g_gasColorFunctionTable[];

// FUNCTION: 0x009B9E50 GASColorObject::SetTarget
void GASColorObject::SetTarget(GFxASCharacter *target)
{
    pCharacter = target;
}

// FUNCTION: 0x009B9EA0
void GASColorProto::setTransform(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Color, "Color");
    GASColorObject *color = static_cast<GASColorObject *>(fn.ThisPtr);
    if (color)
    {
        GPtr<GFxASCharacter> strong = color->pCharacter;
        GFxASCharacter *character = strong.GetPtr();
        strong.NullWithoutRelease();
        if (fn.NArgs >= 1 && character)
        {
            GASObjectInterface *transform = fn.Arg(0).ToObjectInterface(fn.Env);
            if (!transform)
            {
                character->Release();
                _ReadWriteBarrier();
                return;
            }

            {
                GRenderer::Cxform cx = character->GetCxform();
                GASStringContext *context = fn.Env->GetSC();
                GASValue value;
                if (transform->GetConstMemberRaw(context, "ba", &value))
                    cx.M_[2][0] = (Float)value.ToNumber(fn.Env) / 100.0;
                if (transform->GetConstMemberRaw(context, "ga", &value))
                    cx.M_[1][0] = (Float)value.ToNumber(fn.Env) / 100.0;
                if (transform->GetConstMemberRaw(context, "ra", &value))
                    cx.M_[0][0] = (Float)value.ToNumber(fn.Env) / 100.0;
                if (transform->GetConstMemberRaw(context, "aa", &value))
                    cx.M_[3][0] = (Float)value.ToNumber(fn.Env) / 100.0;
                if (transform->GetConstMemberRaw(context, "bb", &value))
                    cx.M_[2][1] = (Float)value.ToNumber(fn.Env);
                if (transform->GetConstMemberRaw(context, "gb", &value))
                    cx.M_[1][1] = (Float)value.ToNumber(fn.Env);
                if (transform->GetConstMemberRaw(context, "rb", &value))
                    cx.M_[0][1] = (Float)value.ToNumber(fn.Env);
                if (transform->GetConstMemberRaw(context, "ab", &value))
                    cx.M_[3][1] = (Float)value.ToNumber(fn.Env);

                character->SetCxform(cx);
                character->SetAcceptAnimMoves(false);
            }
            character->Release();
            _ReadWriteBarrier();
            return;
        }
        if (character)
        {
            character->Release();
            _ReadWriteBarrier();
        }
    }
}

// FUNCTION: 0x009BA120
void GASColorProto::getTransform(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Color, "Color");
    GASColorObject *color = static_cast<GASColorObject *>(fn.ThisPtr);
    if (color)
    {
        GPtr<GFxASCharacter> character = color->pCharacter;
        if (character)
        {
            GRenderer::Cxform cx = character->GetCxform();
            GPtr<GASObject> result = *new GASObject();
            GASStringContext *context = fn.Env->GetSC();
            result->SetConstMemberRaw(context, "ba", GASValue((Float)(cx.M_[2][0] * 100.0)));
            result->SetConstMemberRaw(context, "ga", GASValue((Float)(cx.M_[1][0] * 100.0)));
            result->SetConstMemberRaw(context, "ra", GASValue((Float)(cx.M_[0][0] * 100.0)));
            result->SetConstMemberRaw(context, "aa", GASValue((Float)(cx.M_[3][0] * 100.0)));
            result->SetConstMemberRaw(context, "bb", GASValue(cx.M_[2][1]));
            result->SetConstMemberRaw(context, "gb", GASValue(cx.M_[1][1]));
            result->SetConstMemberRaw(context, "rb", GASValue(cx.M_[0][1]));
            result->SetConstMemberRaw(context, "ab", GASValue(cx.M_[3][1]));
            fn.Result->SetAsObject(result);
        }
    }
}

// FUNCTION: 0x009BA400
void GASColorProto::setRGB(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Color, "Color");
    GASColorObject *color = static_cast<GASColorObject *>(fn.ThisPtr);
    if (color)
    {
        GPtr<GFxASCharacter> strong = color->pCharacter;
        GFxASCharacter *character = strong.GetPtr();
        strong.NullWithoutRelease();
        if (fn.NArgs >= 1 && character)
        {
            UInt rgb = (UInt)fn.Arg(0).ToNumber(fn.Env);
            GRenderer::Cxform cx = character->GetCxform();
            cx.M_[0][0] = cx.M_[1][0] = cx.M_[2][0] = 0;
            cx.M_[0][1] = (Float)((rgb >> 16) & 255);
            cx.M_[1][1] = (Float)((rgb >> 8) & 255);
            cx.M_[2][1] = (Float)(rgb & 255);
            character->SetCxform(cx);
            character->SetAcceptAnimMoves(false);
            character->Release();
            return;
        }
        if (character)
            character->Release();
    }
}

// FUNCTION: 0x009BA550
void GASColorProto::getRGB(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Color, "Color");
    GASColorObject *color = static_cast<GASColorObject *>(fn.ThisPtr);
    if (color)
    {
        GPtr<GFxASCharacter> character = color->pCharacter;
        if (character)
        {
            GRenderer::Cxform cx = character->GetCxform();
            UInt rgb = (((UInt)cx.M_[0][1] & 255) << 16) | (((UInt)cx.M_[1][1] & 255) << 8) | ((UInt)cx.M_[2][1] & 255);
            fn.Result->SetUInt(rgb);
        }
    }
}

// FUNCTION: 0x009BA680
GASColorObject::GASColorObject(GASEnvironment *env, GFxASCharacter *character)
{
    pCharacter = character;
    Set__proto__(env->GetSC(), env->GetPrototype(GASBuiltin_Color));
}

// FUNCTION: 0x009BA730
void GASColorProto::GlobalCtor(const GASFnCall &fn)
{
    GFxASCharacter *target = 0;
    if (fn.NArgs >= 1)
        target = fn.Env->FindTargetByValue(fn.Arg(0));

    GPtr<GASColorObject> object;
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == Object_Color)
    {
        object = static_cast<GASColorObject *>(fn.ThisPtr);
        object->SetTarget(target);
    }
    else
        object = *new GASColorObject(fn.Env, target);
    fn.Result->SetAsObject(object);
}

// FUNCTION: 0x009BA7E0 GASPrototype<GASColorObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x009BA8F0 GASPrototype<GASColorObject,GASEnvironment>::DoesImplement
template bool GASPrototype<GASColorObject, GASEnvironment>::DoesImplement(GASEnvironment *, const GASObject *) const;

// FUNCTION: 0x009BAB30 GASColorCtorFunction::CreateNewObject
GASObject *GASColorCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASColorObject(env, 0);
}

// FUNCTION: 0x009BAB60
GASColorProto::GASColorProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASColorObject>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasColorFunctionTable, prototype);
}

const GASNameFunction g_gasColorFunctionTable[] = {{"setTransform", &GASColorProto::setTransform},
                                                   {"getTransform", &GASColorProto::getTransform},
                                                   {"setRGB", &GASColorProto::setRGB},
                                                   {"getRGB", &GASColorProto::getRGB},
                                                   {0, 0}};

// FUNCTION: 0x009BABA0 GASColorCtorFunction::Register
GASFunctionRef GASColorCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASColorCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASColorProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Color, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Color), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x009BA9C0 GASPrototype<GASColorObject,GASEnvironment>::AddInterface
