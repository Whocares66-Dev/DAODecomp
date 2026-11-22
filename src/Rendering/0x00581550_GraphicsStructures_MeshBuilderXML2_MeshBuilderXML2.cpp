// Candidate for 0x00581550 GraphicsStructures::MeshBuilderXML2::~MeshBuilderXML2

// Keep the standalone interface distinct from the version embedded in XMLBuilderBase.h.
#define IBuilder StandaloneIBuilder
#include "XMLParser2/IBuilder.h"  // verified class header (tools/adopt.py)
#undef IBuilder
#include "XMLParser2/XMLBuilderBase.h"  // verified class header (tools/adopt.py)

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

namespace GraphicsStructures {
class MeshBuilderXML2 : public XMLParser2::XMLBuilderBase {
public:
    Multithreading::SynchSafePointer<int> unk8;
    ECBase::ECDynArray<int> unk1C;
    int pad28[7];
    Gff4::FlatFile unk44;
    std::vector<void*> unkF0;
    virtual void * TakeResult(void*outResult);
    virtual ~MeshBuilderXML2();
    virtual void StartElement(void* name, void* attributes);
    virtual void EndElement(unsigned short* name);
    virtual void Characters(void* text, int length);
};
}

// FUNCTION: 0x00581550
GraphicsStructures::MeshBuilderXML2::~MeshBuilderXML2()
{
    unk1C.DeleteAll(false);
}
