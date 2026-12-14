#pragma once
#include "Math/Vector3f.h"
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
class ChunkManager;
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
class ChunkTile
{
  public:
    ModelPlacement records[2];
    union {
        Graphics::IBaseObject *detail[2];
        struct
        {
            Graphics::IBaseObject *fineDetailModel;
            Graphics::IBaseObject *coarseDetailModel;
        };
    };
    CExteriorChunk *ownerChunk;
    Vector3f boundsSphere; // +0x290, 16-byte store in SetBounds at 0x005CBD0F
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
    union {
        GraphicsStructures::ConstructTask *task; // +0x2EC, read by Update at 0x005CD262
        Job *pendingModelJob;
    };
    Multithreading::Event waitEvent;
    void SetBounds(const Math::Vector4f *, float);
    static void __cdecl ReplaceModelResource(Graphics::IBaseObject *, ModelPlacement *);
    void RemoveOtherDetailModels(ChunkManager *);
    void SetModelOpacity(Graphics::IBaseObject *, float, bool);
    void PlaceModel(Graphics::IBaseObject *, ChunkManager *, bool);
    void SetDetail(int, ChunkManager *, bool);
    void DropToCoarseDetail(ChunkManager *);
    void ChooseDetail(const Math::Vector4f *, ChunkManager *);
    void Update(float, const Math::Vector4f *, ChunkManager *);
    ~ChunkTile();
    void CollectModels(ECBase::ECDynArray<Graphics::IBaseObject *> *);
    ChunkTile(EC::CExteriorChunk *);
};
} // namespace EC
