// Candidate for 0x00581550 GraphicsStructures::MeshBuilderXML2::~MeshBuilderXML2

namespace std {
template<class T> struct vector {
    int pad[3];
};
template<> struct vector<void*> {
    int pad[3];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
template<class T> struct SynchSafePointer {
    int pad[5];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace ECBase {
template<class T> struct ECDynArray : public std::vector<void*> {
    void DeleteAll(bool deleteElements);
};
}

namespace Gff4 {
struct FlatFile {
    int pad[43];
    ~FlatFile();
};
}

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(void* name, void* attributes) {}
    virtual void EndElement(void* name) {}
    virtual void Characters(void* text, int length) {}
};

class XMLBuilderBase : public XMLParser2::IBuilder {
public:
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
};
}

namespace GraphicsStructures {
class MeshBuilderXML2 : public XMLParser2::XMLBuilderBase {
public:
    int pad4;
    Multithreading::SynchSafePointer<int> unk8;
    ECBase::ECDynArray<int> unk1C;
    int pad28[7];
    Gff4::FlatFile unk44;
    std::vector<void*> unkF0;
    virtual void * TakeResult(void*outResult);
    virtual ~MeshBuilderXML2();
    virtual void StartElement(void* name, void* attributes);
    virtual void EndElement(void* name);
    virtual void Characters(void* text, int length);
};
}

// FUNCTION: 0x00581550
GraphicsStructures::MeshBuilderXML2::~MeshBuilderXML2()
{
    unk1C.DeleteAll(false);
}
