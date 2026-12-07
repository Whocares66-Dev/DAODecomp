#pragma once
// GraphicsStructures::SpeedTreeForest: one forest of SpeedTree models, drawn as
// a renderable node (vftable 0x00AF740C, 0x600 bytes, built by BuildTreeForests
// 0x005CBE40 through the constructor 0x00535BB0).
#include "ECBase/ECString.h"
#include <stddef.h>
#include "ECBase/ECDynArray.h"
#include "Graphics/IRenderableNode.h"
#include "Math/AABB.h"
#include "Math/Matrix4x4f.h"
#include "Math/Sphere.h"
#include "Renderer/ICuller.h"
#include "Renderer/LightState.h"

namespace Graphics
{
class Batch;
class MaterialObjectInstance;
class IndexRenderStream;
class VertexRenderStream;
} // namespace Graphics

namespace GraphicsStructures
{
class SpeedTreeInstance;
class SpeedTreeModel;
class VertexElement;

class SpeedTreeForest : public Graphics::IRenderableNode
{
  public:
    // The trees of one model, kept in modelGroups (constructor 0x00534C80).
    class ModelGroup
    {
      public:
        ModelGroup();                                      // 0x00534C80
        SpeedTreeModel *model;                             // +0x0
        ECBase::ECDynArray<SpeedTreeInstance *> instances; // +0x4 (the count constructor 0x0040D610 is folded for
                                                           // 4-byte elements)
        ECBase::ECDynArray<SpeedTreeInstance *> pendingInstances; // +0x14
        ECBase::ECDynArray<SpeedTreeInstance *> thirdList;        // +0x24
        unsigned char anyVisible;                                 // +0x34
        char pad_0035[0x3];                                       // +0x35 to the end, unproven
    };

    SpeedTreeForest(const ECBase::ECString &n, bool plainForest);       // 0x00535BB0
    virtual float *GetWorldMatrix();                                    // override slot 2, not yet matched
    virtual float *GetModelWorldMatrix();                               // override slot 3, not yet matched
    virtual ECBase::ECString *GetName();                                            // override slot 4, 0x00533050
    virtual void Render(Renderer::RenderContext *context);                           // override slot 5, 0x005370D0
    virtual Graphics::MaterialObjectInstance *GetMaterialInstance();                                // override slot 6, 0x00531F10
    virtual int GetKind();                                              // override slot 7, not yet matched
    virtual unsigned char GetWorldBoundingSphere(Math::Sphere *sphere); // override slot 31, 0x0052CFD0
    virtual ~SpeedTreeForest(); // slot 34, scalar deleting destructor 0x00533340,
                                // body 0x00532EF0

    void AddInstance(SpeedTreeInstance *__restrict instance); // 0x005370A0
    void GrowBoundsByInstance(SpeedTreeInstance *instance);   // 0x00532120 (the library names it
                                                              // SpeedTree::GrowBoundsByInstance;
                                                              // AddInstance calls it on this)
    bool Cull(Renderer::ICuller *culler);                     // 0x00536200
    void DeleteAllInstances();                                // 0x00535E60
    void DrawBillboards(Renderer::RenderContext *context, bool perFrame);        // 0x00532A50
    void DrawModelGroup(Renderer::RenderContext *context, ModelGroup *group,
                        int kind);                            // 0x00533140 (ret 0xC; DrawModels 0x00533452 passes
                                                              // this in ecx, the body does not read it)
    void DrawModels(Renderer::RenderContext *context);                           // 0x005333D0
    void FillStaticBillboards(void *vertices, void *indices); // 0x00532C70
    ModelGroup *GetModelGroup(SpeedTreeModel *model);         // 0x00535ED0
    ModelGroup *GetModelGroupAt(unsigned index);              // 0x005320D0
    unsigned int GetModelGroupCount();                        // 0x005320B0
    void RemakeBounds();                                      // 0x005328E0
    bool HasNoInstances();                                    // 0x005328A0
    void SetStaticBillboards(bool enable);                    // 0x00533080
    void BuildBillboards(bool all);                           // 0x00534230
    bool TryDrawStaticBillboards(Renderer::RenderContext *context);              // 0x00533360
    void UpdateCameraMoved();                                 // 0x0052E520
    void UpdateLightProbe();                                  // 0x00531FA0
    void UpdateGroupLods(ModelGroup *group);                  // 0x00536010
    void UpdateLods();                                        // 0x00536390
    void UpdateVisibility();                                  // 0x00536430

