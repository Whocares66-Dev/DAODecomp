#include "GraphicsStructures/MeshBuilderGFF.h"
#include "Resources.h"
#include "GraphicsStructures/Mesh.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
namespace GraphicsStructures
{
bool __fastcall ReadMesh(void *, int, Gff4::StructReader, Resources *);
}

inline Resources::~Resources()
{
    Release();
}

extern int DAT_00AF046C;

void *operator new(unsigned int);

// From
// src/Rendering/0x0057EEB0_GraphicsStructures_MeshBuilderGFF_MeshBuilderGFF.cpp
// FUNCTION: 0x0057EEB0
GraphicsStructures::MeshBuilderGFF::~MeshBuilderGFF()
{
}

// From
// src/Rendering/0x0057F280_GraphicsStructures_MeshBuilderGFF_MeshBuilderGFF.cpp
// FUNCTION: 0x0057F280
GraphicsStructures::MeshBuilderGFF::MeshBuilderGFF(void *owner)
{
    this->unk0C = owner;
}

// From src/Rendering/0x0057F2A0_GraphicsStructures_MeshBuilderGFF_Load.cpp
// FUNCTION: 0x0057F2A0
bool GraphicsStructures::MeshBuilderGFF::Load(const void *resourceName)
{
    Resources res = Resources::Find(const_cast<void *>(resourceName), DAT_00AF046C);
    bool result = false;
    if (res.resource)
    {
        unsigned int imageRange[2];
        unsigned int size = res.Size();
        imageRange[0] = (unsigned int)res.Data();
        imageRange[1] = size;
        if (imageRange[0] && imageRange[1] > 0x1c && ((int *)imageRange[0])[0] == 0x20464647 &&
            ((int *)imageRange[0])[1] == 0x302e3456)
        {
            mesh = Multithreading::SynchSafePointer<Mesh>(new Mesh(reinterpret_cast<int>(unk0C)));
            Gff4::StructReader reader;
            reinterpret_cast<Gff4::ImageView *>(imageRange)->GetRootStructReader(&reader);
            result = ReadMesh(this, (int)reader.dataPtr, reader, &res);
        }
    }
    return result;
}
