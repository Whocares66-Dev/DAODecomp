namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    int unk4[3];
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
class MorphPartXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    std::wstring morphName;
    MorphPartXMLBuilder();
    virtual ~MorphPartXMLBuilder();
    virtual void ReadAttributes(void* attributeMap);
};
}

// FUNCTION: 0x00587DB0
GraphicsStructures::MorphPartXMLBuilder::~MorphPartXMLBuilder()
{
}
