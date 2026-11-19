// Candidate for 0x00587E30 GraphicsStructures::MaterialObjectInstancePropertiesBuilder::~MaterialObjectInstancePropertiesBuilder

namespace Graphics {
class MaterialObjectBuilderXML2 {
public:
    virtual ~MaterialObjectBuilderXML2();
    int pad[7];
};
}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
    int pad[7];
};
}

namespace GraphicsStructures {
class MaterialObjectInstancePropertiesBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    virtual ~MaterialObjectInstancePropertiesBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    virtual void EndElement(const wchar_t* name);
    Graphics::MaterialObjectBuilderXML2 builder;
};
}

// FUNCTION: 0x00587E30
GraphicsStructures::MaterialObjectInstancePropertiesBuilder::~MaterialObjectInstancePropertiesBuilder()
{
}
