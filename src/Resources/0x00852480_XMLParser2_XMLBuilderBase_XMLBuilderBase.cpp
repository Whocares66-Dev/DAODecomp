// Candidate for 0x00852480 XMLParser2::XMLBuilderBase::XMLBuilderBase.

void __cdecl XML_SetUserData(void* parser, void* userData);
void __cdecl XML_SetElementHandler(void* parser, void* start, void* end);
void __cdecl XML_SetCharacterDataHandler(void* parser, void* handler);
bool __cdecl XML_ParserReset(void* parser, void* encodingName);

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void Characters(const wchar_t* text, int count) = 0;
};

class XMLBuilderBase : public IBuilder {
public:
    XMLBuilderBase(void* parser);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void Characters(const wchar_t* text, int count);
    static void __cdecl StartElementCallback(void* userData, void* name, void* attributes);
    static void __cdecl EndElementCallback(void* userData, void* name);
    static void __cdecl CharacterDataCallback(void* userData, void* a, void* b);
private:
    void* parserData;  // +0x04
};

class XMLParserFactory {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void* vf8();
};
}

// FUNCTION: 0x00852480
XMLParser2::XMLBuilderBase::XMLBuilderBase(void* parser) {
    if (parser != 0) {
        parserData = ((XMLParserFactory*)parser)->vf8();
        XML_ParserReset(parserData, 0);
        XML_SetUserData(parserData, this);
        XML_SetElementHandler(parserData, StartElementCallback, EndElementCallback);
        XML_SetCharacterDataHandler(parserData, CharacterDataCallback);
        return;
    }
    parserData = 0;
}
