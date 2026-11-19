// Candidate for 0x00852730 XMLParser3000::XMLNodeBuilder::XMLNodeBuilder. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace XMLParser3000 {
class TextBuffer {
public:
    int unk0;
    int unk4;
    int unk8;
    void Release();
};

class XMLNodeBuilder {
public:
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
    TextBuffer XMLNodeBuilder_data;
};
}

// FUNCTION: 0x00852730
XMLParser3000::XMLNodeBuilder::XMLNodeBuilder()
{
    XMLNodeBuilder_data.unk0 = 0;
    XMLNodeBuilder_data.unk4 = 0;
    XMLNodeBuilder_data.unk8 = 0;
}
