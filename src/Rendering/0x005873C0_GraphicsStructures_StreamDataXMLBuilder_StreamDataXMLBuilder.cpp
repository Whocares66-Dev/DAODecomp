void operator_delete(void* p) throw();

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
    __declspec(nothrow) virtual ~XMLBuilder() {}
    virtual void ReadAttributes(const wchar_t **attributes) = 0;
    virtual void Finish() = 0;
    int unk4;
};

class StreamDataXMLBuilder : public GraphicsStructures::XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
    int pad0[8];
    void* unk2C;
    int pad1[4];
    void* unk40;
    virtual ~StreamDataXMLBuilder();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual void Finish();
    virtual void EndElement(const wchar_t *name);
};
}

// FUNCTION: 0x005873C0
GraphicsStructures::StreamDataXMLBuilder::~StreamDataXMLBuilder()
{
    operator_delete(unk2C);
    operator_delete(unk40);
}






