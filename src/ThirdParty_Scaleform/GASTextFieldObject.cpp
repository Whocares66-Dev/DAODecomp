// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"

class GFxASCharacter;

template <> __forceinline GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>();

#include "gfx/GFxText.h"
#include "gfx/Text/GFxTextDocView.h"
#include "gfx/GFxAction.h"
// Emit the inline override without instantiating
// GASPrototype<GASTextFieldObject>.
#pragma inline_depth(0)

GASObjectInterface::ObjectType ForceEmit_GASTextFieldObject_GetObjectType(const GASTextFieldObject *object)
{
    return object->GASTextFieldObject::GetObjectType();
}

#pragma inline_depth()
// FUNCTION: 0x008CED90 GASTextFieldObject::GetObjectType

template <> __forceinline GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>()
{
    CheckProxy();
    return GPtr<GFxASCharacter>(pObject);
}

// FUNCTION: 0x009297C0
GASTextFieldObject::GASTextFieldObject(GASStringContext *psc, GASObject *pprototype) : GASObject()
{
    pIMECompositionStringStyles = 0;
    Set__proto__(psc, pprototype);
}

// FUNCTION: 0x00929820 GASTextFieldObject::GetASCharacter

// FUNCTION: 0x00929890
GASTextFieldObject::GASTextFieldObject(GASEnvironment *penv) : GASObject()
{
    pIMECompositionStringStyles = 0;
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_TextField));
}

// FUNCTION: 0x00929900
GASTextFieldObject::GASTextFieldObject(GASGlobalContext *gCtxt, GFxASCharacter *ptextfield)
    : GASObject(), pTextField(ptextfield)
{
    GASEnvironment *penv = ptextfield->GetASEnvironment();
    Set__proto__(penv->GetSC(), gCtxt->GetPrototype(GASBuiltin_TextField));
    pIMECompositionStringStyles = 0;
}

// FUNCTION: 0x009299A0
GASTextFieldObject::~GASTextFieldObject()
{
    delete pIMECompositionStringStyles;
}

#pragma inline_depth(0)
