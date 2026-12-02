// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GASTransformCtorFunction.h"
#include "gfx/GFxTransform.h"

// Defines the enumerable transform properties on the prototype.
// FUNCTION: 0x009C47B0
GASTransformProto::GASTransformProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASTransformObject>(psc, prototype, constructor)
{
    GASValue undefVal;
    GASObject::SetMemberRaw(psc, psc->CreateConstString("matrix"), undefVal, GASPropFlags::PropFlag_DontDelete);
    GASObject::SetMemberRaw(psc, psc->CreateConstString("concatenatedMatrix"), undefVal,
                            GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_ReadOnly);
    GASObject::SetMemberRaw(psc, psc->CreateConstString("colorTransform"), undefVal, GASPropFlags::PropFlag_DontDelete);
    GASObject::SetMemberRaw(psc, psc->CreateConstString("concatenatedColorTransform"), undefVal,
                            GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_ReadOnly);
    GASObject::SetMemberRaw(psc, psc->CreateConstString("pixelBounds"), undefVal, GASPropFlags::PropFlag_DontDelete);
}

// FUNCTION: 0x009C4430 GASPrototype<GASTransformObject,GASEnvironment>::GASPrototype
// FUNCTION: 0x009C4360
void GASTransformProto::GlobalCtor(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        GFxASCharacter *target = fn.Env->FindTargetByValue(fn.Arg(0));
        if (!target)
        {
            fn.Result->SetUndefined();
            return;
        }

        GPtr<GASTransformObject> object;
        if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == Object_Transform && !fn.ThisPtr->IsBuiltinPrototype())
            object = static_cast<GASTransformObject *>(fn.ThisPtr);
        else
            object = *new GASTransformObject(fn.Env, 0);
        object->FUN_009C3870(target);
        fn.Result->SetAsObject(object);
    }
}

// FUNCTION: 0x009C4780 GASTransformCtorFunction::CreateNewObject
GASObject *GASTransformCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASTransformObject(penv, 0);
}

// FUNCTION: 0x009C49B0 GASTransformCtorFunction::Register
GASFunctionRef GASTransformCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASTransformCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASTransformProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Transform, proto);
    gc->FlashGeomPackage->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Transform), GASValue(ctor));
    return ctor;
}
