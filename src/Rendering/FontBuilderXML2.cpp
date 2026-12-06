// The original translation unit of the object 0x0055D280..0x0055D760 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).
#include "PCH/GraphicsPCH.h"
#define NOMINMAX
#include "GraphicsStructures/FontBuilderXML2.h"
#include "XMLParser2/XMLBuilderBase.h"
#include "GraphicsStructures/Font.h"
#include "WideStringStream.h"
#include <vector>
#include <string>

namespace std
{
template __declspec(noinline) wistream &wistream::get(wchar_t &);

} // namespace std

extern "C"
{
    void __cdecl XML_SetUserData(void *parser, void *userData);

    void __cdecl XML_SetElementHandler(void *parser, void *start, void *end);

    void __cdecl XML_SetCharacterDataHandler(void *parser, void *handler);

    bool __cdecl XML_ParserReset(void *parser, void *encodingName);
}
struct ParserFactory
{
    virtual void *Slot0();
    virtual void *Slot1();
    virtual void *Create();
};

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
    int n = characterCount + count;
    if ((unsigned)characterCapacity <= (unsigned)(n + 1))
    {
        unsigned int sz = (unsigned)(n * 2 + 2);
        if (sz < 0x1000)
            sz = 0x1000;
        wchar_t *dst = new wchar_t[sz];
        wchar_t *src = characterBuffer;
        characterCapacity = sz;
        if (src != 0)
        {
            memcpy(dst, src, characterCount * 2);
            ::operator delete(characterBuffer);
        }
        characterBuffer = dst;
    }
    memcpy(characterBuffer + characterCount, text, count * 2);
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
GraphicsStructures::FontBuilderXML2::FontBuilderXML2(void *parserFactory, void *sink)
    : font(static_cast<Font *>(sink)), items(0)
{
    resultReady = false;
    characterBuffer = 0;
    characterCount = 0;
    characterCapacity = 0;
    insideMeta = false;
    parser = ((ParserFactory *)parserFactory)->Create();
    XML_ParserReset(parser, 0);
    XML_SetUserData(parser, this);
    XML_SetElementHandler(parser, (void *)XMLParser2::XMLBuilderBase::StartElementCallback,
                          (void *)XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(parser, (void *)XMLParser2::XMLBuilderBase::CharacterDataCallback);
}

// From
// src/Rendering/0x0055D520_GraphicsStructures_FontBuilderXML2_StartElement.cpp
// FUNCTION: 0x0055D520
void GraphicsStructures::FontBuilderXML2::StartElement(unsigned short *name, unsigned short **attrs)
{
    const wchar_t *wname = reinterpret_cast<const wchar_t *>(name);
    if (_wcsicmp(wname, L"Meta") == 0)
    {
        insideMeta = true;
    }
    else
    {
        ECBase::ECString tmp(wname);
        items.push_back(tmp);
        _wcsicmp(wname, L"Font");
        ReadAttributes((const wchar_t **)attrs);
    }
}

// From
// src/Rendering/0x0055D5E0_GraphicsStructures_FontBuilderXML2_EndElement.cpp
// FUNCTION: 0x0055D5E0
void GraphicsStructures::FontBuilderXML2::EndElement(unsigned short *name)
{
    if (_wcsicmp(reinterpret_cast<const wchar_t *>(name), L"Meta") == 0)
    {
        insideMeta = false;
        return;
    }
    ECBase::ECString *top = &items.Back();
    if (top->EqualsNoCase(L"Font") == 1)
    {
        wchar_t ch;
        WideStringStream input;
        std::wstringstream &ss = input.stream;
        wchar_t *text = characterBuffer;
        ss.clear();
        ss << text;
        float *start = (float *)(pad19 + 3);
        float *value = start;
        for (;;)
        {
            while (!input.AtEnd())
            {
                if (iswdigit(input.Peek()) != 0 || (short)input.Peek() == 0x2e)
                    break;
                ss.get(ch);
            }
            if (input.AtEnd() == 1)
                break;
            ss >> *value;
            value = value + 1;
        }
        font->SetGlyphRects(start);
    }
    items.pop_back();
    resultReady = true;
}
