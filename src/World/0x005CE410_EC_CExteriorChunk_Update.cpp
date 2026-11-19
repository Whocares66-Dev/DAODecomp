// Candidate for 0x005CE410 EC::CExteriorChunk::Update
#include <xmmintrin.h>

namespace Core {
class Core {
public:
    void VectorClear(char clear);
    void GetVectorRange(int** outBegin, int** outEnd);
};
}

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

namespace EC {
class ChunkTile {
public:
    void Update(float dt, Vec4* pos, void* layout);
    void CollectModels(void* outVector);
};

class CExteriorChunk {
public:
    char pad0[0x104];
    int* roomPtr;               // +0x104
    char pad1[0x2a8 - 0x108];
    Core::Core sceneObjects;    // +0x2a8
    char pad2[0x340 - 0x2a8 - 1];
    Core::Core vectorRange;     // +0x340
    char pad3[0x360 - 0x340 - 1];
    float cutoffFade;           // +0x360
    void Update(float dt, void* layout);
};
}

extern float g_cutoffFade;

// FUNCTION: 0x005CE410
void EC::CExteriorChunk::Update(float dt, void* layout)
{
    if (roomPtr != 0 && g_cutoffFade != cutoffFade) {
        cutoffFade = g_cutoffFade;
        roomPtr[3] = -1;
    }
    Core::Core* objs = &sceneObjects;
    objs->VectorClear(0);
    Vec4 pos;
    *(__m128*)&pos = *(__m128*)((char*)layout + 0x550);
    int* begin;
    int* end;
    vectorRange.GetVectorRange((int**)&begin, (int**)&end);
    int** it = (int**)begin;
    if (it < (int**)end) {
        do {
            ChunkTile* t = (ChunkTile*)*it;
            t->Update(dt, &pos, layout);
            ((ChunkTile*)*it)->CollectModels(objs);
            it++;
        } while (it < (int**)end);
    }
}
