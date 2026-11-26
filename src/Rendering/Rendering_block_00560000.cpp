#include "GraphicsStructures/SpawnVolume.h"  // verified class header (tools/adopt.py)
#include <GraphicsStructures/AgeMapKey.h>
#include "ECBase/ECDynArray.h"
#include <GraphicsStructures/VertexPool.h>
#include <map>
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x130];
    unsigned char flags130;
    unsigned char flags131;
    char pad1[0x1fc - 0x132];
    SpawnVolume* spawnVolume;

    void SampleSpawnVolume(void* outPosition, void* outNormal);
};

}

namespace GraphicsStructures {
    void __stdcall EvaluateAgeMap(Math::PointUA4f& outRgba, float* outScaleX, float* outScaleY,
        ECBase::ECDynArray<AgeMapKey>* ageMap, float t, const Math::PointUA4f& colourMul,
        float mulX, volatile float mulY, float size);
}

extern void __cdecl _invalid_parameter_noinfo();
extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int count);

namespace GraphicsStructures {
class SplatObjectVertexPool : public VertexPool {
public:
    void* AllocateSlot(unsigned int* outId);
private:
    unsigned int unk34;
    int pad1[(0x3C - 0x38) / 4];
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    std::map<unsigned int, unsigned int> unk4C;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned char* unk64;
};
}

namespace ECMemory {
}

namespace GraphicsStructures {
class CrustHookMap {
public:
    struct Guard {
        void* p;
        Guard(void* x) { p = x; }
        ~Guard() { p = 0; }
    };
    struct Iter {
        void* cont;
        void* node;
    };
    struct Hooks {
        int unk0;
        void* head;
        unsigned int size;
        Iter erase(Iter first, Iter last);
    };
    Hooks hooks;
    char pad0[0x14 - sizeof(Hooks)];
    void* followedObject;
    void DetachObject(void* obj);
    void ClearMapOfOwnedVectors();
    void Tidy();
};
}

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    void ClearPhysicsActor();
private:
    int pad0[0x3d0 / 4];
    int unk3D0;
};

}

namespace GraphicsStructures {


// Draw batch: slot 9 (+0x24) is called as the vertex count query.
class DrawBatch {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual int vf24();
};
}

namespace Graphics {

}

static __forceinline int CountOf(GraphicsStructures::DrawBatch* b)
{
    int n = 0;
    if (b) n = b->vf24();
    return n;
}

// From src/Rendering/0x00560010_GraphicsStructures_ObjectNodeEmitterBlueprint_SampleSpawnVolume.cpp
// FUNCTION: 0x00560010
void GraphicsStructures::ObjectNodeEmitterBlueprint::SampleSpawnVolume(void* outPosition, void* outNormal)
{
    unsigned char bVar1 = flags131;
    reinterpret_cast<void (__thiscall *)(SpawnVolume*, void*, void*, bool, bool, bool)>((*reinterpret_cast<void***>(spawnVolume))[2])(spawnVolume, outPosition, outNormal, (flags130 >> 7) != 0, (bVar1 & 1) != 0, ((bVar1 >> 4) & 1) != 0);
}

