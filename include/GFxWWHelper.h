#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxWWHelper: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxWWHelper
{
    public:
    enum BreakInfoFlags
    {
        CBI_NonStartingChar = 1,
        CBI_NonTerminatingChar = 2
    };
    struct CharBreakInfo
    {
        wchar_t Char;
        UByte Flags;
    };
    static CharBreakInfo CharBreakInfoArray[];

    static bool FindCharWithFlags(UInt wwMode, wchar_t c, UInt charBreakFlags);
    static bool IsAsianChar(UInt wwModeArg, wchar_t cArg)
    {
        if (wwModeArg & GFxTranslator::WWT_NoHangulWrap)
        {
            if ((cArg >= 0x1100) && (cArg <= 0x11FF) ||
            (cArg >= 0x3130) && (cArg <= 0x318F) ||
            (cArg >= 0xAC00) && (cArg <= 0xD7A3))
            return false;
        }

        return
        ((cArg >= 0x1100) && (cArg <= 0x11FF) ||
        (cArg >= 0x3000) && (cArg <= 0xD7AF) ||
        (cArg >= 0xF900) && (cArg <= 0xFAFF) ||
        (cArg >= 0xFF00) && (cArg <= 0xFFDC));
    }
    static bool IsNonStartingChar(UInt wwModeArg, wchar_t cArg)
    {
        return FindCharWithFlags(wwModeArg, cArg, CBI_NonStartingChar);
    }
    static bool IsNonTerminatingChar(UInt wwModeArg, wchar_t cArg)
    {
        return FindCharWithFlags(wwModeArg, cArg, CBI_NonTerminatingChar);
    }
    static bool IsWhiteSpaceChar(wchar_t cArg)
    {
        return cArg == L'\t' || cArg == L'\r' || cArg == L' ' || cArg == 0x3000;
    }
    static bool IsLineFeedChar(wchar_t cArg)
    {
        return cArg == L'\n';
    }
    static bool IsLineBreakOpportunityAt(UInt wwModeArg, const wchar_t* wstrArg, UPInt indexArg)
    {
        if (indexArg == 0)
        return false;

        return
        ((IsWhiteSpaceChar(wstrArg[indexArg]) || IsAsianChar(wwModeArg, wstrArg[indexArg]) ||
        IsAsianChar(wwModeArg, wstrArg[indexArg-1] ) || wstrArg[indexArg-1] == L'-')) &&
        !IsNonStartingChar(wwModeArg, wstrArg[indexArg]) && !IsNonTerminatingChar(wwModeArg, wstrArg[indexArg-1]);
    }
    static UPInt FindNextNonWhiteSpace(const wchar_t* wstrArg, UPInt osArg, UPInt maxPosArg)
    {
        while (IsWhiteSpaceChar(wstrArg[osArg]))
        ++osArg;
        if (wstrArg && IsLineFeedChar(wstrArg[osArg]))
        ++osArg;

        return (osArg <= maxPosArg) ? osArg : GFC_MAX_UPINT;
    }
    static UPInt FindPrevNonWhiteSpace(const wchar_t* wstrArg, UPInt osArg)
    {
        SPInt pVar = (SPInt)osArg;
        while (pVar >= 0 && (IsWhiteSpaceChar(wstrArg[pVar]) || IsLineFeedChar(wstrArg[pVar])))
        --pVar;
        return (pVar < 0) ? GFC_MAX_UPINT : (UPInt)pVar;
    }
    static bool IsVowel(wchar_t cArg)
    {
        cArg = gfc_towlower(cArg);
        if (cArg == 'a' || cArg == 'e' || cArg == 'o' || cArg == 'u' || cArg == 'i')
        return true;
        return false;
    }
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
