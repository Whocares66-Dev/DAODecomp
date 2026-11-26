#include "EC/ChunkTile.h"
#include "ECBase/ECDynArray.h"

namespace EC {
class CExteriorChunk {
public:
    int pad0[0x300 / 4];
    int detailRefs[64];
    void AddDetailRef(int detail);
};
}

namespace GraphicsStructures { class Object; }

namespace ECBase {
template<class T> void ECDynArray<T>::GetRange(T** begin, T** end);
}

namespace EC {
class ExteriorChunkUpdate {
public:
    char pad0[0x104];
    int* roomPtr;
    char pad1[0x2a8 - 0x108];
    ECBase::ECDynArray<GraphicsStructures::Object*> sceneObjects;
    char pad2[0x340 - 0x2a8 - sizeof(ECBase::ECDynArray<GraphicsStructures::Object*>)];
    ECBase::ECDynArray<ChunkTile*> vectorRange;
    char pad3[0x360 - 0x340 - sizeof(ECBase::ECDynArray<ChunkTile*>)];
    float cutoffFade;
    void Update(float dt, void* layout);
};
}

extern float g_cutoffFade;

// From src/World/0x005CBC70_EC_CExteriorChunk_AddDetailRef.cpp
// FUNCTION: 0x005CBC70
void EC::CExteriorChunk::AddDetailRef(int detail)
{
    if (detail != 1) {
        detailRefs[detail]++;
    }
}

// From src/World/0x005CE410_EC_CExteriorChunk_Update.cpp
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
    vectorRange.GetRange(&begin, &end);
    ChunkTile** it = begin;
    if (it < end) {
        do {
            (*it)->Update(dt, &pos, layout);
            (*it)->CollectModels(objs);
            ++it;
        } while (it < end);
    }
}
