#pragma once
#include "XMLParser2/IBuilder.h"
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::~basic_string();
inline XMLParser2::IBuilder::~IBuilder() {}
namespace std {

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
    virtual void StartElement(unsigned short* name, unsigned short** attrs) {
        StartElement(reinterpret_cast<const wchar_t*>(name), (const wchar_t**)attrs);
    }
    void StartElement(const wchar_t* name, const wchar_t** attrs);
    virtual void EndElement(unsigned short* name) {
        EndElement(reinterpret_cast<const wchar_t*>(name));
    }
    void EndElement(const wchar_t* name);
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


