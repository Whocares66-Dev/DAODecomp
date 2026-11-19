// Candidate for 0x0053C5B0 GraphicsStructures::Font::LoadDefinition.

namespace std {
class wstring {
public:
    int ptr;
    unsigned int size;
    unsigned int capacity;
    wchar_t buf[8];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    void append(const wchar_t* s);
};
}

class XMLParserBase {
public:
    virtual ~XMLParserBase();
    virtual void Parse();
};

extern int DAT_00af046c;
namespace XMLParser2 {
void __cdecl DestroyXMLParser(XMLParserBase* parser);
void* __cdecl CreateXMLParser(void* buffer, unsigned int length);
}

class Resources {
public:
    void* resource;
    static Resources Find(std::wstring* name, int flags);
    int Size();
    void* Data();
    ~Resources();
};

namespace GraphicsStructures {

class FontBuilderXML2 {
public:
    FontBuilderXML2(void* parserFactory, void* sink);
    ~FontBuilderXML2();
    int pad[0x830 / 4];
};

class Font {
public:
    void LoadDefinition();
    static std::wstring s_defaultDefinitionName;
};

}

// FUNCTION: 0x0053C5B0
void GraphicsStructures::Font::LoadDefinition()
{
    std::wstring name(s_defaultDefinitionName);
    name.append(L".xml");
    Resources res = Resources::Find(&name, DAT_00af046c);
    if (res.resource != 0) {
        XMLParserBase* parser = (XMLParserBase*)XMLParser2::CreateXMLParser(res.Data(), res.Size());
        FontBuilderXML2 builder(parser, this);
        parser->Parse();
        XMLParser2::DestroyXMLParser(parser);
    }
}
