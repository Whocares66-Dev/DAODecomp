namespace std {
template <class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
struct wstring {
    ~wstring();
};
}

namespace ECBase {
template <class T>
struct ECDynArray : public std::vector<T> {
    void DeleteAll(bool deleteElements);
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
};
}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(void* unused);
    char pad0[0xc];
};
}

namespace GraphicsStructures {
class MorphNodeXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    Graphics::IMemoryFootprint footprint;
    char pad1[0x20];
    std::wstring morphName;
    char pad2[0x1b];
    std::vector<void*> list;
    virtual void vf18();
    virtual ~MorphNodeXMLBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    virtual void EndElement(void* unused);
};
}

// FUNCTION: 0x00588410
GraphicsStructures::MorphNodeXMLBuilder::~MorphNodeXMLBuilder()
{
    static_cast<ECBase::ECDynArray<void*>&>(list).DeleteAll(false);
}
