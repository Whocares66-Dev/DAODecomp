// The original translation unit of the object 0x0055D280..0x0055D760 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).
#include "PCH/GraphicsPCH.h"
#define NOMINMAX
#include "GraphicsStructures/FontBuilderXML2.h"
#include "XMLParser2/XMLBuilderBase.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/ExpatApi.h"
#include "GraphicsStructures/Font.h"
#include "WideStringStream.h"
#include <string.h>
#include <wchar.h>

template __declspec(noinline) std::wistream &std::wistream::get(wchar_t &);

// FUNCTION: 0x004D29A0 std::basic_istream<wchar_t,std::char_traits<wchar_t>>::get

// From
// src/Rendering/0x0055D280_GraphicsStructures_FontBuilderXML2_ReadAttributes.cpp
// FUNCTION: 0x0055D280
void GraphicsStructures::FontBuilderXML2::ReadAttributes(const wchar_t **attrs)
{
    int i = 0;
    const wchar_t *p = attrs[0];
    while (p != 0)
    {
        if (_wcsicmp(attrs[i], L"Spacing") == 0)
        {
            int v = _wtoi(attrs[i + 1]);
            font->SetLeftOffset(v);
        }
        i += 2;
        p = attrs[i];
    }
}

// From
// src/Rendering/0x0055D2D0_GraphicsStructures_FontBuilderXML2_CharacterData.cpp
// FUNCTION: 0x0055D2D0
void GraphicsStructures::FontBuilderXML2::CharacterData(const wchar_t *text, int count)
{
    if (insideMeta == 1)
        return;
    const unsigned n = characterCount + count;
    if (characterCapacity <= n + 1)
    {
        unsigned int sz = n * 2 + 2;
        if (sz < 0x1000)
            sz = 0x1000;
        wchar_t *dst = new wchar_t[sz];
        wchar_t *src = characterBuffer;
        characterCapacity = sz;
        if (src != 0)
        {
            memcpy(dst, src, characterCount * sizeof(wchar_t));
            ::operator delete(characterBuffer);
        }
        characterBuffer = dst;
    }
    memcpy(characterBuffer + characterCount, text, count * sizeof(wchar_t));
    characterCount += count;
    characterBuffer[characterCount] = 0;
}

// From
// src/Rendering/0x0055D3A0_GraphicsStructures_FontBuilderXML2_TakeResult.cpp
// FUNCTION: 0x0055D3A0
void *GraphicsStructures::FontBuilderXML2::TakeResult()
{
    if (!resultReady)
        return 0;
    void *r = font;
    resultReady = false;
    font = 0;
    return r;
}

// From
// src/Rendering/0x0055D3C0_GraphicsStructures_FontBuilderXML2_FontBuilderXML2.cpp
// FUNCTION: 0x0055D3C0
GraphicsStructures::FontBuilderXML2::~FontBuilderXML2()
{
    ::operator delete(characterBuffer);
}

// From
// src/Rendering/0x0055D450_GraphicsStructures_FontBuilderXML2_FontBuilderXML2.cpp
// FUNCTION: 0x0055D450
GraphicsStructures::FontBuilderXML2::FontBuilderXML2(XMLParser2::IXMLParser *xmlParser, void *sink)
    : font(static_cast<Font *>(sink)), items(0)
{
    resultReady = false;
    characterBuffer = 0;
    characterCount = 0;
    characterCapacity = 0;
    insideMeta = false;
    parser = xmlParser->GetExpatParser();
    XML_ParserReset(parser, 0);
    XML_SetUserData(parser, this);
    XML_SetElementHandler(parser, XMLParser2::XMLBuilderBase::StartElementCallback,
                          XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(parser, XMLParser2::XMLBuilderBase::CharacterDataCallback);
}

// From
// src/Rendering/0x0055D520_GraphicsStructures_FontBuilderXML2_StartElement.cpp
// FUNCTION: 0x0055D520
void GraphicsStructures::FontBuilderXML2::StartElement(const wchar_t *name, const wchar_t **attrs)
{
    if (_wcsicmp(name, L"Meta") == 0)
    {
        insideMeta = true;
    }
    else
    {
        ECBase::ECString tmp(name);
        items.push_back(tmp);
        _wcsicmp(name, L"Font");
        ReadAttributes(attrs);
    }
}

// From
// src/Rendering/0x0055D5E0_GraphicsStructures_FontBuilderXML2_EndElement.cpp
// FUNCTION: 0x0055D5E0
void GraphicsStructures::FontBuilderXML2::EndElement(const wchar_t *name)
{
    if (_wcsicmp(name, L"Meta") == 0)
    {
        insideMeta = false;
        return;
    }
    const ECBase::ECString &element = items.Back();
    if (element.EqualsNoCase(L"Font") == 1)
    {
        wchar_t ch;
        WideStringStream input;
        std::wstringstream &ss = input.stream;
        wchar_t *text = characterBuffer;
        ss.clear();
        ss << text;
        float *start = glyphRects;
        float *value = start;
        for (;;)
        {
            while (!input.AtEnd())
            {
                if (iswdigit(input.Peek()) != 0 || input.Peek() == L'.')
                    break;
                ss.get(ch);
            }
            if (input.AtEnd() == 1)
                break;
            ss >> *value;
            ++value;
        }
        font->SetGlyphRects(start);
    }
    items.pop_back();
    resultReady = true;
}
