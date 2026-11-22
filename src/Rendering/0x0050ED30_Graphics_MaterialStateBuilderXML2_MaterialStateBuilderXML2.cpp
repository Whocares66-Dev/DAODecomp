#include "XMLParser2/XMLBuilderBase.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T>
class vector {
public:
    T* first; T* last; T* end;
    vector(int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    int pad[2];
    SynchSafePointer(void* p);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace XMLParser2 {


class IParserSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void* CreateParser();
};
}

extern "C" {
bool __cdecl XML_ParserReset(void* parser, void* encodingName);
void __cdecl XML_SetUserData(void* parser, void* userData);
void __cdecl XML_SetElementHandler(void* parser, void* start, void* end);
void __cdecl XML_SetCharacterDataHandler(void* parser, void* handler);
}

namespace Graphics {
class MaterialStateBuilderXML2 : public XMLParser2::IBuilder {
public:
    Multithreading::SynchSafePointer<int> synch;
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
    MaterialStateBuilderXML2(void* parser, void* device);
    virtual void ReadAttributes();
    virtual void TakeResult();
    virtual ~MaterialStateBuilderXML2();
    virtual void StartElement(void* name, void* attrs);
    virtual void EndElement(unsigned short* name);
    virtual void Characters(void* text, int count);
};
}

// FUNCTION: 0x0050ED30
Graphics::MaterialStateBuilderXML2::MaterialStateBuilderXML2(void* parser, void* device)
    : synch(0), lists(0), deviceHandle(device), s24(), s40(), s5c(), s78(), s94()
{
    unkB0 = -1;
    XMLParser2::IParserSource* src = (XMLParser2::IParserSource*)parser;
    xmlParser = src->CreateParser();
    unkB8 = 0;
    XML_ParserReset(xmlParser, 0);
    XML_SetUserData(xmlParser, this);
    XML_SetElementHandler(xmlParser, XMLParser2::XMLBuilderBase::StartElementCallback,
                          XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(xmlParser, XMLParser2::XMLBuilderBase::CharacterDataCallback);
}
