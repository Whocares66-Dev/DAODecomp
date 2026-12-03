// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxShapeWithStyles.h"
#include "gfx/GFxText.h"
#include "gfx/Text/GFxTextDocView.h"
#include <new>

// From src/ThirdParty_Scaleform/0x00928520_GASTextFieldProto_updateImageSubstitution.cpp
// FUNCTION: 0x00928520
void GASTextFieldProto::updateImageSubstitution(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *pthis = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            GASString idStr = fn.Arg(0).ToString(fn.Env);
            if (pthis->pImageDescAssoc)
            {
                GPtr<GFxTextImageDesc> *pdesc;
                {
                    GFxString key(idStr.ToCStr());
                    pdesc = pthis->pImageDescAssoc->get(key);
                }
                if (pdesc)
                {
                    GFxTextImageDesc *desc = *pdesc;
                    if (fn.NArgs >= 2)
                    {
                        if (fn.Arg(1).IsNull() || fn.Arg(1).IsUndefined())
                        {
                            GFxTextDocView::ImageSubstitutor *pimgSubst = pthis->pDocument->CreateImageSubstitutor();
                            if (pimgSubst)
                            {
                                pimgSubst->RemoveImageDesc(desc);
                                pthis->pDocument->SetCompleteReformatReq();
                                pthis->RemoveIdImageDescAssoc(idStr.ToCStr());
                                pthis->SetDirtyFlag();
                            }
                        }
                        else
                        {
                            GASObject *pobj = fn.Arg(1).ToObject(fn.Env);
                            if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_BitmapData)
                            {
                                GASBitmapData *pbmp = static_cast<GASBitmapData *>(pobj);
                                GFxImageResource *pimgRes = pbmp->GetImage();
                                GPtr<GFxShapeWithStyles> pshape = *new GFxShapeWithStyles(0x1fe2);
                                pshape->SetToImage(pimgRes, true);
                                desc->pImageShape = pshape;
                                pthis->SetDirtyFlag();
                            }
                        }
                    }
                }
            }
        }
    }
}
