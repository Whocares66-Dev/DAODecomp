#ifndef INC_GFXTEXTSTYLEPARSERHANDLER_H
#define INC_GFXTEXTSTYLEPARSERHANDLER_H

#include "gfx/Text/GFxStyleSheet.h"

// Both CSS token encodings store a kind, the text pointer and its length.
template <class Char> struct GFxCSSValue
{
    int Type;
    const Char *pData;
    UPInt Length;

    // A new token is kind 11 with no text (garray resize 0x009A9BA0).
    GFxCSSValue() : Type(11), pData(0), Length(0)
    {
    }
};

template <class Char> class GFxTextStyleParserHandler
{
  public:
    static void __stdcall FUN_009A9190(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A9190
    static void __stdcall FUN_009A93B0(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A93B0
    static void __stdcall FUN_009A9450(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A9450
    static void __stdcall FUN_009A9500(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A9500
    static void __stdcall FUN_009A95B0(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A95B0
    static void __stdcall FUN_009A9650(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A9650
    static void __stdcall FUN_009A9870(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A9870
    static void __stdcall FUN_009A9910(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A9910
    static void __stdcall FUN_009A99C0(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A99C0
    static void __stdcall FUN_009A9A70(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A9A70
    static void __stdcall FUN_009A9D20(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A9D20
    static void __stdcall FUN_009A9E10(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A9E10
    static void __stdcall FUN_009A9FD0(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009A9FD0
    static void __stdcall ParseTextAlign(GTL::garray<GFxTextStyle *> *styles,
                                         GTL::garray<GFxCSSValue<Char> > *values); // 0x009AA0B0
    static void __stdcall FUN_009AA310(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009AA310
    static void __stdcall FUN_009AA400(GTL::garray<GFxTextStyle *> &styles,
                                       const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009AA400
    static void __stdcall ParseTextAlign(GTL::garray<GFxTextStyle *> &styles,
                                         const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009AA6A0
    // CSS "text-decoration": none or underline (char 0x009AA230, wchar_t 0x009AA820).
    static void __stdcall ParseTextDecoration(GTL::garray<GFxTextStyle *> &styles,
                                              const GTL::garray<GFxCSSValue<Char> > &tokens); // 0x009AA820
};

#endif
