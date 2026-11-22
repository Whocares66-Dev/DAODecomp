#include <string.h>
#include <stdlib.h>
#include <wchar.h>
#include "XMLParser2/IBuilder.h"

namespace ECMemory {
void __cdecl operator_delete(void* p);
}

namespace std {
template<class C> class basic_string {
public:
    int pad0;
    int buf[4];
    unsigned size;
    unsigned cap;
    basic_string(const wchar_t* s)
    {
        cap = 7;
        size = 0;
        *(wchar_t*)buf = 0;
        assign(s, wcslen(s));
    }
    __forceinline basic_string(const wchar_t* s, unsigned n) {
        cap = 7; size = 0; *(wchar_t*)buf = 0; assign(s, n);
    }
    ~basic_string() {
        if (cap >= 8) ECMemory::operator_delete(*(void**)buf);
        cap = 7;
    }
    basic_string& assign(const wchar_t* ptr, unsigned count);
};

template<class T>
class vector {
public:
    T* first;
    T* last;
    T* end;
    T& back();
};
}

namespace std {
class wstring : public basic_string<wchar_t> {
public:
    wstring(wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace String {
int EqualsNoCase(const std::wstring* a, const std::basic_string<wchar_t>& b);
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    void SetName(const std::basic_string<wchar_t>& name);
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    T* ptr;
    int count;
    T* operator->();
};
}

namespace Graphics {
class MaterialStateBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual ~MaterialStateBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
    virtual void ReadAttributes(wchar_t** attrs);
    Multithreading::SynchSafePointer<MaterialBuilderTemp> synch;
    std::vector<std::wstring> lists;
    int pad18[2];
    void* deviceHandle;
    std::wstring s24;
    std::wstring s40;
    std::wstring s5c;
    std::wstring s78;
    std::wstring s94;
    int unkB0;
};
}

// FUNCTION: 0x0050DDE0
void Graphics::MaterialStateBuilderXML2::ReadAttributes(wchar_t** attrs)
{
    if (synch.ptr != 0) {
        std::wstring* a = &lists.back();
        int i = 0;
        if (attrs[0] != 0)
        do {
            if (_wcsicmp(attrs[i], L"Name") == 0 || _wcsicmp(attrs[i], L"ID") == 0) {
                if (String::EqualsNoCase(a, std::basic_string<wchar_t>(L"MaterialState", 13)) == 0) {
                    synch->SetName(std::wstring(attrs[i + 1]));
                }
            } else if (_wcsicmp(attrs[i], L"State") == 0) {
                if (String::EqualsNoCase(a, std::basic_string<wchar_t>(L"DeviceState", 11)) == 0) {
                    s24 = std::wstring(attrs[i + 1]);
                } else if (String::EqualsNoCase(a, std::basic_string<wchar_t>(L"SamplerState", 12)) == 0) {
                    s5c = std::wstring(attrs[i + 1]);
                }
            } else if (_wcsicmp(attrs[i], L"Value") == 0) {
                if (String::EqualsNoCase(a, std::basic_string<wchar_t>(L"DeviceState", 11)) == 0) {
                    s40 = std::wstring(attrs[i + 1]);
                } else if (String::EqualsNoCase(a, std::basic_string<wchar_t>(L"SamplerState")) == 0) {
                    s78 = std::wstring(attrs[i + 1]);
                }
            } else if (_wcsicmp(attrs[i], L"Stage") == 0) {
                if (String::EqualsNoCase(a, std::basic_string<wchar_t>(L"SamplerState")) == 0) {
                    unkB0 = _wtoi(attrs[i + 1]);
                }
            } else if (_wcsicmp(attrs[i], L"SamplerName") == 0) {
                if (String::EqualsNoCase(a, std::basic_string<wchar_t>(L"SamplerState")) == 0) {
                    s94 = std::wstring(attrs[i + 1]);
                }
            }
            i += 2;
        } while (attrs[i] != 0);
    }
}
