// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxTransform.h"
#include "gfx/GFxAction.h"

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
    FUN_009C3870(pcharacter);
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Transform));
    Matrix = *static_cast<GASMatrixObject *>(
        penv->OperatorNew(penv->GetGC()->FlashGeomPackage, penv->GetBuiltin(GASBuiltin_Matrix)));
    ColorTransform = *static_cast<GASColorTransformObject *>(
        penv->OperatorNew(penv->GetGC()->FlashGeomPackage, penv->GetBuiltin(GASBuiltin_ColorTransform)));
    PixelBounds = *static_cast<GASRectangleObject *>(
        penv->OperatorNew(penv->GetGC()->FlashGeomPackage, penv->GetBuiltin(GASBuiltin_Rectangle)));
}
