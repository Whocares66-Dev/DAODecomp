#pragma once
namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(const wchar_t* name, const wchar_t** attrs) = 0;
    virtual void EndElement(const wchar_t* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
}
namespace std {
class wstring {
public:
    wchar_t buf[14];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    void _Tidy();
    void push_back(const T& value);
    void* back();
    void pop_back();
    void* first; void* last; void* end; void* alloc;
};
}
namespace GraphicsStructures {
class FontBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual ~FontBuilderXML2();
    virtual void StartElement(const wchar_t* name, const wchar_t** attrs);
    virtual void EndElement(const wchar_t* name);
    virtual void CharacterData(const wchar_t* text, int count);
    virtual void ReadAttributes(const wchar_t** attrs);
    virtual void* TakeResult();
    FontBuilderXML2(void* parserFactory, void* sink);
    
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


