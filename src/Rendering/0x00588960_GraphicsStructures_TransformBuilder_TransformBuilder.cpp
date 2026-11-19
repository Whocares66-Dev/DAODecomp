namespace std {
template<class T> struct vector {
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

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
struct Vec4f {
    float x, y, z, w;
    Vec4f() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
};
struct Vec3f {
    float x, y, z;
    Vec3f() : x(0.0f), y(0.0f), z(0.0f) {}
};
class TransformBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    TransformBuilder(bool a, bool b);
    int pad4[3];
    std::vector<float> TransformBuilder_data;
    bool flagA;
    bool flagB;
    char pad22[0x70 - 0x22];
    Vec4f rot;
    Vec3f vec;
    virtual ~TransformBuilder();
    virtual void EndElement(const wchar_t* name);
};
}

// FUNCTION: 0x00588960
GraphicsStructures::TransformBuilder::TransformBuilder(bool a, bool b) : XMLParser3000::XMLNodeBuilder(), TransformBuilder_data(0), flagA(a), flagB(b) {
}
