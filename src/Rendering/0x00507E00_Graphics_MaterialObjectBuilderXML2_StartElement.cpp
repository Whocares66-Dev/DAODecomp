namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};

template<class T>
class vector {
public:
    T* first; T* last; T* end;
    ~vector();
    void push_back(const T& value);
};

template<>
class vector<std::wstring> {
public:
    std::wstring* first; std::wstring* last; std::wstring* end;
    void push_back(const std::wstring& value);
    ~vector();
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(const wchar_t* name, const wchar_t** attrs) = 0;
    virtual void EndElement(const wchar_t* name) = 0;
    virtual void CharacterData(const wchar_t *text, int count) = 0;
};
}

namespace Graphics {
class MaterialObject {
public:
    int pad[0x158 / 4];
    MaterialObject(void* device, int flag);
};

class MaterialObjectBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual void* TakeMaterialObject();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual ~MaterialObjectBuilderXML2();
    virtual void StartElement(const wchar_t* name, const wchar_t** attributes);
    virtual void EndElement(const wchar_t* name);
    virtual void CharacterData(const wchar_t *text, int count);
    void* materialObject;
    std::vector<std::wstring> v08;
    int pad14;
    unsigned char f18;
    unsigned char pad19[3];
    void* device1c;
    unsigned char f20, f21, f22;
    unsigned char pad23;
    unsigned char f24, f25, f26, f27, f28;
    unsigned char pad29, pad2a, pad2b;
    std::wstring s2c;
    std::wstring s48;
    std::wstring s64;
    int pad80[16];
    std::vector<void*> v0c0;
    int padCC[(0xe4 - 0xcc) / 4];
    int fE4;
    void* parserHandle;
    unsigned char fEC;
};
}

// FUNCTION: 0x00507E00
void Graphics::MaterialObjectBuilderXML2::StartElement(const wchar_t* name, const wchar_t** attributes)
{
    if (_wcsicmp(name, L"Meta") == 0) {
        fEC = 1;
        return;
    }
    {
        std::wstring tmp(name);
        v08.push_back(tmp);
    }
    if (_wcsicmp(name, L"MaterialObject") == 0 && f27 == 0) {
        if (materialObject != 0) {
            return;
        }
        materialObject = new MaterialObject(device1c, 1);
    }
    ReadAttributes(attributes);
}
