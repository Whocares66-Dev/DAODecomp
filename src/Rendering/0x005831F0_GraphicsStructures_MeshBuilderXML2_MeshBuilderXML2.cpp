#include "XMLParser2/IBuilder.h"
// XMLBuilderBase.h embeds an older IBuilder with different callback signatures.
#define IBuilder XMLBuilderBaseCallbackInterface
#include "XMLParser2/XMLBuilderBase.h"
#undef IBuilder
namespace std {
template<class T> struct vector {
    int pad[3];
};
template<> struct vector<void*> {
    int pad[3];
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
template<class T> struct SynchSafePointer {
    int pad[2];
    SynchSafePointer(void* object = 0);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace ECBase {
template<class T> struct ECDynArray : public std::vector<void*> {
    ECDynArray(unsigned int count = 0);
    void DeleteAll(bool deleteElements);
};
}

namespace Gff4 {
struct File {
    int pad[43];
    File(unsigned int platform, unsigned int fileType);
    ~File();
};
}

namespace GraphicsStructures {
class MeshBuilderXML2 : public XMLParser2::XMLBuilderBase {
public:
    MeshBuilderXML2(void* parser, void* device);
    Multithreading::SynchSafePointer<int> unk8;
    void* unk10;
    bool unk14;
    int pad18;
    ECBase::ECDynArray<int> unk1C;
    int pad28;
    bool unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    Gff4::File unk44;
    std::vector<void*> unkF0;
    virtual void * TakeResult(void*outResult);
    virtual ~MeshBuilderXML2();
    virtual void StartElement(void* name, void* attributes);
    virtual void EndElement(unsigned short* name);
    virtual void Characters(void* text, int length);
    void DefineMeshTemplates();
};
}

// FUNCTION: 0x005831F0
GraphicsStructures::MeshBuilderXML2::MeshBuilderXML2(void* parser, void* device)
    : XMLParser2::XMLBuilderBase(parser), unk8(0), unk10(device), unk14(false),
      unk1C(0), unk2C(false), unk30(0), unk34(0), unk38(0), unk3C(0), unk40(0),
      unk44(0x4853454d, 0x312e3056), unkF0(0)
{
    DefineMeshTemplates();
}
