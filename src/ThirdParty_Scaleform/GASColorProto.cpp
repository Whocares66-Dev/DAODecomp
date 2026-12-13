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

enum ColorTransformField
{
    ColorMultiplier,
    ColorOffset
};

static inline void SetTransformValue(Float (&channel)[2], ColorTransformField field, GASNumber value)
{
    const Float component = static_cast<Float>(value);
    if (field == ColorMultiplier)
        channel[field] = component / 100.0f;
    else
        channel[field] = component;
}

static inline GASColorObject *ColorReceiver(const GASFnCall &fn)
{
    return static_cast<GASColorObject *>(fn.ThisPtr);
}

// FUNCTION: 0x009B9EA0
void GASColorProto::setTransform(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Color, "Color");
    if (GASColorObject *color = ColorReceiver(fn))
    {
        // VC8 emits a tail jump if the final character release is left to the destructor here.
        GPtr<GFxASCharacter> character = color->pCharacter;
        if (fn.NArgs >= 1 && character)
        {
            GASObjectInterface *transform = fn.Arg(0).ToObjectInterface(fn.Env);
            if (!transform)
            {
                character.Clear();
                _ReadWriteBarrier();
                return;
            }

            {
                GRenderer::Cxform cx = character->GetCxform();
                GASStringContext *context = fn.Env->GetSC();
                GASValue value;
                if (transform->GetConstMemberRaw(context, "ba", &value))
                    SetTransformValue(cx.M_[2], ColorMultiplier, value.ToNumber(fn.Env));
                if (transform->GetConstMemberRaw(context, "ga", &value))
                    SetTransformValue(cx.M_[1], ColorMultiplier, value.ToNumber(fn.Env));
                if (transform->GetConstMemberRaw(context, "ra", &value))
                    SetTransformValue(cx.M_[0], ColorMultiplier, value.ToNumber(fn.Env));
                if (transform->GetConstMemberRaw(context, "aa", &value))
                    SetTransformValue(cx.M_[3], ColorMultiplier, value.ToNumber(fn.Env));
                if (transform->GetConstMemberRaw(context, "bb", &value))
                    SetTransformValue(cx.M_[2], ColorOffset, value.ToNumber(fn.Env));
                if (transform->GetConstMemberRaw(context, "gb", &value))
                    SetTransformValue(cx.M_[1], ColorOffset, value.ToNumber(fn.Env));
                if (transform->GetConstMemberRaw(context, "rb", &value))
                    SetTransformValue(cx.M_[0], ColorOffset, value.ToNumber(fn.Env));
                if (transform->GetConstMemberRaw(context, "ab", &value))
                    SetTransformValue(cx.M_[3], ColorOffset, value.ToNumber(fn.Env));

                character->SetCxform(cx);
                character->SetAcceptAnimMoves(false);
            }
            character.Clear();
            _ReadWriteBarrier();
            return;
        }
        if (character)
        {
            character.Clear();
            _ReadWriteBarrier();
        }
    }
}

static inline Float ColorPercent(Float multiplier)
{
    return multiplier * 100.0f;
}

// FUNCTION: 0x009BA120
void GASColorProto::getTransform(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Color, "Color");
    if (GASColorObject *color = ColorReceiver(fn))
    {
        GPtr<GFxASCharacter> character = color->pCharacter;
        if (character)
        {
            const GRenderer::Cxform cx = character->GetCxform();
            GPtr<GASObject> result(new GASObject(), GPtr<GASObject>::Adopt);
            GASStringContext *context = fn.Env->GetSC();
            result->SetConstMemberRaw(context, "ba", ColorPercent(cx.M_[2][ColorMultiplier]));
            result->SetConstMemberRaw(context, "ga", ColorPercent(cx.M_[1][ColorMultiplier]));
            result->SetConstMemberRaw(context, "ra", ColorPercent(cx.M_[0][ColorMultiplier]));
            result->SetConstMemberRaw(context, "aa", ColorPercent(cx.M_[3][ColorMultiplier]));
            result->SetConstMemberRaw(context, "bb", cx.M_[2][ColorOffset]);
            result->SetConstMemberRaw(context, "gb", cx.M_[1][ColorOffset]);
            result->SetConstMemberRaw(context, "rb", cx.M_[0][ColorOffset]);
            result->SetConstMemberRaw(context, "ab", cx.M_[3][ColorOffset]);
            fn.Result->SetAsObject(result);
        }
    }
}

// FUNCTION: 0x009BA400
void GASColorProto::setRGB(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Color, "Color");
    if (GASColorObject *color = ColorReceiver(fn))
    {
        GPtr<GFxASCharacter> character = color->pCharacter;
        if (fn.NArgs >= 1 && character)
        {
            const UInt rgb = static_cast<UInt>(fn.Arg(0).ToNumber(fn.Env));
            GRenderer::Cxform cx = character->GetCxform();
            cx.M_[0][ColorMultiplier] = cx.M_[1][ColorMultiplier] = cx.M_[2][ColorMultiplier] = 0;
            cx.M_[0][ColorOffset] = (rgb >> 16) & 255;
            cx.M_[1][ColorOffset] = (rgb >> 8) & 255;
            cx.M_[2][ColorOffset] = rgb & 255;
            character->SetCxform(cx);
            character->SetAcceptAnimMoves(false);
            return;
        }
    }
}

static inline UInt ColorByte(Float channel)
{
    return static_cast<UInt>(channel) & 255;
}

// FUNCTION: 0x009BA550
void GASColorProto::getRGB(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Color, "Color");
    if (GASColorObject *color = ColorReceiver(fn))
    {
        GPtr<GFxASCharacter> character = color->pCharacter;
        if (character)
        {
            const GRenderer::Cxform cx = character->GetCxform();
            const UInt rgb = (ColorByte(cx.M_[0][ColorOffset]) << 16) | (ColorByte(cx.M_[1][ColorOffset]) << 8) |
                             ColorByte(cx.M_[2][ColorOffset]);
            fn.Result->SetUInt(rgb);
        }
    }
}

// FUNCTION: 0x009BAB30 GASColorCtorFunction::CreateNewObject
GASObject *GASColorCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASColorObject(env, 0);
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
        object = ColorReceiver(fn);
        object->SetTarget(target);
    }
    else
        object.AdoptPtr(new GASColorObject(fn.Env, target));
    fn.Result->SetAsObject(object);
}

// FUNCTION: 0x009BA7E0 GASPrototype<GASColorObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x009BA8F0 GASPrototype<GASColorObject,GASEnvironment>::DoesImplement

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
    GPtr<GASObject> proto(new GASColorProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor), GPtr<GASObject>::Adopt);
    gc->SetPrototype(GASBuiltin_Color, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Color), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x009BA9C0 GASPrototype<GASColorObject,GASEnvironment>::AddInterface
