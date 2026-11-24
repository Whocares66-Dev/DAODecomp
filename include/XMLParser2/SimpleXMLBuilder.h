#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
// out of line in the exe: EndElement 0x00852280 calls empty 0x0051D2C0 and pop_back 0x005077A0, StartElement
// 0x00852370 calls push_back 0x0040AB40
template<> bool std::vector<ECBase::ECString>::empty() const;
template<> void std::vector<ECBase::ECString>::pop_back();
template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString&);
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
    ECBase::ECString text;
    ECBase::ECDynArray<ECBase::ECString> stack;
};
}


