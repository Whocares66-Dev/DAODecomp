#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring&);
    wstring(const wchar_t*);
    wstring(const unsigned short*);
    wstring(const wchar_t*, int);
    ~wstring();
    int pad[7];
};
}
namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(void*, void*) = 0;
    virtual void EndElement(unsigned short*) = 0;
    virtual void Characters(void*, int) = 0;
};
class XMLBuilderBase : public IBuilder {
public:
    XMLBuilderBase(void* parser);
    virtual void StartElement(void* name, void* attributes);
    virtual void EndElement(unsigned short* name);
    virtual void Characters(void* text, int length);
    virtual void vf10(void* a, void* b);
    virtual void vf14(const std::wstring& name);
    virtual void vf18(void* a);
    static void __cdecl StartElementCallback(void* userData, void* name, void* attributes);
    static void __cdecl EndElementCallback(void* userData, void* name);
    static void __cdecl CharacterDataCallback(void* userData, void* a, void* b);
private:
    void* parserData;
};
}
