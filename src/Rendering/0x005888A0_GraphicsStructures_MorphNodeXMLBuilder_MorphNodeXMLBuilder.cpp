namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(void* name);
    char pad0[0xc];
};
}

namespace GraphicsStructures {
namespace Morph {
class NodeInfo {
public:
    NodeInfo() {
        f14 = 0.0f;
        f18 = 0.0f;
        f1c = 0.0f;
        i20 = 0;
        i24 = 0;
        i28 = 0;
        b2c = true;
        i30 = 0;
    }
    virtual ~NodeInfo() {}
    volatile float f14;
    volatile float f18;
    float f1c;
    volatile int i20;
    int i24;
    int i28;
    bool b2c;
    int i30;
};
}

class MorphNodeXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    Morph::NodeInfo info;
    std::wstring morphName;
    std::vector<void*> list;
    void* owner;
    bool flag64;
    MorphNodeXMLBuilder(void* owner);
    virtual void vf18();
    virtual ~MorphNodeXMLBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    virtual void EndElement(void* unused);
};
}

// FUNCTION: 0x005888A0
GraphicsStructures::MorphNodeXMLBuilder::MorphNodeXMLBuilder(void* owner)
    : list(0)
{
    this->owner = owner;
    flag64 = false;
}

