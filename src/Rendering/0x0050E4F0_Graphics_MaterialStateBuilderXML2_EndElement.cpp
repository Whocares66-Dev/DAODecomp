#include <wchar.h>

namespace ECMemory {
void __cdecl operator_delete(void* p);
}

namespace std {
class wstring {
public:
    int pad0;
    void* ptr;
    int pad1[3];
    int size;
    unsigned capacity;
    wstring(const wchar_t* s);
    ~wstring() {
        if (capacity >= 8) {
            ECMemory::operator_delete(ptr);
        }
        capacity = 7; size = 0; *(wchar_t*)&ptr = 0;
    }
};
template<class T>
class vector {
public:
    T* first; T* last; T* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    T& back();
    void pop_back();
    unsigned char empty();
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    int pad[2];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
}

namespace String {
int __cdecl EqualsNoCase(const std::wstring* a, const std::wstring* b);
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

class Stub {
public:
    void* GetDword_0x0();
    static int ReturnMinusOne();
    void NoOp();
};

namespace Graphics {
class MaterialState {
public:
    void AddDeviceState(void* name, void* value);
    void AddSamplerState(int a, void* b, void* c, void* d);
};

class MaterialStateBuilderXML2 : public XMLParser2::IBuilder {
public:
    Multithreading::SynchSafePointer<int> synch;
    std::vector<std::wstring> lists;
    int pad18;
    unsigned char flag1C;
    unsigned char pad1D[3];
    void* deviceHandle;
    std::wstring s24;
    std::wstring s40;
    std::wstring s5c;
    std::wstring s78;
    std::wstring s94;
    int unkB0;
    void* xmlParser;
    unsigned char unkB8;
    virtual void ReadAttributes();
    virtual void TakeResult();
    virtual ~MaterialStateBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
};
}

// FUNCTION: 0x0050E4F0
void Graphics::MaterialStateBuilderXML2::EndElement(unsigned short* name)
{
    if (_wcsicmp((const wchar_t*)name, L"Meta") == 0) {
        unkB8 = 0;
    }
    else if (synch.pad[0] == 0) {
        lists.pop_back();
    }
    else {
        std::wstring* top = &lists.back();
        bool bDev = String::EqualsNoCase(top, &std::wstring(L"DeviceState")) == 0;
        if (bDev) {
            ((MaterialState*)((Stub*)&synch)->GetDword_0x0())->AddDeviceState(&s24, &s40);
        }
        bool bSam = String::EqualsNoCase(top, &std::wstring(L"SamplerState")) == 0;
        if (bSam) {
            ((MaterialState*)((Stub*)&synch)->GetDword_0x0())->AddSamplerState(unkB0, &s5c, &s78, &s94);
            unkB0 = Stub::ReturnMinusOne();
            ((ECBase::ECString*)&s94)->Assign(L"");
        }
        lists.pop_back();
        if (lists.empty() == 1) {
            ((Stub*)((Stub*)&synch)->GetDword_0x0())->NoOp();
            flag1C = 1;
        }
    }
}
