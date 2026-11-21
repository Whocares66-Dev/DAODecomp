#include <windows.h>
#include <wchar.h>

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);
int __cdecl isdigit(int c);

namespace ECBase {
class ECString {
public:
    char EqualsNoCase(const wchar_t* s);
};
}

namespace std {
template<class C> struct char_traits;
template<class C> struct allocator;
class ios_base {
public:
    void clear(int state, bool reraise);
    ~ios_base();
    int pad[1];
};

template<class C, class Traits = char_traits<C> >
class basic_ios : public ios_base {
public:
    int pad[9];
    void* buffer;
    __forceinline void clear(int state = 0, bool reraise = false) {
        ios_base::clear(buffer == 0 ? state | 4 : state, reraise);
    }
};
template<class C, class Traits = char_traits<C> >
class basic_istream : public virtual basic_ios<C, Traits> {
public:
    void get(wchar_t* c);
    void operator>>(float& f);
    int pad[1];
};

template<class C, class Traits = char_traits<C> >
class basic_ostream {
public:
    int pad[1];
};

template<class C, class Traits = char_traits<C>, class Alloc = allocator<C> >
class basic_stringstream : public ios_base {
public:
    basic_stringstream();
    char FUN_004D29D0();
    int FUN_004D29C0();
    int pad2[(0x88 - 4) / 4];
};

template<class C, class Traits>
basic_ostream<C, Traits>& operator<<(basic_ostream<C, Traits>& os, const C* text);

class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};

template<class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    void* back();
    void pop_back();
    int pad[4];
};
}

#include "XMLParser2/IBuilder.h"

struct ElementSink {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* values);
};

namespace GraphicsStructures {
class FontBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual void ReadAttributes(const wchar_t** attrs);
    virtual void* TakeResult();
    virtual ~FontBuilderXML2();
    virtual void StartElement(const wchar_t* name, const wchar_t** attrs);
    virtual void EndElement(const wchar_t* name);
    virtual void CharacterData(const wchar_t* text, int count);

    void* unk4;
    std::vector<std::wstring> items;
    bool unk18;
    char pad19[0x81c - 0x19];
    wchar_t* unk81C;
    int unk820;
    int unk824;
    bool unk828;
    void* parser;
};
}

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

