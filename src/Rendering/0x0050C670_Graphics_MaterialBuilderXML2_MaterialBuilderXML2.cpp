// Candidate for 0x0050C670 Graphics::MaterialBuilderXML2::MaterialBuilderXML2

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    ~SynchSafePointer();
    int unk0;
    int unk4;
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace XMLParser2 {
class XMLBuilderBase {
public:
    static void StartElementCallback();
    static void EndElementCallback();
    static void CharacterDataCallback();
};

class IBuilder {
public:
    virtual ~IBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
}

struct ParserFactory {
    virtual void* vf00();
    virtual void* vf04();
    virtual void* CreateParser();
};

void __cdecl XML_SetUserData(void* parser, void* userData);
void __cdecl XML_SetElementHandler(void* parser, void* start, void* end);
void __cdecl XML_SetCharacterDataHandler(void* parser, void* handler);
bool __cdecl XML_ParserReset(void* parser, void* encodingName);

namespace Graphics {
class MaterialBuilderXML2 : public XMLParser2::IBuilder {
public:
    MaterialBuilderXML2(void* parser);
    virtual ~MaterialBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
    virtual void TakeResult();

    Multithreading::SynchSafePointer data4;
    unsigned char unkC;
    std::vector<unsigned int> vec10;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    void* xmlParser;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2A;
    unsigned char unk2B;
    std::vector<unsigned int> vec2c;
};
}

// FUNCTION: 0x0050C670
Graphics::MaterialBuilderXML2::MaterialBuilderXML2(void* parser)
    : data4(0), unkC(0), vec10(0), unk20(0), unk28(0), vec2c(0)
{
    this->xmlParser = reinterpret_cast<ParserFactory*>(parser)->CreateParser();
    XML_ParserReset(this->xmlParser, 0);
    XML_SetUserData(this->xmlParser, this);
    XML_SetElementHandler(this->xmlParser,
        reinterpret_cast<void*>(XMLParser2::XMLBuilderBase::StartElementCallback),
        reinterpret_cast<void*>(XMLParser2::XMLBuilderBase::EndElementCallback));
    XML_SetCharacterDataHandler(this->xmlParser,
        reinterpret_cast<void*>(XMLParser2::XMLBuilderBase::CharacterDataCallback));
}
