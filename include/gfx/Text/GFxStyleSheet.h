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

    struct HashFunctor
    {
        UPInt operator()(const GFxTextStyleKey& key) const { return key.HashValue; }
    };
};

class GFxTextStyle : public GNewOverrideBase
{
public:
    GFxTextFormat TextFormat;
    GFxTextParagraphFormat ParagraphFormat;
};

class GFxTextStyleManager
{
public:
    typedef GTL::ghash<GFxTextStyleKey, GFxTextStyle*, GFxTextStyleKey::HashFunctor> StyleHash;

    ~GFxTextStyleManager();
    void ClearStyles();

    const GFxTextStyle* GetStyle(GFxTextStyleKey::KeyType type, const char* name, UPInt len = GFC_MAX_UPINT) const;
    const GFxTextStyle* GetStyle(GFxTextStyleKey::KeyType type, const wchar_t* name, UPInt len = GFC_MAX_UPINT) const;

protected:
    StyleHash Styles;
};

#endif
