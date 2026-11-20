namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
template<class T>
class vector {
public:
    int al;
    T* first;
    T* last;
    T* end;
    vector() { first = 0; last = 0; end = 0; }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
struct FlatRef {
    void* a;
    int volatile b;
    FlatRef(const FlatRef& o) : a(o.a), b(o.b) {}
};
}

namespace GraphicsStructures {
class XMLBuilder {
public:
    virtual ~XMLBuilder();
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void Finish() = 0;
    int field4;
    XMLBuilder() : field4(2) {}
};
}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
    int pad[3];
    XMLNodeBuilder();
};
}

struct StreamList {
    int unk0;
    std::vector<unsigned int> ids;
    StreamList() : unk0(1) {}
};

struct S3 {
    int a, b, c;
};

namespace GraphicsStructures {
class MeshChunkXMLBuilder : public GraphicsStructures::XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
    MeshChunkXMLBuilder(void* meshChunk_, Gff4::FlatRef flatRef_, int a4, int a5, S3 s3_);
    virtual void vf0C();
    virtual void* TakeMeshChunk();
    virtual void AddStream(void* streamBuilder);
    virtual ~MeshChunkXMLBuilder();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void Finish();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attrs);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    void* meshChunk;      // +0x18
    std::wstring name;    // +0x1C
    StreamList streams;   // +0x38
    int unk4C, unk50;
    int a5Field;          // +0x54
    int unk58, unk5C;
    int unk60;
    S3 s3;                // +0x64, +0x68, +0x6C
    int optimizationMode; // +0x70
    bool unk74;
    Gff4::FlatRef flatRef; // +0x78
    int a4Field;          // +0x80
    bool unk84;
};
}

// FUNCTION: 0x005800F0
GraphicsStructures::MeshChunkXMLBuilder::MeshChunkXMLBuilder(void* meshChunk_, Gff4::FlatRef flatRef_, int a4, int a5, S3 s3_)
    : meshChunk(meshChunk_)
    , a5Field(a5)
    , s3(s3_)
    , flatRef(flatRef_)
{
    unk4C = 0;
    unk50 = 0;
    unk58 = 0;
    unk5C = 0;
    optimizationMode = 0;
    unk74 = false;
    a4Field = a4;
    unk84 = false;
}
