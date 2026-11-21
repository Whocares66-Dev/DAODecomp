#include <intrin.h>
namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class T> class allocator {};
template<class T, class A = allocator<T> > class vector {
public:
    A _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector() { _Buy(0); }
    ~vector();
    bool _Buy(unsigned int cap)
    {
        _Myfirst = 0, _Mylast = 0, _Myend = 0;
        if (cap == 0)
            return false;
        return true;
    }
};
}

namespace Graphics { class Model; }

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString() {}
};
}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* target;
    unsigned char weak;
    void CopyFrom(const SynchSafePointer& other);
    SynchSafePointer(const SynchSafePointer& other)
    {
        // The source is distinct from the object being constructed.
        __assume(this != &other);
        CopyFrom(other);
    }
    ~SynchSafePointer();
};
}

namespace Gff4 {
struct FlatRef {
    void* file;
    int offset;
    int tmpl;
};
}

namespace GraphicsStructures {
class XMLBuilder {
public:
    XMLBuilder() { field4 = 1; }
    virtual ~XMLBuilder();
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void Finish() = 0;
    int field4;
};

class MeshXMLBuilder : public XMLBuilder {
public:
    ECBase::ECString name;
    int version;
    Multithreading::SynchSafePointer<Graphics::Model> model;
    std::vector<unsigned int> chunks;
    Gff4::FlatRef flatRef40;

    MeshXMLBuilder(const Multithreading::SynchSafePointer<Graphics::Model>& modelPointer, Gff4::FlatRef flatRef);
    virtual ~MeshXMLBuilder();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void Finish();
    virtual void AddChunk(unsigned int chunkBuilder);
    virtual Multithreading::SynchSafePointer<Graphics::Model> TakeModel();
};
}

// FUNCTION: 0x005810F0
GraphicsStructures::MeshXMLBuilder::MeshXMLBuilder(const Multithreading::SynchSafePointer<Graphics::Model>& modelPointer, Gff4::FlatRef flatRef)
    : model(modelPointer), flatRef40(flatRef)
{
}
