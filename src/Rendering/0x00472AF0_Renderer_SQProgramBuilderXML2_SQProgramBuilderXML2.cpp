// Candidate for 0x00472AF0 Renderer::SQProgramBuilderXML2::SQProgramBuilderXML2.

namespace std {
template<class T> struct list {
    int pad[4];

    ~list() throw();
    void push_back(const T& v);
};

struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Core { template<class T> struct ListQueue : std::list<T> { ListQueue(int n); }; }

class ParserSource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void* CreateParser();
};

extern "C" {
int XML_ParserReset(void* parser, void* encodingName);
void XML_SetUserData(void* parser, void* userData);
void XML_SetElementHandler(void* parser, void* start, void* end);
void XML_SetCharacterDataHandler(void* parser, void* handler);
}

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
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

namespace Renderer {
class SQProgramBuilderXML2 : public XMLParser2::IBuilder {
public:
    SQProgramBuilderXML2(void* parser, void* program);
    virtual ~SQProgramBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
private:
    void* xmlParser;              // +0x04
    void* program;                // +0x08
    int unk0C;                    // +0x0c
    int unk10;                    // +0x10
    Core::ListQueue<int> items;         // +0x14
    std::wstring text;            // +0x24
    int unk40;                    // +0x40
};
}

// FUNCTION: 0x00472AF0
Renderer::SQProgramBuilderXML2::SQProgramBuilderXML2(void* parser, void* program)
    : xmlParser(((ParserSource*)parser)->CreateParser()), program(program), items(0), text()
{
    XML_ParserReset(xmlParser, 0);
    XML_SetUserData(xmlParser, this);
    XML_SetElementHandler(xmlParser, (void*)XMLParser2::XMLBuilderBase::StartElementCallback,
                          (void*)XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(xmlParser, (void*)XMLParser2::XMLBuilderBase::CharacterDataCallback);
    unk0C = 0;
    unk10 = 0;
    int zero = 0;
    items.push_back(zero);
    unk40 = 0;
}
