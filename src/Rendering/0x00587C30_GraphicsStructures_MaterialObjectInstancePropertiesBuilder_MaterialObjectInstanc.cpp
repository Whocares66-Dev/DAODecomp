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
    int pad[7];
};
}

namespace Graphics {
class MaterialObjectBuilderXML2 {
public:
    MaterialObjectBuilderXML2(void* parser, void* materialObject);
    virtual ~MaterialObjectBuilderXML2();
    int pad[7];
};

class MaterialObject {
public:
    MaterialObject(void* resource_context, int most_derived);
    int pad[0x158 / 4];
};
}

void* __cdecl operator_new(unsigned int size);

namespace GraphicsStructures {
class MaterialObjectInstancePropertiesBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    MaterialObjectInstancePropertiesBuilder(void* makeMaterialObject);
    virtual ~MaterialObjectInstancePropertiesBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    virtual void EndElement(const wchar_t* name);
    int builderPad[7];
};
}

// FUNCTION: 0x00587C30
GraphicsStructures::MaterialObjectInstancePropertiesBuilder::MaterialObjectInstancePropertiesBuilder(void* makeMaterialObject)
{
    void* materialObject;
    if (makeMaterialObject == 0) {
        materialObject = 0;
    } else {
        materialObject = new Graphics::MaterialObject(makeMaterialObject, 1);
    }
    pad[3] = (int)materialObject;
    ((Graphics::MaterialObjectBuilderXML2*)builderPad)->Graphics::MaterialObjectBuilderXML2::MaterialObjectBuilderXML2(0, materialObject);
}
