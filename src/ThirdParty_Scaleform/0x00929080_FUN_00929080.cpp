// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#define GFXTEXTIMAGEDESC_OUT_OF_LINE
#include "gfx/GUTF8Util.h"

#include "gfx/GRenderer.h"

#include "gfx/GFxCharacter.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxText.h"
#include "gfx/Text/GFxTextDocView.h"
#include "gfx/GFxTextFormat.h"
#include "gfx/GFxAsBroadcaster.h"

#include "gfx/GFxNumber.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxMouse.h"

#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxLoadProcess.h"

#include "gfx/GFxBitmapData.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxIMEManager.h"
#include "gfx/GFxEditTextCharacter.h"

// Builds one image substitution (subString, image, size, base line, id) from a setImageSubstitutions element.
// FUNCTION: 0x00929080
void GFxEditTextCharacter::ProceedImageSubstitution(const GASFnCall& fnArg, int idxArg, const GASValue* veArg)
{
    if (veArg && veArg->IsObject())
    {
        GASObject* eobjVar = veArg->ToObject(fnArg.Env);
        GASSERT(eobjVar);
        GASValue valVar;
        GFxTextDocView::ImageSubstitutor* imgSubstVar = pDocument->CreateImageSubstitutor();
        if (!imgSubstVar)
        return;
        GFxTextDocView::ImageSubstitutor::Element isElemVar;
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "subString", &valVar))
        {
            GASString strVar = valVar.ToString(fnArg.Env);
            UPInt wstrLenVar = strVar.GetLength();
            wstrLenVar = GTL::gpmin(wstrLenVar, (UPInt)(sizeof(isElemVar.SubString)/sizeof(isElemVar.SubString[0]) - 1));

            GUTF8Util::DecodeString(isElemVar.SubString, strVar.ToCStr(), wstrLenVar + 1);
            isElemVar.SubStringLen = (UByte)wstrLenVar;

            if (isElemVar.SubStringLen > 15)
            {
                LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - length of subString should not exceed 15 characters\n",
                GetName().ToCStr(), idxArg);
                return;
            }
        }
        else
        {

            LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - subString should be specified\n",
            GetName().ToCStr(), idxArg);
            return;
        }
        GPtr<GFxShapeWithStyles> imgShapeVar;
        Float screenWidthVar = 0, screenHeightVar = 0;
        Float origWidthVar = 0, origHeightVar = 0;
        Float baseLineXVar = 0, baseLineYVar = 0;
        const char* idStrVar = NULL;
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "image", &valVar))
        {
            GASObject* iobjVar = valVar.ToObject(fnArg.Env);
            if (iobjVar && iobjVar->GetObjectType() == Object_BitmapData)
            {
                GASBitmapData* bmpDataVar = static_cast<GASBitmapData*>(iobjVar);
                GFxImageResource* imgResVar = bmpDataVar->GetImage();
                imgShapeVar = *new GFxShapeWithStyles(0x1FE2);
                imgShapeVar->SetToImage(imgResVar, true);

                screenWidthVar = origWidthVar = (Float)PixelsToTwips(imgResVar->GetWidth());
                screenHeightVar = origHeightVar = (Float)PixelsToTwips(imgResVar->GetHeight());
                if (origWidthVar == 0 || origHeightVar == 0)
                {
                    LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - image has one zero dimension\n",
                    GetName().ToCStr(), idxArg);
                    return;
                }
            }
        }
        if (!imgShapeVar)
        {
            LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - 'image' is not specified or not a BitmapData\n",
            GetName().ToCStr(), idxArg);
            return;
        }
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "width", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            screenWidthVar = (Float)PixelsToTwips(vVar);
        }
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "height", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            screenHeightVar = (Float)PixelsToTwips(vVar);
        }
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "baseLineX", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            baseLineXVar = (Float)PixelsToTwips(vVar);
        }
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "baseLineY", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            baseLineYVar = (Float)PixelsToTwips(vVar);
        }
        else
        {

            baseLineYVar = origHeightVar - PixelsToTwips(1.0f);
        }
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "id", &valVar))
        {
            idStrVar = valVar.ToString(fnArg.Env).ToCStr();
        }

        isElemVar.pImageDesc = *new GFxTextImageDesc;
        GASSERT(isElemVar.pImageDesc);
        isElemVar.pImageDesc->pImageShape = imgShapeVar;
        isElemVar.pImageDesc->BaseLineX = (SInt)baseLineXVar;
        isElemVar.pImageDesc->BaseLineY = (SInt)baseLineYVar;
        isElemVar.pImageDesc->ScreenWidth = (UInt)screenWidthVar;
        isElemVar.pImageDesc->ScreenHeight = (UInt)screenHeightVar;
        if (idStrVar)
        AddIdImageDescAssoc(idStrVar, isElemVar.pImageDesc);
        isElemVar.pImageDesc->Matrix.AppendTranslation(-baseLineXVar, -baseLineYVar);
        isElemVar.pImageDesc->Matrix.AppendScaling(screenWidthVar/origWidthVar, screenHeightVar/origHeightVar);

        imgSubstVar->AddImageDesc(isElemVar);
        pDocument->SetCompleteReformatReq();
        SetDirtyFlag();
    }
}
