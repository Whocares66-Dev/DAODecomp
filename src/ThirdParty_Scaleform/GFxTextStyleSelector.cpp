// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include "gfx/Text/GFxStyleSheet.h"
#include "CSSHandler.h"

typedef GTL::ghash_node<GFxTextStyleKey, GFxTextStyle *, GFxTextStyleKey::HashFunctor> GFxTextStyleNode;

template <>
template <>
SPInt GFxTextStyleManager::StyleHash::container::find_index_core(const GFxTextStyleKey &key, UPInt hashValue) const;
template <>
template <>
void GFxTextStyleManager::StyleHash::container::add(const GFxTextStyleNode::node_ref &key, size_t hashValue);

// Finds or creates the style a selector names (a leading '.' makes it a class selector) and appends it to
// the styles the current rule applies to.
// FUNCTION: 0x009AC070
template <> void TextStyleParserHandler<char>::OnSelector(Token *selector, Styles *styles)
{
    GFxString name;
    GFxTextStyleKey::KeyType type = GFxTextStyleKey::CSS_Tag;
    if (selector->Length > 0 && selector->pData[0] == '.')
    {
        type = GFxTextStyleKey::CSS_Class;
        name.AppendString(selector->pData + 1, selector->Length - 1);
    }
    else
        name.AppendString(selector->pData, selector->Length);
    GFxTextStyleKey key(type, name);
    GFxTextStyle **ppstyle = pManager->Styles.get(key);
    GFxTextStyle *style = ppstyle ? *ppstyle : 0;
    if (!style)
    {
        style = new GFxTextStyle;
        GFxTextStyle *p = style;
        pManager->Styles.add(key, p);
    }
    else
        style->Reset();
    styles->push_back(style);
}

// FUNCTION: 0x009AC1B0
template <> void TextStyleParserHandler<wchar_t>::OnSelector(Token *selector, Styles *styles)
{
    GFxString name;
    GFxTextStyleKey::KeyType type = GFxTextStyleKey::CSS_Tag;
    if (selector->Length > 0 && selector->pData[0] == L'.')
    {
        type = GFxTextStyleKey::CSS_Class;
        name.AppendString(selector->pData + 1, selector->Length - 1);
    }
    else
        name.AppendString(selector->pData, selector->Length);
    GFxTextStyleKey key(type, name);
    GFxTextStyle **ppstyle = pManager->Styles.get(key);
    GFxTextStyle *style = ppstyle ? *ppstyle : 0;
    if (!style)
    {
        style = new GFxTextStyle;
        GFxTextStyle *p = style;
        pManager->Styles.add(key, p);
    }
    else
        style->Reset();
    styles->push_back(style);
}
