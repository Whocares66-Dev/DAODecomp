#ifndef INC_TEXT_GFXSTYLESHEET_H
#define INC_TEXT_GFXSTYLESHEET_H

#include "GFxTextCore.h"

class GFxTextStyleKey
{
  public:
    enum KeyType
    {
        CSS_Tag = 0,
        CSS_Class = 1
    };

    KeyType Type;
    GFxString Value;
    UPInt HashValue;

    GFxTextStyleKey() : Type(CSS_Tag), HashValue(0)
    {
    }
    GFxTextStyleKey(KeyType type, GFxString name); // 0x009A90C0

    struct HashFunctor
    {
        UPInt operator()(const GFxTextStyleKey &key) const
        {
            return key.HashValue;
        }
    };
};

bool operator==(GFxTextStyleKey a, GFxTextStyleKey b); // 0x009A9B10

class GFxTextStyle : public GNewOverrideBase
{
  public:
    GFxTextFormat TextFormat;
    GFxTextParagraphFormat ParagraphFormat;

    // Back to the default formats when a selector is redefined (TextStyleParserHandler<wchar_t>::OnSelector).
    void Reset(); // 0x009AB7B0
};

class GFxTextStyleManager
{
  public:
    typedef GTL::ghash<GFxTextStyleKey, GFxTextStyle *, GFxTextStyleKey::HashFunctor> StyleHash;

    ~GFxTextStyleManager();
    void ClearStyles();
    void ClearStyle(GFxTextStyleKey::KeyType type, const char *name, UPInt len = GFC_MAX_UPINT); // 0x009ABE90
    void ClearStyle(GFxTextStyleKey::KeyType type, const GFxString &name);                       // 0x009ABDD0

    const GFxTextStyle *GetStyle(GFxTextStyleKey::KeyType type, const GFxString &name) const; // 0x009ABC60
    const GFxTextStyle *GetStyle(GFxTextStyleKey::KeyType type, const char *name, UPInt len = GFC_MAX_UPINT) const;
    const GFxTextStyle *GetStyle(GFxTextStyleKey::KeyType type, const wchar_t *name, UPInt len = GFC_MAX_UPINT) const;

    template <typename Char> bool ParseCSSImpl(const Char *buffer, UPInt len);

    bool ParseCSS(const char *buffer, UPInt len);    // 0x009AC050
    bool ParseCSS(const wchar_t *buffer, UPInt len); // 0x009AC060

    const StyleHash &GetStyles() const; // out of line: getStyleNames (0x009ADD70) calls it

    template <class Char> friend class TextStyleParserHandler;

  protected:
    StyleHash Styles;
};

#endif
