#pragma once
namespace std {
struct wstring {
    wstring();
    wstring(const wstring&);
    wstring(const unsigned short*);
    ~wstring();
    int pad[7];
};
template<class T> struct vector {
    vector(unsigned int);
    ~vector();
    bool empty();
    T* back();
    void pop_back();
    void push_back(const T&);
    int pad[3];
};
}
namespace XMLParser2 {
class XMLParserBase { public: virtual ~XMLParserBase() {} };
class XMLParser : public XMLParserBase { public: virtual bool Parse(); };
class SimpleXMLBuilderHelper {
public:
    SimpleXMLBuilderHelper(void*, void*);
    virtual ~SimpleXMLBuilderHelper();
    virtual bool Parse();
    void* unk4;
    int unk8;
    union { XMLParserBase* unkC; XMLParser* parser; int unk0C; };
    __forceinline void* GetUnk4() { return unk4; }
};
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(unsigned short*, unsigned short**) = 0;
    virtual void EndElement(unsigned short*) = 0;
    virtual void Characters(const wchar_t*, int) = 0;
};
class XMLBuilderBase : public IBuilder {
public:
    XMLBuilderBase(void*);
    virtual void Characters(const wchar_t*, int);
    virtual void StartElement(unsigned short*, unsigned short**);
    void EndElement(void*);
    virtual void vf10(int);
    virtual void vf14(int);
    virtual void vf18(int);
};
class SimpleXMLBuilder : private SimpleXMLBuilderHelper, public XMLBuilderBase {
public:
    SimpleXMLBuilder(void*, void*, void*);
    virtual ~SimpleXMLBuilder();
    virtual bool Parse();
    virtual void StartElement(unsigned short*, unsigned short**);
    virtual void EndElement(unsigned short*);
    int pad14;
    std::wstring text;
    std::vector<std::wstring> stack;
};
}


