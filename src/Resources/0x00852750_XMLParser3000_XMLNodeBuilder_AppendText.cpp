void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

namespace XMLParser3000 {
class TextBuffer {
public:
    int unk0;
    int unk4;
    unsigned short* unk8;
};

class XMLNodeBuilder {
public:
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
    TextBuffer XMLNodeBuilder_data;
};
}

// FUNCTION: 0x00852750
void XMLParser3000::XMLNodeBuilder::AppendText(void* text, int count)
{
    int len = XMLNodeBuilder_data.unk4 + count;
    if ((unsigned int)XMLNodeBuilder_data.unk0 < (unsigned int)(len + 1)) {
        int cap = len * 2;
        unsigned short* dst = new unsigned short[cap];
        XMLNodeBuilder_data.unk0 = cap;
        if (XMLNodeBuilder_data.unk8 != 0) {
            memcpy(dst, XMLNodeBuilder_data.unk8, XMLNodeBuilder_data.unk4 * 2);
            operator_delete(XMLNodeBuilder_data.unk8);
        }
        XMLNodeBuilder_data.unk8 = dst;
    }
    memcpy(XMLNodeBuilder_data.unk8 + XMLNodeBuilder_data.unk4, text, count * 2);
    XMLNodeBuilder_data.unk4 += count;
    XMLNodeBuilder_data.unk8[XMLNodeBuilder_data.unk4] = 0;
}
