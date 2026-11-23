#include "../../include/GraphicsStructures/FontBuilderXML2.h"

// The consolidated header owns the legacy container declarations.
#define wstring vc8_wstring
#define vector vc8_vector
#include "std/basic_ios.h"
#include "ECBase/ECString.h"
#undef vector
#undef wstring

namespace std {
template<> wistream& wistream::operator>>(float&);
template<> wistream& wistream::get(wchar_t&);
}



unsigned char __fastcall FUN_004D29D0(std::wistream*);
int __fastcall FUN_004D29C0(std::wistream*);

namespace {
struct FontTextStream {
    __declspec(noinline) FontTextStream() {}
    __declspec(noinline) ~FontTextStream() {}
    std::wstringstream stream;
};
}

struct ElementSink {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* values);
    virtual void SetSpacing(int value);
};



namespace ECMemory {
void operator_delete(void* p) throw();
}

namespace XMLParser2 {
namespace XMLBuilderBase {
void StartElementCallback();
}
}

namespace XMLParser2 {
namespace XMLBuilderBase {
void EndElementCallback();
}
}

namespace XMLParser2 {
namespace XMLBuilderBase {
void CharacterDataCallback();
}
}

void __cdecl XML_SetUserData(void* parser, void* userData);

void __cdecl XML_SetElementHandler(void* parser, void* start, void* end);

void __cdecl XML_SetCharacterDataHandler(void* parser, void* handler);

bool __cdecl XML_ParserReset(void* parser, void* encodingName);

struct ParserFactory {
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Create();
};


// From src/Rendering/0x0055D280_GraphicsStructures_FontBuilderXML2_ReadAttributes.cpp
// FUNCTION: 0x0055D280
void GraphicsStructures::FontBuilderXML2::ReadAttributes(const wchar_t** attrs)
{
    int i = 0;
    const wchar_t* p = attrs[0];
    while (p != 0) {
        if (_wcsicmp(attrs[i], L"Spacing") == 0) {
            int v = _wtoi(attrs[i + 1]);
            ((ElementSink*)unk4)->SetSpacing(v);
        }
        i += 2;
        p = attrs[i];
    }
}

// From src/Rendering/0x0055D2D0_GraphicsStructures_FontBuilderXML2_CharacterData.cpp
// FUNCTION: 0x0055D2D0
void GraphicsStructures::FontBuilderXML2::CharacterData(const wchar_t* text, int count)
{
    if (unk828 == 1)
        return;
    int n = unk820 + count;
    if ((unsigned)unk824 <= (unsigned)(n + 1)) {
        unsigned int sz = (unsigned)(n * 2 + 2);
        if (sz < 0x1000)
            sz = 0x1000;
        wchar_t* dst = new wchar_t[sz];
        wchar_t* src = unk81C;
        unk824 = sz;
        if (src != 0) {
            memcpy(dst, src, unk820 * 2);
            operator_delete(unk81C);
        }
        unk81C = dst;
    }
    memcpy(unk81C + unk820, text, count * 2);
    unk820 += count;
    unk81C[unk820] = 0;
}

// From src/Rendering/0x0055D3A0_GraphicsStructures_FontBuilderXML2_TakeResult.cpp
// FUNCTION: 0x0055D3A0
void* GraphicsStructures::FontBuilderXML2::TakeResult()
{
    if (!unk18)
        return 0;
    void* r = unk4;
    unk18 = false;
    unk4 = 0;
    return r;
}

// From src/Rendering/0x0055D3C0_GraphicsStructures_FontBuilderXML2_FontBuilderXML2.cpp
// FUNCTION: 0x0055D3C0
GraphicsStructures::FontBuilderXML2::~FontBuilderXML2()
{
    ECMemory::operator_delete(unk81C);
}

// From src/Rendering/0x0055D450_GraphicsStructures_FontBuilderXML2_FontBuilderXML2.cpp
// FUNCTION: 0x0055D450
GraphicsStructures::FontBuilderXML2::FontBuilderXML2(void* parserFactory, void* sink)
    : unk4(sink), items(0)
{
    unk18 = false;
    unk81C = 0;
    unk820 = 0;
    unk824 = 0;
    unk828 = false;
    parser = ((ParserFactory*)parserFactory)->Create();
    XML_ParserReset(parser, 0);
    XML_SetUserData(parser, this);
    XML_SetElementHandler(parser, XMLParser2::XMLBuilderBase::StartElementCallback,
                          XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(parser, XMLParser2::XMLBuilderBase::CharacterDataCallback);
}

// From src/Rendering/0x0055D520_GraphicsStructures_FontBuilderXML2_StartElement.cpp
// FUNCTION: 0x0055D520
void GraphicsStructures::FontBuilderXML2::StartElement(const wchar_t* name, const wchar_t** attrs)
{
    if (_wcsicmp(name, L"Meta") == 0) {
        unk828 = true;
    } else {
        std::wstring tmp(name);
        items.push_back(tmp);
        _wcsicmp(name, L"Font");
        ReadAttributes(attrs);
    }
}

// From src/Rendering/0x0055D5E0_GraphicsStructures_FontBuilderXML2_EndElement.cpp
// FUNCTION: 0x0055D5E0
void GraphicsStructures::FontBuilderXML2::EndElement(const wchar_t* name)
{
    if (_wcsicmp(name, L"Meta") == 0) {
        unk828 = false;
        return;
    }
    ECBase::ECString* top = (ECBase::ECString*)items.back();
    if (top->EqualsNoCase(L"Font") == 1) {
        wchar_t ch;
        FontTextStream input;
        std::wstringstream& ss = input.stream;
        wchar_t* text = unk81C;
        ss.clear();
        ss << text;
        float* start = (float*)(pad19 + 3);
        float* value = start;
        for (;;) {
            while (!FUN_004D29D0(&ss)) {
                if (isdigit(FUN_004D29C0(&ss)) != 0 || (short)FUN_004D29C0(&ss) == 0x2e)
                    break;
                ss.get(ch);
            }
            if (FUN_004D29D0(&ss) == 1)
                break;
            ss >> *value;
            value = value + 1;
        }
        ((ElementSink*)unk4)->Slot4((void*)start);
    }
    items.pop_back();
    unk18 = true;
}

#include <sstream>