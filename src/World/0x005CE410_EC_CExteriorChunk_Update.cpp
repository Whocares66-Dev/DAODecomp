// Candidate for 0x005CE410 EC::CExteriorChunk::Update
#include "EC/ChunkTile.h"

#include "ECBase/ECDynArray.h"
namespace GraphicsStructures { class Object; }

namespace EC {
struct TileRange {
    void GetVectorRange(ChunkTile*** begin, ChunkTile*** end);
};

// ChunkTile.h declares the detail-reference methods on the chunk.
// Describe the additional state used by the per-frame update here.
class ExteriorChunkUpdate : public CExteriorChunk {
public:
    char pad0[0x104];
    int* roomPtr;
    char pad1[0x2a8 - 0x108];
    ECBase::ECDynArray<GraphicsStructures::Object*> sceneObjects;
    char pad2[0x340 - 0x2a8 - sizeof(ECBase::ECDynArray<GraphicsStructures::Object*>)];
    TileRange vectorRange;
    char pad3[0x360 - 0x340 - sizeof(TileRange)];
    float cutoffFade;
    void Update(float dt, void* layout);
};
}

extern float g_cutoffFade;

// FUNCTION: 0x005CE410
void EC::ExteriorChunkUpdate::Update(float dt, void* layout)
{
    if (roomPtr != 0 && g_cutoffFade != cutoffFade) {
        cutoffFade = g_cutoffFade;
        roomPtr[3] = -1;
    }
    ECBase::ECDynArray<GraphicsStructures::Object*>* objs = &sceneObjects;
    objs->Clear(false);
    __declspec(align(16)) struct Vec4 { float x, y, z, w; };
    Vec4 pos;
    *(__m128*)&pos = *(__m128*)((char*)layout + 0x550);
    ChunkTile** begin;
    ChunkTile** end;
    vectorRange.GetVectorRange(&begin, &end);
    ChunkTile** it = begin;
    if (it < end) {
        do {
            (*it)->Update(dt, &pos, layout);
            (*it)->CollectModels(objs);
            ++it;
        } while (it < end);
    }
}
