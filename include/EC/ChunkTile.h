#pragma once
#include <xmmintrin.h>
#include <math.h>
#include "Graphics/MaterialStateOverride.h"
#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"
#include "FloatRamp.h"
#include <new>
#include "ECBase/ECDynArray.h"
#include "Multithreading/Event.h"
#include "Math/SineFade.h"
#include "Graphics/IBaseObject.h"
#include "EC/ModelPlacement.h"
namespace Graphics
{
class ISceneInstance;
}

namespace EC
{
class CExteriorChunk;
class Job
{
  public:
    virtual void Release(int);
    int unk4[5];
    Job *child;
};
class TileFade
{
  public:
    TileFade();
    ~TileFade() throw();
    float Begin();
    void End();
    unsigned char active;
    char pad[3];
    static int s_activeCount; // the fades running (Begin 0x005CBC20, End 0x005CBC60)
};
union __declspec(align(16)) V4 {
    struct
    {
        float x, y, z, w;
    };
    __m128 m;
};
struct BoundsSphere
{
    union {
        struct
        {
            float x, y, z, w;
        };
        __m128 m;
    };
    BoundsSphere() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
};
class ChunkTile
{
  public:
    ModelPlacement records[2];
    union {
        Graphics::IBaseObject *detail[2];
        unsigned int slots[2];
        struct
        {
            Graphics::IBaseObject *fineDetailModel;
            Graphics::IBaseObject *coarseDetailModel;
        };
    };
    CExteriorChunk *ownerChunk;
    int pad1;
    BoundsSphere boundsSphere;
    float boundsRadius;
    float radiusSq;
    float detailSwitchDistance;
    float blockingDetailDistanceSq;
    float detailSwitchHysteresis;
    float unk2B4;
    int previousDetail;
    int currentDetail;
    TileFade fade;
    Math::SineFade sine;
    float distSq;
    bool unk2E8;
    char pad2E9[3];
    union {
        GraphicsStructures::ConstructLightmapForExistingModelTask *task;
        Job *pendingModelJob;
    };
    Multithreading::Event waitEvent;
    char pad2F4[0xc];
    void SetBounds(const void *, float);
    static void __cdecl ReplaceModelResource(void *, void *);
    void RemoveOtherDetailModels(void *);
    void SetModelOpacity(char *, float, bool);
    void PlaceModel(Graphics::IBaseObject *, void *, bool);
    void SetDetail(int, void *, bool);
    void DropToCoarseDetail(void *);
    void ChooseDetail(void *, void *);
    void Update(float, void *, void *);
    ~ChunkTile();
    void CollectModels(ECBase::ECDynArray<unsigned int> *);
    ChunkTile(EC::CExteriorChunk *);
};
} // namespace EC
