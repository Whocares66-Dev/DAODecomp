#pragma once
#include <xmmintrin.h>
#include <math.h>
#include "Graphics/MaterialStateOverride.h"
#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"
#include "FloatRamp.h"
#include <new>
#include "ECBase/ECDynArray.h"
// out of line in the exe: the model's node list is read through size() and
// written through push_back
template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template <> void std::vector<unsigned int>::push_back(const unsigned int &); // 0x0049D170
#include "Multithreading/Event.h"
#include "Math/SineFade.h"
#include "EC/ModelPlacement.h"
namespace Graphics
{
class ISceneInstance;
}

namespace EC
{
class CExteriorChunk;
class DetailModel
{
  public:
    virtual void vslot0(int flags);
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual bool IsInScene(Graphics::ISceneInstance *scene);
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void SetRoom(void *room);
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual unsigned int GetFlags();
};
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
        DetailModel *detail[2];
        unsigned int slots[2];
        struct
        {
            DetailModel *fineDetailModel;
            DetailModel *coarseDetailModel;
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
    void SetModelOpacity(void *, float, bool);
    void PlaceModel(DetailModel *, void *, bool);
    void SetDetail(int, void *, bool);
    void DropToCoarseDetail(void *);
    void ChooseDetail(void *, void *);
    void Update(float, void *, void *);
    ~ChunkTile();
    void CollectModels(void *);
    ChunkTile(void *);
};
} // namespace EC
