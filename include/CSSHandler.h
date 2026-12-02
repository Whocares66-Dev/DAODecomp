#pragma once

struct Token;
class GFxTextFormat;
template <class T> struct GArrayDataBase;

template <class T> class CSSHandler
{
  public:
    virtual ~CSSHandler()
    {
    }
    // Callback signatures and slot order from the matched wide CSS parser.
    virtual void OnSelector(Token *selector, GArrayDataBase<GFxTextFormat *> *formats) = 0;
    virtual void OnEndRule(GArrayDataBase<GFxTextFormat *> *formats) = 0;
    virtual void OnDeclaration(Token *property, GArrayDataBase<Token> *values,
                               GArrayDataBase<GFxTextFormat *> *formats) = 0;

    CSSHandler<T> *DeletingDestructor(unsigned char flags);
};

class GFxTextStyleManager;

// The text style manager's CSS handlers (RTTI .?AV?$TextStyleParserHandler@D@@ and
// @_W@@, vftables 0x00B507E0 / 0x00B507F4): CSSHandler<Char> at +0, then this
// non-polymorphic base at +4.
class GFxTextStyleParserHandlerBase
{
  public:
    GFxTextStyleManager *pManager;
};

template <class Char> class TextStyleParserHandler : public GFxTextStyleParserHandlerBase, public CSSHandler<Char>
{
  public:
    TextStyleParserHandler(::GFxTextStyleManager *pmanager)
    {
        pManager = pmanager;
    }
    // The scalar deleting destructor folds with CSSHandler<Char>'s (0x009A9170 / 0x009A8AA0).
    virtual ~TextStyleParserHandler()
    {
    }
    virtual void OnSelector(Token *selector, GArrayDataBase<GFxTextFormat *> *formats); // 0x009AC070 / 0x009AC1B0
    virtual void OnEndRule(GArrayDataBase<GFxTextFormat *> *formats);                   // 0x009AB890
    virtual void OnDeclaration(Token *property, GArrayDataBase<Token> *values,
                               GArrayDataBase<GFxTextFormat *> *formats); // 0x009AA9E0 / 0x009AAC10
};
