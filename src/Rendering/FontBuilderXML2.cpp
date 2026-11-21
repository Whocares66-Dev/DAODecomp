#include "../../include/GraphicsStructures/FontBuilderXML2.h"

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

int __cdecl _wtoi(const wchar_t* s);

struct ElementSink {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* values);
    virtual void SetSpacing(int value);
};

void __cdecl operator_delete(void* p);

void* __cdecl memcpy(void* dst, const void* src, size_t count);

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

int __cdecl isdigit(int c);

namespace ECBase {
class ECString {
public:
    char EqualsNoCase(const wchar_t* s);
};
}

namespace std {
// VC8 <string>: error C2953: 'std::vector' : class template has already been defined. Keep the matched layout.
template<class C> struct char_traits;
}

namespace std {
template<class C> struct allocator;
}

namespace std {
class ios_base {
public:
    void clear(int state, bool reraise);
    ~ios_base();
    int pad[1];
};
}

namespace std {
template<class C, class Traits = char_traits<C> >
class basic_ios : public ios_base {
public:
    int pad[9];
    void* buffer;
    __forceinline void clear(int state = 0, bool reraise = false) {
        ios_base::clear(buffer == 0 ? state | 4 : state, reraise);
    }
};
}

namespace std {
template<class C, class Traits = char_traits<C> >
class basic_istream : public virtual basic_ios<C, Traits> {
public:
    void get(wchar_t* c);
    void operator>>(float& f);
    int pad[1];
};
}

namespace std {
template<class C, class Traits = char_traits<C> >
class basic_ostream {
public:
    int pad[1];
};
}

namespace std {
template<class C, class Traits = char_traits<C>, class Alloc = allocator<C> >
class basic_stringstream : public ios_base {
public:
    basic_stringstream();
    char FUN_004D29D0();
    int FUN_004D29C0();
    int pad2[(0x88 - 4) / 4];
};
}

namespace std {
template<class C, class Traits>
basic_ostream<C, Traits>& operator<<(basic_ostream<C, Traits>& os, const C* text);
}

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
        std::basic_stringstream<wchar_t> ss;
        wchar_t* text = unk81C;
        ((std::basic_istream<wchar_t>*)&ss)->clear();
        std::operator<<(*(std::basic_ostream<wchar_t>*)((char*)&ss + 8), text);
        float* start = (float*)(pad19 + 3);
        float* value = start;
        for (;;) {
            while (!ss.FUN_004D29D0()) {
                if (isdigit(ss.FUN_004D29C0()) != 0 || (short)ss.FUN_004D29C0() == 0x2e)
                    break;
                ((std::basic_istream<wchar_t>*)&ss)->get(&ch);
            }
            if (ss.FUN_004D29D0() == 1)
                break;
            ((std::basic_istream<wchar_t>*)&ss)->operator>>(*value);
            value = value + 1;
        }
        ((ElementSink*)unk4)->Slot4((void*)start);
    }
    items.pop_back();
    unk18 = true;
}

