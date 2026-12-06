// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxTransform.h"
#include "gfx/GFxAction.h"
#include "gfx/GASTransformCtorFunction.h"

template <> inline GWeakPtr<GFxMovieRoot>::operator GPtr<GFxMovieRoot>()
{
    CheckProxy();
    return GPtr<GFxMovieRoot>(pObject);
}

// FUNCTION: 0x008CFEE0 GASTransformObject::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASTransformObjectGetObjectType(const GASTransformObject *p)
{
    return p->GASTransformObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009C3870 GASTransformObject::SetTarget
void GASTransformObject::SetTarget(GFxASCharacter *character)
{
    if (character)
    {
        TargetHandle = character->GetCharacterHandle();
        MovieRoot = character->GetMovieRoot();
    }
    else
    {
        MovieRoot = 0;
        TargetHandle = 0;
    }
}

// FUNCTION: 0x009C3950 GASTransformObject::SetMember
bool GASTransformObject::SetMember(GASEnvironment *env, const GASString &name, const GASValue &value,
                                   const GASPropFlags &flags)
{
    if (name == "pixelBounds")
    {
        return true;
    }
    else if (name == "colorTransform")
    {
        GPtr<GFxMovieRoot> rootMovie = MovieRoot;
        if (rootMovie)
        {
            GPtr<GFxASCharacter> character = TargetHandle->ResolveCharacter(rootMovie);
            if (character)
            {
                GPtr<GASObject> object = value.ToObject(env);
                if (object && object->GetObjectType() == GASObject::Object_ColorTransform)
                {
                    GASColorTransformObject *cxformObject = (GASColorTransformObject *)object.GetPtr();
                    if (cxformObject)
                    {
                        GASColorTransform *cxform = cxformObject->GetColorTransform();
                        character->SetCxform(*cxform);
                        character->SetAcceptAnimMoves(false);
                    }
                }
            }
        }
        return true;
    }
    else if (name == "matrix")
    {
        GPtr<GFxMovieRoot> rootMovie = MovieRoot;
        if (rootMovie)
        {
            GPtr<GFxASCharacter> character = TargetHandle->ResolveCharacter(rootMovie);
            if (character)
            {
                GPtr<GASObject> object = value.ToObject(env);
                if (object && object->GetObjectType() == GASObject::Object_Matrix)
                {
                    GASMatrixObject *matrixObject = (GASMatrixObject *)object.GetPtr();
                    if (matrixObject)
                    {
                        GMatrix2D m = matrixObject->GetMatrix(env);
                        m.M_[0][2] = PixelsToTwips(m.M_[0][2]);
                        m.M_[1][2] = PixelsToTwips(m.M_[1][2]);
                        character->SetMatrix(m);
                    }
                }
            }
        }
        return true;
    }
    return GASObject::SetMember(env, name, value, flags);
}

// FUNCTION: 0x009C3B60
bool GASTransformObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    if (name == "pixelBounds")
    {
        bool rv = true;
        GPtr<GFxMovieRoot> pmovieRoot = MovieRoot;
        do
        {
            if (pmovieRoot)
            {
                GPtr<GFxASCharacter> ptarget = TargetHandle->ResolveCharacter(pmovieRoot);
                if (ptarget)
                {
                    GRectF bounds = ptarget->GetBounds(ptarget->GetMatrix());
                    GASRect r((GASNumber)gfrnd(GFC_TWIPS_TO_PIXELS(bounds.Left)),
                              (GASNumber)gfrnd(GFC_TWIPS_TO_PIXELS(bounds.Top)),
                              GSize<GASNumber>((GASNumber)gfrnd(GFC_TWIPS_TO_PIXELS(bounds.Width())),
                                               (GASNumber)gfrnd(GFC_TWIPS_TO_PIXELS(bounds.Height()))));
                    PixelBounds->SetProperties(penv, r);
                    val->SetAsObject(PixelBounds);
                    break;
                }
            }
            rv = false;
            val->SetUndefined();
        } while (0);
        return rv;
    }
    else if (name == "colorTransform")
    {
        bool rv = true;
        GPtr<GFxMovieRoot> pmovieRoot = MovieRoot;
        do
        {
            if (pmovieRoot)
            {
                GPtr<GFxASCharacter> ptarget = TargetHandle->ResolveCharacter(pmovieRoot);
                if (ptarget)
                {
                    GASColorTransform ct = ptarget->GetCxform();
                    ColorTransform->SetColorTransform(ct);
                    val->SetAsObject(ColorTransform);
                    break;
                }
            }
            rv = false;
            val->SetUndefined();
        } while (0);
        return rv;
    }
    else if (name == "matrix")
    {
        bool rv = true;
        GPtr<GFxMovieRoot> pmovieRoot = MovieRoot;
        do
        {
            if (pmovieRoot)
            {
                GPtr<GFxASCharacter> ptarget = TargetHandle->ResolveCharacter(pmovieRoot);
                if (ptarget)
                {
                    GMatrix2D m = ptarget->GetMatrix();
                    Matrix->SetMatrixTwips(penv->GetSC(), m);
                    val->SetAsObject(Matrix);
                    break;
                }
            }
            rv = false;
            val->SetUndefined();
        } while (0);
        return rv;
    }
    else if (name == "concatenatedColorTransform")
    {
        GASColorTransform ct;
        GPtr<GFxMovieRoot> pmovieRoot = MovieRoot;
        if (pmovieRoot)
        {
            GPtr<GFxASCharacter> ptarget = TargetHandle->ResolveCharacter(pmovieRoot);
            if (ptarget)
            {
                GFxASCharacter *pcur = ptarget;
                while (pcur)
                {
                    ct.Concatenate(pcur->GetCxform());
                    pcur = pcur->GetParent();
                }
            }
        }
        GPtr<GASColorTransformObject> pct = *new GASColorTransformObject(penv);
        pct->SetColorTransform(ct);
        *val = GASValue(pct.GetPtr());
        return true;
    }
    else if (name == "concatenatedMatrix")
    {
        GMatrix2D m;
        GPtr<GFxMovieRoot> pmovieRoot = MovieRoot;
        if (pmovieRoot)
        {
            GPtr<GFxASCharacter> ptarget = TargetHandle->ResolveCharacter(pmovieRoot);
            if (ptarget)
            {
                GFxASCharacter *pcur = ptarget;
                while (pcur)
                {
                    m.Prepend(pcur->GetMatrix());
                    pcur = pcur->GetParent();
                }
            }
        }
        GPtr<GASMatrixObject> pm = *new GASMatrixObject(penv);
        pm->SetMatrixTwips(penv->GetSC(), m);
        *val = GASValue(pm.GetPtr());
        return true;
    }
    return GASObject::GetMember(penv, name, val);
}

