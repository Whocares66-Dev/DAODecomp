namespace std {
class wstring {
public:
    wchar_t buf[14];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    void push_back(const T& value);
    int pad[4];
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
}

namespace GraphicsStructures {
class FontBuilderXML2 : public XMLParser2::IBuilder {
public:
    FontBuilderXML2(void* parserFactory, void* sink);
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
    int unk81C;
    int unk820;
    int unk824;
    bool unk828;
    void* parser;
};
}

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
