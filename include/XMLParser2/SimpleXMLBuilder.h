#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/XMLBuilderBase.h"
// out of line in the exe: EndElement 0x00852280 calls empty 0x0051D2C0 and pop_back 0x005077A0, StartElement
// 0x00852370 calls push_back 0x0040AB40
template<> bool std::vector<ECBase::ECString>::empty() const;
template<> void std::vector<ECBase::ECString>::pop_back();
template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString&);
namespace XMLParser2 {
// A view of SimpleXMLBuilderHelper (vftable 0x00B2B6B8, one slot): the real XMLParser2/SimpleXMLBuilderHelper.h
// includes Resources.h, which its users here cannot take yet. 0x10 bytes: the file buffer +4, the resource +8, the
// parser +0xC (CreateXMLParser).
class SimpleXMLBuilderHelper {
public:
    SimpleXMLBuilderHelper(void*, void*);
    virtual ~SimpleXMLBuilderHelper();
    void* unk4;
    int unk8;
    union { IXMLParser* unkC; int unk0C; };
    __forceinline void* GetUnk4() { return unk4; }
};
// Builds over a file or resource: SimpleXMLBuilderHelper at +0 (primary vftable 0x00B2B6E0: destructor, Parse),
// XMLBuilderBase at +0x10 (vftable 0x00B2B6C0), the file name +0x18 and the open-element stack +0x34.
class SimpleXMLBuilder : private SimpleXMLBuilderHelper, public XMLBuilderBase {
public:
    SimpleXMLBuilder(void*, void*, void*);
    virtual ~SimpleXMLBuilder();
    virtual bool Parse();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    ECBase::ECString text;
    ECBase::ECDynArray<ECBase::ECString> stack;
};
}
