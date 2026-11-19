namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
    int pad0[3];
};
}

namespace GraphicsStructures {
class MorphBuilderXML : public XMLParser3000::XMLNodeBuilder {
public:
    MorphBuilderXML(void* owner);
    virtual void* TakeMorph();
    virtual ~MorphBuilderXML();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    void* unk10;
    void* owner;
    void* unk18;
};
}

// FUNCTION: 0x00587BD0
GraphicsStructures::MorphBuilderXML::MorphBuilderXML(void* owner)
    : unk10(0), owner(owner), unk18(0)
{
}
