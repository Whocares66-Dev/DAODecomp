#pragma once

#include "gfx/GTLTypes.h"
#include "gfx/Text/GFxCSSValue.h"

class GFxTextStyle;
class GFxTextStyleManager;

template <class Char> class CSSHandler
{
  public:
    virtual ~CSSHandler()
    {
    }
    // Callback signatures and slot order from the matched wide CSS parser.
    virtual void OnSelector(GFxCSSValue<Char> *selector, GTL::garray<GFxTextStyle *> *styles) = 0;
    virtual void OnEndRule(GTL::garray<GFxTextStyle *> *styles) = 0;
    virtual void OnDeclaration(GFxCSSValue<Char> *property, GTL::garray<GFxCSSValue<Char> > *values,
                               GTL::garray<GFxTextStyle *> *styles) = 0;

    CSSHandler<Char> *DeletingDestructor(unsigned char flags);
};

// The text style manager's CSS handlers (RTTI .?AV?$TextStyleParserHandler@D@@ and
// @_W@@, vftables 0x00B507E0 / 0x00B507F4): CSSHandler<Char> at +0, then this
// non-polymorphic base at +4.
class GFxTextStyleParserHandlerBase
{
  public:
    GFxTextStyleManager *pManager;
};

template <class Char> class TextStyleParserHandler : public CSSHandler<Char>, public GFxTextStyleParserHandlerBase
{
  public:
    typedef GFxCSSValue<Char> Token;
    typedef GTL::garray<GFxTextStyle *> Styles;
    typedef GTL::garray<GFxCSSValue<Char> > Tokens;

    TextStyleParserHandler(::GFxTextStyleManager *pmanager)
    {
        pManager = pmanager;
    }
    // The scalar deleting destructor folds with CSSHandler<Char>'s (0x009A9170 / 0x009A8AA0).
    virtual ~TextStyleParserHandler()
    {
    }
    virtual void OnSelector(Token *selector, Styles *styles);                    // 0x009AC070 / 0x009AC1B0
    virtual void OnEndRule(Styles *styles);                                      // 0x009AB890
    virtual void OnDeclaration(Token *property, Tokens *values, Styles *styles); // 0x009AA9E0 / 0x009AAC10

    // The per-property parsers OnDeclaration dispatches to, in the order it tests the property names (the
    // library leaves most of them unnamed): color, display, font-family, font-size, font-style, font-weight,
    // kerning, letter-spacing, margin-left, margin-right, text-align, text-decoration, text-indent.
    void FUN_009A9190(Styles &styles, const Tokens &tokens);        // char: color
    void FUN_009A93B0(Styles &styles, const Tokens &tokens);        // char: letter-spacing
    void FUN_009A9450(Styles &styles, const Tokens &tokens);        // char: margin-left
    void FUN_009A9500(Styles &styles, const Tokens &tokens);        // char: margin-right
    void FUN_009A95B0(Styles &styles, const Tokens &tokens);        // char: text-indent
    void FUN_009A9650(Styles &styles, const Tokens &tokens);        // wchar_t: color
    void FUN_009A9870(Styles &styles, const Tokens &tokens);        // wchar_t: letter-spacing
    void FUN_009A9910(Styles &styles, const Tokens &tokens);        // wchar_t: margin-left
    void FUN_009A99C0(Styles &styles, const Tokens &tokens);        // wchar_t: margin-right
    void FUN_009A9A70(Styles &styles, const Tokens &tokens);        // wchar_t: text-indent
    void FUN_009A9D20(Styles &styles, const Tokens &tokens);        // char: display
    void FUN_009A9E10(Styles &styles, const Tokens &tokens);        // char: font-style
    void FUN_009A9FD0(Styles &styles, const Tokens &tokens);        // char: kerning
    void FUN_009AA310(Styles &styles, const Tokens &tokens);        // wchar_t: display
    void FUN_009AA400(Styles &styles, const Tokens &tokens);        // wchar_t: font-style
    void ParseTextAlign(Styles *styles, Tokens *values);            // char 0x009AA0B0
    void ParseTextAlign(Styles &styles, const Tokens &tokens);      // wchar_t 0x009AA6A0
    void ParseTextDecoration(Styles &styles, const Tokens &tokens); // char 0x009AA230, wchar_t 0x009AA820

    // Not matched on the real types yet (defined in their legacy units, bound by address).
    void FUN_009A9220(Styles &styles, const Tokens &tokens); // char: font-family
    void FUN_009A9330(Styles &styles, const Tokens &tokens); // char: font-size
    void FUN_009A9EF0(Styles &styles, const Tokens &tokens); // char: font-weight
    void FUN_009A96E0(Styles &styles, const Tokens &tokens); // wchar_t: font-family
    void FUN_009A97F0(Styles &styles, const Tokens &tokens); // wchar_t: font-size
    void FUN_009AA4E0(Styles &styles, const Tokens &tokens); // wchar_t: font-weight
    void FUN_009AA5C0(Styles &styles, const Tokens &tokens); // wchar_t: kerning
};
