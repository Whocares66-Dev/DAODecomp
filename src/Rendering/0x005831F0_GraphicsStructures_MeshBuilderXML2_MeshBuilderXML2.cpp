#include "XMLParser2/IBuilder.h"
// XMLBuilderBase.h embeds an older IBuilder with different callback signatures.
#define IBuilder XMLBuilderBaseCallbackInterface
#include "XMLParser2/XMLBuilderBase.h"
#undef IBuilder
#include <vector>
#include "ECBase/ECDynArray.h"
#include "Gff4/FlatFile.h"
#include "Multithreading/SynchSafePointer.h"

// out of line in the exe: the pointer vector's count constructor 0x00519A40
template<> std::vector<void*>::vector(size_type count);

namespace GraphicsStructures {
class MeshBuilderXML2 : public XMLParser2::XMLBuilderBase {
public:
    MeshBuilderXML2(void* parser, void* device);
    Multithreading::SynchSafePointer<int> unk8;
    void* unk10;
    bool unk14;
    int pad18;
    ECBase::ECDynArray<int> unk1C;
    bool unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    Gff4::FlatFile unk44;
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
