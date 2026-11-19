namespace std {
template<class T> struct vector {
    ~vector();
};
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

void operator_delete(void* p);

namespace XMLParser2 {
class XMLParserBase {
public:
    virtual ~XMLParserBase() {}
};

__declspec(noinline) void __cdecl DestroyXMLParser(XMLParserBase* parser)
{
    if (parser != 0) {
        delete parser;
    }
}

class SimpleXMLBuilderHelper {
public:
    virtual ~SimpleXMLBuilderHelper();
    virtual bool Parse();
    void* unk4;
    int unk8;
    XMLParserBase* unkC;
    __forceinline void* GetUnk4() { return unk4; }
};

class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void Characters(void* text, int count) = 0;
};

class XMLBuilderBase : public IBuilder {
public:
    virtual void StartElement(void* name, void* attributes);
    virtual void EndElement(void* name);
    virtual void Characters(void* text, int length);
};

class SimpleXMLBuilder : public SimpleXMLBuilderHelper, public XMLBuilderBase {
public:
    virtual ~SimpleXMLBuilder();
    virtual bool Parse();
    virtual void StartElement(unsigned short* name, unsigned short** attributes);
    virtual void EndElement(unsigned short* name);
    int pad14;
    std::wstring text;
    std::vector<std::wstring> stack;
};
}

// FUNCTION: 0x008521D0
XMLParser2::SimpleXMLBuilder::~SimpleXMLBuilder()
{
    XMLParser2::DestroyXMLParser(unkC);
    operator_delete(GetUnk4());
}
