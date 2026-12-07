// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"
#include "gfx/Text/GFxTextStyleParserHandler.h"
#include "gfx/Text/GFxSGMLParser.h"
#include <stdlib.h>
#include <string.h>
#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include <windows.h>
#include "CSSHandler.h"
#include "gfx/Text/GFxCSSValue.h"
#include <ctype.h>
#include "gfx/GFxString.h"

typedef GTL::ghash_node<GFxTextStyleKey, GFxTextStyle *, GFxTextStyleKey::HashFunctor> GFxTextStyleNode;

// FUNCTION: 0x009A8AA0 CSSHandler<wchar_t>::`scalar deleting destructor'

template class CSSHandler<char>;
template class CSSHandler<wchar_t>;

// FUNCTION: 0x009A8AC0 GFxCSSLexer<char>::GetNextToken

// FUNCTION: 0x009A8DB0 GFxCSSLexer<wchar_t>::GetNextToken

// FUNCTION: 0x009A90C0
GFxTextStyleKey::GFxTextStyleKey(GFxTextStyleKey::KeyType type, GFxString name) : Type(type), Value(name)
{
    HashValue = GFxString::BernsteinHashFunction(name.ToCStr(), name.GetSize(), 0x1505) + Type;
}

// FUNCTION: 0x009A9120 std::ghash_set::const_iterator::operator++
template void GFxTextStyleManager::StyleHash::container::const_iterator::operator++();


// FUNCTION: 0x009A9170 CSSHandler<char>::`scalar deleting destructor'

// FUNCTION: 0x009A9190 TextStyleParserHandler<char>::ParseColor

// FUNCTION: 0x009A9220 TextStyleParserHandler<char>::ParseFontFamily

// FUNCTION: 0x009A9330 TextStyleParserHandler<char>::ParseFontSize

// FUNCTION: 0x009A93B0 TextStyleParserHandler<char>::ParseLetterSpacing

// FUNCTION: 0x009A9450 TextStyleParserHandler<char>::ParseMarginLeft

// FUNCTION: 0x009A9500 TextStyleParserHandler<char>::ParseMarginRight

// FUNCTION: 0x009A95B0 TextStyleParserHandler<char>::ParseTextIndent

// FUNCTION: 0x009A9650 TextStyleParserHandler<wchar_t>::ParseColor

// FUNCTION: 0x009A96E0 TextStyleParserHandler<wchar_t>::ParseFontFamily

// FUNCTION: 0x009A97F0 TextStyleParserHandler<wchar_t>::ParseFontSize

// FUNCTION: 0x009A9870 TextStyleParserHandler<wchar_t>::ParseLetterSpacing

// FUNCTION: 0x009A9910 TextStyleParserHandler<wchar_t>::ParseMarginLeft

// FUNCTION: 0x009A99C0 TextStyleParserHandler<wchar_t>::ParseMarginRight

// FUNCTION: 0x009A9A70 TextStyleParserHandler<wchar_t>::ParseTextIndent

// FUNCTION: 0x009A9B10
bool operator==(GFxTextStyleKey a, GFxTextStyleKey b)
{
    return a.Type == b.Type && a.Value == b.Value;
}


// FUNCTION: 0x009A9BA0 std::garray<GFxCSSValue<char> >::resize_impl

// FUNCTION: 0x009A9C50 std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::operator==
template bool GFxTextStyleNode::operator== <GFxTextStyleKey>(const GFxTextStyleKey &) const;

// FUNCTION: 0x009A9CB0 std::ghashset_entry<std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_hashf>::clear
template void GTL::ghashset_entry<GFxTextStyleNode, GFxTextStyleNode::node_hashf>::clear();


// FUNCTION: 0x009A9CE0 std::ghashset_entry<GFxTextStyleKey>::ghashset_entry

// FUNCTION: 0x009A9D20 TextStyleParserHandler<char>::ParseDisplay

// FUNCTION: 0x009A9E10 TextStyleParserHandler<char>::ParseFontStyle

// FUNCTION: 0x009A9EF0 TextStyleParserHandler<char>::ParseFontWeight

// FUNCTION: 0x009A9FD0 TextStyleParserHandler<char>::ParseKerning

// FUNCTION: 0x009AA0B0 TextStyleParserHandler<char>::ParseTextAlign

// FUNCTION: 0x009AA230 TextStyleParserHandler<char>::ParseTextDecoration

// FUNCTION: 0x009AA310 TextStyleParserHandler<wchar_t>::ParseDisplay

// FUNCTION: 0x009AA400 TextStyleParserHandler<wchar_t>::ParseFontStyle

// FUNCTION: 0x009AA4E0 TextStyleParserHandler<wchar_t>::ParseFontWeight

// FUNCTION: 0x009AA5C0 TextStyleParserHandler<wchar_t>::ParseKerning

// FUNCTION: 0x009AA6A0 TextStyleParserHandler<wchar_t>::ParseTextAlign

// FUNCTION: 0x009AA820 TextStyleParserHandler<wchar_t>::ParseTextDecoration

// From src/ThirdParty_Scaleform/0x009AA900_FUN_009AA900.cpp
// FUNCTION: 0x009AA900 std::ghash_set::find_index_core
template SPInt GFxTextStyleManager::StyleHash::container::find_index_core<GFxTextStyleKey>(const GFxTextStyleKey &,
                                                                                           UPInt) const;

