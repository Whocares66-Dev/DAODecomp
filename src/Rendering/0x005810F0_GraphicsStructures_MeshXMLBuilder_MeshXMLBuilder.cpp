#include "ECBase/ECString.h"
#include "GraphicsStructures/XMLBuilder.h"
#include "Gff4/FlatRef.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics { class Model; }

namespace Multithreading {
}

namespace GraphicsStructures {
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
    : XMLBuilder((unk4 = 1, *this)), model(modelPointer), flatRef40(flatRef)
{
}
