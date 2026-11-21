#include "../../include/GraphicsStructures/MeshBuilderGFF.h"

class Resources { public: static Resources Find(const void*, unsigned int); int Size(); void* Data(); void Release(); ~Resources() { Release(); } void* resource; };

namespace Multithreading { template<class T> class TemporarySynchSafePointer { public: TemporarySynchSafePointer(void*); ~TemporarySynchSafePointer() { Release(); } void Release(); int unk0; int unk4; }; }

namespace Gff4 {
struct StructReader { int a,b,c,d; };
}



namespace Gff4 {
class ImageView { public: void* GetRootStructReader(void*); void* data; unsigned int size; };
}

namespace GraphicsStructures {
class Mesh { public: Mesh(void*, int); char pad[0xac]; };
}

namespace GraphicsStructures {
bool __fastcall ReadMesh(void*, int, Gff4::StructReader, Resources*);
}

extern int DAT_00AF046C;

void* operator new(unsigned int);

// From src/Rendering/0x0057EEB0_GraphicsStructures_MeshBuilderGFF_MeshBuilderGFF.cpp
// FUNCTION: 0x0057EEB0
GraphicsStructures::MeshBuilderGFF::~MeshBuilderGFF()
{
    this->MeshBuilderGFF_data.Release();
}

// From src/Rendering/0x0057F280_GraphicsStructures_MeshBuilderGFF_MeshBuilderGFF.cpp
// FUNCTION: 0x0057F280
GraphicsStructures::MeshBuilderGFF::MeshBuilderGFF(void* owner)
    : MeshBuilderGFF_data(0)
{
    this->unk0C = owner;
}

// From src/Rendering/0x0057F2A0_GraphicsStructures_MeshBuilderGFF_Load.cpp
// FUNCTION: 0x0057F2A0
bool GraphicsStructures::MeshBuilderGFF::Load(const void* resourceName) {
    Resources res = Resources::Find(resourceName, DAT_00AF046C);
    bool result = false;
    if (res.resource) {
        Gff4::ImageView iv;
        unsigned int size = res.Size();
        iv.data = res.Data();
        iv.size = size;
        if (iv.data && iv.size > 0x1c && ((int*)iv.data)[0] == 0x20464647 && ((int*)iv.data)[1] == 0x302e3456) {
            MeshBuilderGFF_data = (const ResourceHandle&)Multithreading::TemporarySynchSafePointer<int>(new Mesh(unk0C, 1));
            Gff4::StructReader reader;
            iv.GetRootStructReader(&reader);
            result = ReadMesh(this, reader.d, reader, &res);
        }
    }
    return result;
}


