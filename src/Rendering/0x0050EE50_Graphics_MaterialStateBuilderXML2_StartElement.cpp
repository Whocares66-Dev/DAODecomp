#include <wchar.h>
void operator_delete(void* p);

namespace std {
class wstring {
public:
    int allocPad;
    union { unsigned short buf0; wchar_t* ptr; } storage;
    int pad0[3];
    unsigned int size;
    unsigned int capacity;
    wstring() { capacity = 7; size = 0; storage.buf0 = 0; }
    void assign(const wchar_t* ptr, unsigned int count);
    __forceinline wstring(const wchar_t* p) { capacity = 7; size = 0; storage.buf0 = 0; assign(p, wcslen(p)); }
    ~wstring() { if (capacity >= 8) operator_delete(storage.ptr); }
};
template<class T>
class vector {
public:
    T* first; T* last; T* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const T& value);
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    void* object;
    int pad4;
    SynchSafePointer(void* p);
    void Release();
    void MakeWeak();
    ~SynchSafePointer() { Release(); }
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Graphics {
class ResourceHandle {
public:
    void* ptr;
    int unk4;
    ResourceHandle& operator=(const Multithreading::SynchSafePointer<int>& p);
};

class MaterialState {
public:
    char pad0[0x5c];
    Multithreading::SynchSafePointer<int> weak;
    char pad1[0x9c - 0x64];
    MaterialState(void* device, int flag);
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

namespace Graphics {
class MaterialStateBuilderXML2 : public XMLParser2::IBuilder {
public:
    ResourceHandle synch;
    std::vector<std::wstring> lists;
    int pad18[2];
    void* deviceHandle;
    std::wstring s24;
    std::wstring s40;
    std::wstring s5c;
    std::wstring s78;
    std::wstring s94;
    int unkB0;
    void* xmlParser;
    unsigned char unkB8;
    virtual void ReadAttributes(unsigned short** attrs);
    virtual void TakeResult();
    virtual ~MaterialStateBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
};
}

// FUNCTION: 0x0050EE50
void Graphics::MaterialStateBuilderXML2::StartElement(unsigned short* name, unsigned short** attrs)
{
    if (_wcsicmp((const wchar_t*)name, L"Meta") == 0) {
        unkB8 = 1;
        return;
    }
    Graphics::MaterialState* object = 0;
    lists.push_back(std::wstring((const wchar_t*)name));
    if (_wcsicmp((const wchar_t*)name, L"MaterialState") == 0) {
        if (synch.ptr != 0) {
            return;
        }
        object = new Graphics::MaterialState(deviceHandle, 1);
        synch = Multithreading::SynchSafePointer<int>(object);
        object->weak.MakeWeak();
    }
    ReadAttributes(attrs);
}

