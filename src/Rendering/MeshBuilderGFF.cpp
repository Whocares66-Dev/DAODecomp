#include "../../include/GraphicsStructures/MeshBuilderGFF.h"
#include "Resources.h"
#define wstring MeshWString
#include "GraphicsStructures/Mesh.h"
#undef wstring
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
namespace Multithreading {
template <class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer(void* object);
    void Release();
    using ResourceHandle::operator=;
};
}
namespace Multithreading { template<class T> class TemporarySynchSafePointer { public: TemporarySynchSafePointer(void*); ~TemporarySynchSafePointer() { Release(); } void Release(); int unk0; int unk4; }; }

namespace GraphicsStructures {
bool __fastcall ReadMesh(void*, int, Gff4::StructReader, Resources*);
}

inline Resources::~Resources() { Release(); }

extern int DAT_00AF046C;

void* operator new(unsigned int);

// From src/Rendering/0x0057EEB0_GraphicsStructures_MeshBuilderGFF_MeshBuilderGFF.cpp
// FUNCTION: 0x0057EEB0
GraphicsStructures::MeshBuilderGFF::~MeshBuilderGFF()
{
    reinterpret_cast<Multithreading::SynchSafePointer<int>*>(&MeshBuilderGFF_data)->Release();
}

// From src/Rendering/0x0057F280_GraphicsStructures_MeshBuilderGFF_MeshBuilderGFF.cpp
// FUNCTION: 0x0057F280
GraphicsStructures::MeshBuilderGFF::MeshBuilderGFF(void* owner)
{
    typedef Multithreading::SynchSafePointer<int> MeshPointer;
    reinterpret_cast<MeshPointer*>(&MeshBuilderGFF_data)->Multithreading::SynchSafePointer<int>::SynchSafePointer(0);
    this->unk0C = owner;
}

// From src/Rendering/0x0057F2A0_GraphicsStructures_MeshBuilderGFF_Load.cpp
// FUNCTION: 0x0057F2A0
bool GraphicsStructures::MeshBuilderGFF::Load(const void* resourceName) {
    Resources res = Resources::Find(const_cast<void*>(resourceName), DAT_00AF046C);
    bool result = false;
    if (res.resource) {
        unsigned int imageRange[2];
        unsigned int size = res.Size();
        imageRange[0] = (unsigned int)res.Data();
        imageRange[1] = size;
        if (imageRange[0] && imageRange[1] > 0x1c && ((int*)imageRange[0])[0] == 0x20464647 && ((int*)imageRange[0])[1] == 0x302e3456) {
            MeshBuilderGFF_data = (const ResourceHandle&)Multithreading::TemporarySynchSafePointer<int>(new Mesh(reinterpret_cast<int>(unk0C)));
            Gff4::StructReader reader;
            reinterpret_cast<Gff4::ImageView*>(imageRange)->GetRootStructReader(&reader);
            result = ReadMesh(this, (int)reader.dataPtr, reader, &res);
        }
    }
    return result;
}


