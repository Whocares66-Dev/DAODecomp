// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GUTF8Util.h"
#include "gfx/GRenderer.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxEditTextCharacter.h"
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
#include "gfx/GFxArray.h"
#include "gfx/GFxIMEManager.h"
#include "gfx/GASStyleSheetProto.h"
#include "gfx/Text/GFxStyledText.h"
#include "gfx/Text/GFxStyleSheet.h"
#include <string.h>

const GFxWStringBuffer &GFxTextClipboard::GetText() const
{
    return PlainText;
}

// FUNCTION: 0x0091FB70 GFxTextIMEStyle::SetElement

// FUNCTION: 0x0091FF20
static GFxTextIMEStyle::Category GFx_StringToIMEStyleCategory(const GASString &categoryStrArg)
{
    GFxTextIMEStyle::Category catVar = GFxTextIMEStyle::SC_MaxNum;
    if (categoryStrArg == "compositionSegment")
        catVar = GFxTextIMEStyle::SC_CompositionSegment;
    else if (categoryStrArg == "clauseSegment")
        catVar = GFxTextIMEStyle::SC_ClauseSegment;
    else if (categoryStrArg == "convertedSegment")
        catVar = GFxTextIMEStyle::SC_ConvertedSegment;
    else if (categoryStrArg == "phraseLengthAdj")
        catVar = GFxTextIMEStyle::SC_PhraseLengthAdj;
    else if (categoryStrArg == "lowConfSegment")
        catVar = GFxTextIMEStyle::SC_LowConfSegment;
    return catVar;
}

namespace
{
struct KeyMapEntryComparator
{
    int Compare(const GFxTextKeyMap::KeyMapEntry &p1Arg, const GFxTextKeyMap::KeyMapEntry &p2Arg) const
    {
        return (int)p1Arg.KeyCode - (int)p2Arg.KeyCode;
    }
};

struct KeyCodeComparator
{
    int Compare(const GFxTextKeyMap::KeyMapEntry &p1Arg, UInt keyCodeArg) const
    {
        return (int)p1Arg.KeyCode - (int)keyCodeArg;
    }
};

} // namespace
// The original calls this instantiation out of line (0x009261F0, instantiated in GFxEditTextCharacter.cpp);
// garray_base::insert is GINLINE for
// GFxButtonCharacterDef::Read (0x0096FAC0), which inlines it.
template __declspec(noinline) void GTL::garray_base<
    GFxTextKeyMap::KeyMapEntry, GTL::garray<GFxTextKeyMap::KeyMapEntry> >::insert(UPInt,
                                                                                  const GFxTextKeyMap::KeyMapEntry &);

GFxTextKeyMap *GFxTextKeyMap::InitMacKeyMap()
{
    return InitWindowsKeyMap();
}

#pragma inline_depth(0)
void EmitCharacterPropagateEvents(GFxCharacter &character, const GFxEventId &event, int *keyMask)
{
    character.GFxCharacter::PropagateMouseEvent(event);
    character.GFxCharacter::PropagateKeyEvent(event, keyMask);
}

UInt EmitTextDocumentListenerOnKey(GFxTextDocView::DocumentListener &listener, GFxTextEditorKit &editor, UInt keyCode)
{
    return listener.GFxTextDocView::DocumentListener::Editor_OnKey(editor, keyCode);
}

UInt EmitGFxEditTextCharacterDef_GetResourceTypeCode(const GFxEditTextCharacterDef &def)
{
    return def.GFxEditTextCharacterDef::GetResourceTypeCode();
}

#pragma inline_depth()

