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

class Resources {
public:
    int Size();
    void* Data();
};

namespace GraphicsStructures {
class Morph {
public:
    bool Load(void* pair);
};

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
    bool Load(const void* resourceHandle);
};
}

struct MorphSource {
    void* data;
    int size;
};

// FUNCTION: 0x00589B20
bool GraphicsStructures::MorphBuilderXML::Load(const void* resourceHandle)
{
    if (*(const int*)resourceHandle == 0) {
        return false;
    }
    Resources* r = (Resources*)resourceHandle;
    int size = r->Size();
    MorphSource src;
    src.data = r->Data();
    src.size = size;
    return ((Morph*)this)->Load(&src);
}
