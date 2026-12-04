// The original translation unit of the object 0x0057EEB0..0x0057EEE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/MeshBuilderGFF.h"
#include "Resources.h"
#include "GraphicsStructures/Mesh.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Gff4/ListReader.h"
#include "Gff4/GenericRef.h"
#include "Gff4/Field.h"

namespace GraphicsStructures
{
bool __fastcall ReadMesh(MeshBuilderGFF *, int, Gff4::StructReader, Resources *);

}

inline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF046C;

void *operator new(unsigned int);

// From
// src/Rendering/0x0057EEB0_GraphicsStructures_MeshBuilderGFF_MeshBuilderGFF.cpp
// FUNCTION: 0x0057EEB0
GraphicsStructures::MeshBuilderGFF::~MeshBuilderGFF()
{
}

namespace GraphicsStructures
{

}