// FUNCTION: 0x009241D0
void GASTextFieldProto::GetIMECompositionStringStyle(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();
    if (fnArg.ThisPtr)
    {
        GPtr<GASTextFieldObject> asTextObjVar;
        if (fnArg.ThisPtr->GetObjectType() == Object_TextField)
        {
            GFxEditTextCharacter *thisVar = static_cast<GFxEditTextCharacter *>(fnArg.ThisPtr);
            asTextObjVar = thisVar->ASTextFieldObj;
        }
        else if (fnArg.ThisPtr->GetObjectType() == Object_TextFieldASObject)
        {
            asTextObjVar = static_cast<GASTextFieldObject *>(fnArg.ThisPtr);
        }
        if (asTextObjVar)
        {
            GFxTextIMEStyle *imeStylesVar = asTextObjVar->GetIMECompositionStringStyles();
            if (imeStylesVar)
            {
                GASString categoryStrVar(fnArg.Arg(0).ToString(fnArg.Env));
                GFxTextIMEStyle::Category catVar = GFx_StringToIMEStyleCategory(categoryStrVar);
                if (catVar >= GFxTextIMEStyle::SC_MaxNum)
                    return;
                const GFxTextHighlightInfo &hinfoVar = imeStylesVar->GetElement(catVar);
                MakeStyle(fnArg, hinfoVar);
            }
        }
    }
}

// FUNCTION: 0x009243E0 std::garray<GFxTextKeyMap::KeyMapEntry>::resize_impl

extern "C" void _ReadWriteBarrier(void);

namespace
{
struct LinkMouseSlot
{
    UPInt Index;
    bool Hover, Active;
    UInt8 Reserved[2];
};

__forceinline LinkMouseSlot *MouseSlots(GFxEditTextCharacter::CSSHolder *css)
{
    return reinterpret_cast<LinkMouseSlot *>(&css->UrlZones + 1);
}

__forceinline UInt32 &ZoneActive(GFxEditTextCharacter::CSSHolder::UrlZone &zone)
{
    return reinterpret_cast<UInt32 *>(&zone.SavedFmt + 1)[0];
}

__forceinline UInt32 &ZoneHover(GFxEditTextCharacter::CSSHolder::UrlZone &zone)
{
    return reinterpret_cast<UInt32 *>(&zone.SavedFmt + 1)[1];
}

#pragma inline_depth(0)
__forceinline bool FindUrlRange(GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> *ranges, UPInt count,
                                const GRange *pair, UPInt &i)
{
    do
    {
        if (ranges->Intersects(*pair))
            return true;
        ++i;
        ++ranges;
    } while (i < count);
    return false;
}

} // namespace
#pragma inline_depth()

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x00924E20
void GASTextFieldProto::SetIMECompositionStringStyle(const GASFnCall &fnArg)
{
    if (fnArg.ThisPtr)
    {
        GPtr<GASTextFieldObject> asTextObjVar;
        if (fnArg.ThisPtr->GetObjectType() == Object_TextField)
        {
            GFxEditTextCharacter *thisVar = static_cast<GFxEditTextCharacter *>(fnArg.ThisPtr);
            asTextObjVar = thisVar->ASTextFieldObj;
        }
        else if (fnArg.ThisPtr->GetObjectType() == Object_TextFieldASObject)
        {
            asTextObjVar = static_cast<GASTextFieldObject *>(fnArg.ThisPtr);
        }
        if (asTextObjVar)
        {
            if (fnArg.NArgs >= 1)
            {
                GASString categoryStrVar(fnArg.Arg(0).ToString(fnArg.Env));
                GFxTextIMEStyle::Category catVar = GFx_StringToIMEStyleCategory(categoryStrVar);
                if (catVar >= GFxTextIMEStyle::SC_MaxNum)
                    return;

                GFxTextIMEStyle *imeStylesVar = asTextObjVar->GetIMECompositionStringStyles();
                GFxTextIMEStyle imeStylesPtrVar;
                if (imeStylesVar)
                    imeStylesPtrVar = *imeStylesVar;
                imeStylesPtrVar.SetElement(catVar, ParseStyle(fnArg, 1, imeStylesPtrVar.GetElement(catVar)));
                asTextObjVar->SetIMECompositionStringStyles(imeStylesPtrVar);
            }
        }
    }
}

// FUNCTION: 0x009270F0 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertBefore
template void GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertBefore(
    const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);

template __declspec(noinline) void GTL::garray_base<
    GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>,
    GTL::garray<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> > >::
    insert(UPInt, const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);

// From src/ThirdParty_Scaleform/0x00927110_FUN_00927110.cpp
// FUNCTION: 0x00927110 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertAfter
template void GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertAfter(
    const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);
