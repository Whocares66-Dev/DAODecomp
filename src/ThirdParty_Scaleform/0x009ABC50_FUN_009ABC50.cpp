// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTLTypes.h"
#include "gfx/GFxString.h"

class GFxTextStyle;

// The CSS style manager: its header (Text/GFxStyleSheet.h) is not in include/, which is built with
// GFC_NO_CSS_SUPPORT. Declared as far as its destructor needs. The key layout {type, name, hash} is the one
// 0x009A90C0 builds (hash = the name's Bernstein hash + type) and 0x009AA900 compares.
class GFxTextStyleKey
{
public:
    int Type;
    GFxString Value;
    UPInt HashValue;

    struct HashFunctor
    {
        UPInt operator()(const GFxTextStyleKey& key) const { return key.HashValue; }
    };
};

class GFxTextStyleManager
{
public:
    typedef GTL::ghash<GFxTextStyleKey, GFxTextStyle*, GFxTextStyleKey::HashFunctor> StyleHash;

    ~GFxTextStyleManager();

    void ClearStyles();

protected:
    StyleHash Styles;
};

// The style hash's clear stays out of line (0x009AA970).
template<> void GFxTextStyleManager::StyleHash::container::clear();

// Deletes the styles, then the style hash.
// FUNCTION: 0x009ABC50
GFxTextStyleManager::~GFxTextStyleManager()
{
    ClearStyles();
}