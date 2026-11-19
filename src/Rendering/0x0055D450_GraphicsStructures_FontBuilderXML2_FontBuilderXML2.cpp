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
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
namespace XMLBuilderBase {
void StartElementCallback();
void EndElementCallback();
void CharacterDataCallback();
}
}

void __cdecl XML_SetUserData(void* parser, void* userData);
void __cdecl XML_SetElementHandler(void* parser, void* start, void* end);
void __cdecl XML_SetCharacterDataHandler(void* parser, void* handler);
bool __cdecl XML_ParserReset(void* parser, void* encodingName);

struct ParserFactory {
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Create();
};

namespace GraphicsStructures {
class FontBuilderXML2 : public XMLParser2::IBuilder {
public:
    FontBuilderXML2(void* parserFactory, void* sink);
    virtual void ReadAttributes(const wchar_t** attrs);
    virtual void* TakeResult();
    virtual ~FontBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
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

// FUNCTION: 0x0055D450
GraphicsStructures::FontBuilderXML2::FontBuilderXML2(void* parserFactory, void* sink)
    : unk4(sink), items(0)
{
    unk18 = false;
    unk81C = 0;
    unk820 = 0;
    unk824 = 0;
    unk828 = false;
    parser = ((ParserFactory*)parserFactory)->Create();
    XML_ParserReset(parser, 0);
    XML_SetUserData(parser, this);
    XML_SetElementHandler(parser, XMLParser2::XMLBuilderBase::StartElementCallback,
                          XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(parser, XMLParser2::XMLBuilderBase::CharacterDataCallback);
}
