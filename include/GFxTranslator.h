#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxTranslator: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"
#include "GFxString.h"

class GFxTranslator : public GFxState
{
    public:
    enum TranslateCaps
    {

        Cap_ReceiveHtml = 0x1,

        Cap_ReturnHtml = 0x2,

        Cap_StripTrailingNewLines = 0x4,

        Cap_CustomWordWrapping = 0x8
    };

    enum WordWrappingTypes
    {
        WWT_Default = 0,
        WWT_Hyphenation = 0x1,
        WWT_Asian = 0x2,
        WWT_Prohibition = 0x4,
        WWT_NoHangulWrap = 0x8,
        WWT_Custom = 0x80
    };
    UInt WWMode;

    GFxTranslator() : GFxState(State_Translator), WWMode(WWT_Default) { }
    explicit GFxTranslator(UInt wwModeArg) : GFxState(State_Translator), WWMode(wwModeArg) { }

    virtual UInt GetCaps() const { return 0; }
    inline bool CanReceiveHtml() const { return (GetCaps() & Cap_ReceiveHtml) != 0; }
    inline bool CanReturnHtml() const { return (GetCaps() & Cap_ReturnHtml) != 0; }
    inline bool NeedStripNewLines() const { return (GetCaps() & Cap_StripTrailingNewLines) != 0; }
    inline bool HandlesCustomWordWrapping() const { return (GetCaps() & Cap_CustomWordWrapping) != 0; }

    virtual bool Translate(GFxWStringBuffer* bufferArg, const wchar_t *keyArg) { GUNUSED2(bufferArg, keyArg); return false; }

    struct LineFormatDesc
    {
        const wchar_t* pParaText;
        UPInt ParaTextLen;
        const Float* pWidths;
        UPInt LineStartPos;
        UPInt NumCharsInLine;
        Float VisibleRectWidth;
        Float CurrentLineWidth;
        Float LineWidthBeforeWordWrap;
        Float DashSymbolWidth;

        UPInt ProposedWordWrapPoint;

        bool UseHyphenation;
    };
    virtual bool OnWordWrapping(LineFormatDesc* pdesc);
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
