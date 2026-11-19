namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
};
}

namespace GraphicsStructures {
class XMLBuilder {
public:
    XMLBuilder() { unk4 = 4; }
    virtual ~XMLBuilder();
    virtual void ReadAttributes(const wchar_t **attributes) = 0;
    virtual void Finish() = 0;
    int unk4;
};

class StreamDataXMLBuilder : public GraphicsStructures::XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
    StreamDataXMLBuilder();
    virtual ~StreamDataXMLBuilder();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual void Finish();
    virtual void EndElement(const wchar_t* name);
    int pad0[3];
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    char unk50;
    char unk51;
    char unk52;
    char unk53;
    int unk54;
    char unk58;
    char unk59;
    char unk5A;
    char unk5B;
    int unk5C;
    char unk60;
};
}

// FUNCTION: 0x00587290
GraphicsStructures::StreamDataXMLBuilder::StreamDataXMLBuilder()
{
    unk1C = -1;
    unk34 = -1;
    unk18 = 0;
    unk19 = 0;
    unk24 = 0;
    unk2C = 0;
    unk30 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk50 = 0;
    unk54 = 1;
    unk58 = 0;
    unk59 = 0;
    unk5C = 0;
    unk60 = 0;
}