// FUNCTION: 0x009C41A0 GASTransformObject::~GASTransformObject
// FUNCTION: 0x009C4250
GASTransformObject::GASTransformObject(GASEnvironment *penv, GFxASCharacter *pcharacter) : GASObject()
{
    SetTarget(pcharacter);
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Transform));
    Matrix = *static_cast<GASMatrixObject *>(
        penv->OperatorNew(penv->GetGC()->FlashGeomPackage, penv->GetBuiltin(GASBuiltin_Matrix)));
    ColorTransform = *static_cast<GASColorTransformObject *>(
        penv->OperatorNew(penv->GetGC()->FlashGeomPackage, penv->GetBuiltin(GASBuiltin_ColorTransform)));
    PixelBounds = *static_cast<GASRectangleObject *>(
        penv->OperatorNew(penv->GetGC()->FlashGeomPackage, penv->GetBuiltin(GASBuiltin_Rectangle)));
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
        object->SetTarget(target);
        fn.Result->SetAsObject(object);
    }
}

// FUNCTION: 0x009C4780 GASTransformCtorFunction::CreateNewObject
GASObject *GASTransformCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASTransformObject(env, 0);
}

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

// FUNCTION: 0x009C4540 GASPrototype<GASTransformObject,GASEnvironment>::GetMemberRaw