// From src/Rendering/0x005607C0_GraphicsStructures_EvaluateAgeMap.cpp
// FUNCTION: 0x005607C0
void __stdcall GraphicsStructures::EvaluateAgeMap(Math::PointUA4f& outRgba, float* outScaleX, float* outScaleY,
    ECBase::ECDynArray<AgeMapKey>* ageMap, float t, const Math::PointUA4f& colourMul,
    float mulX, volatile float mulY, float size)
{
    unsigned upperIndex = ageMap->size();
    unsigned count = upperIndex;
    for (unsigned i = 0; i < upperIndex; ++i) {
        AgeMapKey* key = ageMap->GetOrDefault(i);
        if (t < key->percentLifeElapsed) {
            upperIndex = i;
            break;
        }
    }

    if (upperIndex != 0 && upperIndex != count) {
        AgeMapKey* upper = ageMap->GetOrDefault(upperIndex);
        AgeMapKey* lower = ageMap->GetOrDefault(upperIndex - 1);
        float upperWeight = (t - lower->percentLifeElapsed) * upper->inverseGapFromPrevious;
        float lowerWeight = 1.0f - upperWeight;
        float lowerAlpha = lower->color.w;
        float upperAlpha = upper->color.w;
        float lowerBlue = lower->color.z;
        volatile float upperBlue = upper->color.z;
        float lowerGreen = lower->color.y;
        float upperGreen = upper->color.y;
        outRgba.x = upper->color.x * upperWeight + lowerWeight * lower->color.x;
        outRgba.y = upperGreen * upperWeight + lowerGreen * lowerWeight;
        outRgba.z = lowerBlue * lowerWeight + upperBlue * upperWeight;
        outRgba.w = upperAlpha * upperWeight + lowerAlpha * lowerWeight;
        *outScaleX = upper->scaleX * upperWeight + lower->scaleX * lowerWeight;
        *outScaleY = lowerWeight * lower->scaleY + upper->scaleY * upperWeight;
    } else {
        if (upperIndex == count)
            --upperIndex;
        AgeMapKey* key = ageMap->GetOrDefault(upperIndex);
        outRgba = key->color;
        *outScaleX = key->scaleX;
        *outScaleY = key->scaleY;
    }

    outRgba.x = colourMul.x * outRgba.x;
    outRgba.y = colourMul.y * outRgba.y;
    outRgba.z = colourMul.z * outRgba.z;
    outRgba.w = colourMul.w * outRgba.w;
    volatile float& scaleX = *outScaleX;
    *outScaleX = scaleX * mulX;
    *outScaleY = mulY * *outScaleY;
    *outScaleX = size * scaleX;
    *outScaleY = size * *outScaleY;
}

// From src/Rendering/0x00562B40_GraphicsStructures_SplatObjectVertexPool_AllocateSlot.cpp
// FUNCTION: 0x00562B40
void* GraphicsStructures::SplatObjectVertexPool::AllocateSlot(unsigned int* outId)
{
    if (unk3C <= unk40) {
        *outId = 0;
        return 0;
    }
    unsigned int stride = unk34 * unk2C;
    if (unk48 >= unk3C) {
        unsigned int key;
        struct { std::map<unsigned int, unsigned int>::const_iterator iter; bool valid; } it;
        std::map<unsigned int, unsigned int>* map = &unk4C;
        if (!map->empty()) {
            bool valid = true;
            it.iter = map->begin();
            it.valid = valid;
            do {
                bool c = valid;
                const unsigned int* p;
                if (c) {
                    p = &it.iter->first;
                } else p = &unk58;
                key = *p;
                unsigned int* a = &map->operator[](key);
                unsigned int* b = &map->operator[](key);
                *b = *a - unk44;
                if (!c) break;
                it.iter._Inc();
                if (it.iter == map->end()) break;
                valid = it.valid;
            } while (valid);
        }
        memmove(unk64, unk64 + unk44 * stride, unk40 * stride);
        unk44 = 0;
        unk48 = unk40;
    }
    void* base = unk64 + unk48 * stride;
    unsigned int* slot = &unk4C.operator[](unk60);
    *slot = unk48;
    *outId = unk60;
    unk60 = unk60 + 1;
    unk40 = unk40 + 1;
    unk48 = unk48 + 1;
    return base;
}

// From src/Rendering/0x005633C0_GraphicsStructures_CrustHookMap_Tidy.cpp
// FUNCTION: 0x005633C0
void GraphicsStructures::CrustHookMap::Tidy()
{
    {
        Guard g(this);
        if (followedObject != 0)
            DetachObject(followedObject);
        ClearMapOfOwnedVectors();
    }
    void** lastNode = (void**)hooks.head;
    Iter first = { this, *lastNode };
    Iter last = { this, lastNode };
    hooks.erase(first, last);
    ::operator delete(hooks.head);
    hooks.head = 0;
    hooks.size = 0;
}

// From src/Rendering/0x00563500_GraphicsStructures_ObjectNodeCloth_ClearPhysicsActor.cpp
// FUNCTION: 0x00563500
void GraphicsStructures::ObjectNodeCloth::ClearPhysicsActor()
{
    unk3D0 = 0;
}

// From src/Rendering/0x00563790_Graphics_IRenderableNode_GetVertexCount.cpp
// FUNCTION: 0x00563790
int Graphics::IRenderableNode::GetVertexCount()
{
    GraphicsStructures::ObjectNode* node = (GraphicsStructures::ObjectNode*)((char*)this - 0x180);
    return CountOf((GraphicsStructures::DrawBatch*)node->GetDrawBatch());
}