// FUNCTION: 0x009AA970 std::ghash_set::clear
template void GFxTextStyleManager::StyleHash::container::clear();

// FUNCTION: 0x009AA9E0 TextStyleParserHandler<char>::OnDeclaration

// FUNCTION: 0x009AAC10 TextStyleParserHandler<wchar_t>::OnDeclaration

// FUNCTION: 0x009AAE40 std::ghash_set::remove_alt
template void GFxTextStyleManager::StyleHash::container::remove_alt<GFxTextStyleKey>(const GFxTextStyleKey &);

// Constructs text and paragraph formatting objects inside GFxTextStyle.
// From src/ThirdParty_Scaleform/0x009AAF10_FUN_009AAF10.cpp
// FUNCTION: 0x009AAF10 GFxTextStyle::GFxTextStyle
GFxTextStyle *EmitGFxTextStyleCtor(void *mem)
{
    return ::new (mem) GFxTextStyle();
}

// FUNCTION: 0x009AAFA0 GFxCSSParser<char>::Parse

// FUNCTION: 0x009AB2F0 GFxCSSParser<wchar_t>::Parse


// FUNCTION: 0x009AB640 std::ghash_set<std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_hashf,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_hashf> >::set_raw_capacity

// FUNCTION: 0x009AB7B0
void GFxTextStyle::Reset()
{
    TextFormat = GFxTextFormat();
    ParagraphFormat = GFxTextParagraphFormat();
}

// FUNCTION: 0x009AB890 TextStyleParserHandler<char>::OnEndRule

// The same code as every other return-this function; the linker keeps one copy.
const GFxTextStyleManager::StyleHash &GFxTextStyleManager::GetStyles() const
{
    return Styles;
}


// From src/ThirdParty_Scaleform/0x009ABA10_FUN_009ABA10.cpp
// FUNCTION: 0x009AB8E0 std::ghash_set::add

// FUNCTION: 0x009ABA10
void GFxTextStyleManager::ClearStyles()
{
    for (StyleHash::iterator it = Styles.begin(); it != Styles.end(); ++it)
    {
        delete it->second;
    }
    Styles.clear();
}


// FUNCTION: 0x009ABAC0 std::ghash_set::add

// FUNCTION: 0x009ABC50
GFxTextStyleManager::~GFxTextStyleManager()
{
    ClearStyles();
}

// Looks up a style by type and string name in the style hash table.
// From src/ThirdParty_Scaleform/0x009ABC60_FUN_009ABC60.cpp
// FUNCTION: 0x009ABC60
const GFxTextStyle *GFxTextStyleManager::GetStyle(GFxTextStyleKey::KeyType type, const GFxString &name) const
{
    GFxTextStyle *const *ppstyle = Styles.get(GFxTextStyleKey(type, name));
    return ppstyle ? *ppstyle : 0;
}

// From src/ThirdParty_Scaleform/0x009ABCF0_FUN_009ABCF0.cpp
// FUNCTION: 0x009ABCF0
const GFxTextStyle *GFxTextStyleManager::GetStyle(GFxTextStyleKey::KeyType type, const char *name, UPInt len) const
{
    if (len == GFC_MAX_UPINT)
        len = strlen(name);
    GFxString key(name, len);
    return GetStyle(type, key);
}

// FUNCTION: 0x009ABD60
const GFxTextStyle *GFxTextStyleManager::GetStyle(GFxTextStyleKey::KeyType type, const wchar_t *name, UPInt len) const
{
    if (len == GFC_MAX_UPINT)
        len = gfc_wcslen(name);
    GFxString key;
    key.AppendString(name, len);
    return GetStyle(type, key);
}

// FUNCTION: 0x009ABDD0
void GFxTextStyleManager::ClearStyle(GFxTextStyleKey::KeyType type, const GFxString &name)
{
    GFxTextStyleKey key(type, name);
    GFxTextStyle **ppstyle = Styles.get(key);
    if (ppstyle)
    {
        delete *ppstyle;
        Styles.remove(key);
    }
}


// FUNCTION: 0x009ABE90
void GFxTextStyleManager::ClearStyle(GFxTextStyleKey::KeyType type, const char *name, UPInt len)
{
    if (len == GFC_MAX_UPINT)
        len = strlen(name);
    GFxString str(name, len);
    ClearStyle(type, str);
}

// FUNCTION: 0x009ABEF0 GFxTextStyleManager::ParseCSSImpl<char>

// FUNCTION: 0x009ABFA0 GFxTextStyleManager::ParseCSSImpl<wchar_t>

// FUNCTION: 0x009AC050
bool GFxTextStyleManager::ParseCSS(const char *buffer, UPInt len)
{
    return ParseCSSImpl(buffer, len);
}

// Parses a wide-character CSS stylesheet buffer via ParseCSSImpl<wchar_t>.
// FUNCTION: 0x009AC060
bool GFxTextStyleManager::ParseCSS(const wchar_t *buffer, UPInt len)
{
    return ParseCSSImpl(buffer, len);
}

// FUNCTION: 0x009AC070 TextStyleParserHandler<char>::OnSelector

// FUNCTION: 0x009AC1B0 TextStyleParserHandler<wchar_t>::OnSelector