    unsigned char isPlainForest;                         // +0x2C
    unsigned char allBillboards;                         // +0x2D
    unsigned char drawDisabled;                          // +0x2E
    char pad_002F[0x1];                                  // +0x2F unproven
    int staticBillboardCount;                            // +0x30
    bool staticBillboardsEnabled;                        // +0x34
    char pad_0035[0x3];                                  // +0x35 unproven
    ECBase::ECDynArray<ModelGroup *> modelGroups;        // +0x38
    unsigned int drawFlags;                              // +0x48
    ECBase::ECString name;                               // +0x4C
    ModelGroup *lastGroup;                               // +0x68
    char pad_006C[0x4];                                  // +0x6C unproven
    Math::Vector4f cameraPos;                            // +0x70
    Math::Matrix4x4f matA;                               // +0x80
    Math::Matrix4x4f matB;                               // +0xC0
    Renderer::ICuller *culler;                           // +0x100
    char pad_0104[0xC];                                  // +0x104 unproven
    Math::Sphere bounds;                                 // +0x110
    Renderer::LightState lightState;                     // +0x140
    unsigned int stamp350;                               // +0x350
    char pad_0354[0xC];                                  // +0x354 unproven
    Math::AABB cameraBounds;                             // +0x360
    Math::AABB cameraBounds_4A0;                         // +0x4A0
    Graphics::VertexRenderStream *billboardVertexStream; // +0x5E0
    Graphics::IndexRenderStream *billboardIndexStream;   // +0x5E4
    Graphics::Batch *sink;                               // +0x5E8
    unsigned int billboardVertexStride;                  // +0x5EC
    Graphics::MaterialObjectInstance *billboardMaterial; // +0x5F0
    VertexElement *billboardVertexDeclaration;           // +0x5F4
    char pad_05F8[0x8];                                  // +0x5F8 to the end, unproven

  private:
    __forceinline void RegisterGroup(ModelGroup *group, SpeedTreeModel *model, ModelGroup *const &entry)
    {
        group->model = model;
        lastGroup = group;
        modelGroups.push_back(entry);
    }
};
typedef char SpeedTreeForest_off_modelGroups[offsetof(SpeedTreeForest, modelGroups) == 0x38 ? 1 : -1];
typedef char SpeedTreeForest_off_drawFlags[offsetof(SpeedTreeForest, drawFlags) == 0x48 ? 1 : -1];
typedef char SpeedTreeForest_off_name[offsetof(SpeedTreeForest, name) == 0x4C ? 1 : -1];
typedef char SpeedTreeForest_off_lastGroup[offsetof(SpeedTreeForest, lastGroup) == 0x68 ? 1 : -1];
typedef char SpeedTreeForest_off_cameraPos[offsetof(SpeedTreeForest, cameraPos) == 0x70 ? 1 : -1];
typedef char SpeedTreeForest_off_matA[offsetof(SpeedTreeForest, matA) == 0x80 ? 1 : -1];
typedef char SpeedTreeForest_off_matB[offsetof(SpeedTreeForest, matB) == 0xC0 ? 1 : -1];
typedef char SpeedTreeForest_off_culler[offsetof(SpeedTreeForest, culler) == 0x100 ? 1 : -1];
typedef char SpeedTreeForest_off_bounds[offsetof(SpeedTreeForest, bounds) == 0x110 ? 1 : -1];
typedef char SpeedTreeForest_off_lightState[offsetof(SpeedTreeForest, lightState) == 0x140 ? 1 : -1];
typedef char SpeedTreeForest_off_stamp350[offsetof(SpeedTreeForest, stamp350) == 0x350 ? 1 : -1];
typedef char SpeedTreeForest_off_cameraBounds[offsetof(SpeedTreeForest, cameraBounds) == 0x360 ? 1 : -1];
typedef char SpeedTreeForest_off_cameraBounds_4A0[offsetof(SpeedTreeForest, cameraBounds_4A0) == 0x4A0 ? 1 : -1];
typedef char
    SpeedTreeForest_off_billboardVertexStream[offsetof(SpeedTreeForest, billboardVertexStream) == 0x5E0 ? 1 : -1];
typedef char SpeedTreeForest_off_billboardMaterial[offsetof(SpeedTreeForest, billboardMaterial) == 0x5F0 ? 1 : -1];
typedef char SpeedTreeForest_size[sizeof(SpeedTreeForest) == 0x600 ? 1 : -1];
} // namespace GraphicsStructures

// Free functions defined in SpeedTreeForest.cpp, declared here once for all users.
void * __stdcall FMODMemoryAllocCallback(unsigned int, unsigned int);

namespace SpeedTree
{
void SetLightDirection(const float *);
} // namespace SpeedTree

namespace SpeedTree
{
void SetAllocator();
} // namespace SpeedTree
