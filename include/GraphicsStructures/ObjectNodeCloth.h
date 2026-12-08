#pragma once
namespace Graphics
{
class MemoryFootprintTally;
}
namespace Graphics
{
class IRenderableNode;
}
// Drafted by tools/gen_headers.py for GraphicsStructures::ObjectNodeCloth:
// verify and fix; every line is from what matched files prove. sizeof 0x5C0
// (structs.csv / matched files), 0 virtual slots own, 7 overrides.
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ClothWind.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/LightState.h"
#include "Math/Sphere.h"
#include <stddef.h>
#include <utility>
namespace Math { class Matrix4x4f; }
namespace Physics
{
struct MeshFootprint;
}
namespace D3DDriver
{
class D3DVertexStream;
}
namespace GraphicsStructures
{
class MeshChunk;
class VertexElement;
} // namespace GraphicsStructures
namespace Physics
{
class PhysicsCloth;
}

namespace GraphicsStructures
{
class ObjectNodeCloth : public GraphicsStructures::ObjectNode, public Graphics::IRenderableNode
{
  public:
    virtual ~ObjectNodeCloth();                // 0x00564810 (deleting destructor 0x00564A90)
    virtual ECBase::ECString *GetName();                   // override slot 10, 0x005B0F00
    virtual Graphics::IRenderableNode *vf2C(); // override slot 11, 0x0055B420
    virtual int GetKind();                     // override slot 13, 0x00564940
    virtual void UpdateWorldTransform(Math::Matrix4x4f *, Math::Matrix4x4f *,
                                      Math::Matrix4x4f *);     // override slot 17, 0x005637B0
    virtual void CreatePhysicsActors(Physics::PhysicsObject *);      // override slot 21, 0x00565740
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *); // override slot 28, 0x00563F80
    // virtual ~ObjectNodeCloth();  // override slot 0 of the table at +4,
    // 0x00564900 (not declared: secondary table)
    virtual void ClearPhysicsActor(); // 0x00563500
    virtual void Update();            // 0x00563950
    // virtual ~ObjectNodeCloth();  // override slot 0 of the table at +8,
    // 0x00564910 (not declared: secondary table) virtual ~ObjectNodeCloth();  //
    // override slot 0 of the table at +12, 0x00564930 (not declared: secondary
    // table)
    virtual int GetPrimitiveCount(); // 0x00559FA0
    virtual int GetVertexCount();    // 0x00563790
    // 0x00564980: renderable slots 2 and 3 share the
    // Math::Matrix4x4f::GetIdentity thunk.
    virtual Math::Matrix4x4f *GetWorldMatrix();
    virtual Math::Matrix4x4f *GetModelWorldMatrix();
    virtual void Render(Renderer::RenderContext *context);              // 0x00564700
    virtual Graphics::MaterialObjectInstance *GetMaterialInstance();             // 0x0055B440
    virtual Graphics::IBaseObject *GetOwnerObject(); // 0x00541610
    virtual bool IsMultiPass();                           // 0x004137C0
    // 0x00563510 is indexed as UpdateDrawIndexCount; it overrides IRenderableNode
    // slot 16.
    virtual void UpdateBonePalette();
    virtual void RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass, unsigned int index);                      // 0x00564760
    virtual bool SetTextureParameter(ECBase::ECString *name, ECBase::ECString *texture); // 0x005B2260
    virtual bool RemoveTextureParameter(ECBase::ECString *name);             // 0x005B0CB0
    virtual Renderer::LightState *GetLightState();               // 0x0050FC90
    virtual int GetRoomId();                                     // 0x00564950
    virtual Graphics::IRenderable *GetOwnerRenderable();         // 0x0053D9A0
    // virtual ~ObjectNodeCloth();  // override slot 34 of the table at +384,
    // 0x00564920 (not declared: secondary table)
    struct VertexRange
    {
        unsigned int first;
        unsigned int second;
        bool operator<(const VertexRange &other) const
        {
            return first < other.first;
        }
    };
    bool BuildVertexDeclaration(VertexElement *vertexElements); // 0x00563E20
    void CollectVertexRanges(VertexElement *elements, int *outOffset,
                             ECBase::ECDynArray<VertexRange> *ranges); // 0x005651F0
    bool CopyParentVertexData();                                       // 0x005641B0
    bool CreateDrawBatch(Physics::MeshFootprint *meshData);            // 0x005650E0
    bool CreateMaterialInstance(const ECBase::ECString *materialName);                   // 0x00563740
    Physics::MeshFootprint *CreateMeshData();                          // 0x005653A0
    bool CreateRenderBuffers(Physics::MeshFootprint *meshData);        // 0x00563D60
    void DisableSimulation();                                          // 0x00563590
    void EnableSimulation();                                           // 0x00563570
    void FreeVertexDeclaration();                                      // 0x00563720
    // Renderable slots 29 and 30 dispatch through ObjectNode at 0x005B2430 and
    // 0x005B2450.
    virtual void GetWorldPosition(float *out);
    virtual bool slot1E();
    const Math::Sphere *GetBoundingSphere() const;          // 0x00563780
    virtual Math::Sphere *GetBoundingSphere();                      // 0x00563780 (IRenderableNode slot at
                                                            // +0x70, secondary table at +384)
    ObjectNodeCloth(Object *owner, ObjectNodeBlueprint *blueprint);          // 0x00564EB0
    void ReleaseMeshData(Physics::MeshFootprint *meshData); // 0x00563630
    void ReleaseRenderBuffers();                            // 0x005636D0
    bool SetRestMesh(Graphics::GraphicsDriver *driver, MeshChunk *prototype,
                     bool tearable);   // 0x00563550
    void SetWindEnabled(bool enabled); // 0x005635B0
    void SetWindSpace(int space);      // 0x00563620
    void UploadSimulationResults();    // 0x00564300

    char pad_01AC[4];
    Renderer::LightStateOwner lightState;     // +0x1B0
    bool blueprintFlag;                       // +0x3D0 (byte store in constructor 0x00564EB0)
    Physics::PhysicsCloth *physicsCloth;      // +0x3D4 structs.csv
    GraphicsStructures::MeshChunk *restMesh;  // +0x3D8 structs.csv
    bool tearable;                            // +0x3DC
    char pad_03DD[0x3];                       // +0x3DD nothing proves a field here
    ECBase::ECDynArray<VertexRange> uvRanges; // +0x3E0 structs.csv
    VertexElement *vertexDeclaration;         // +0x3F0
    char pad_03F4[0xC];
    Math::Matrix4x4f simulationWorldMatrix; // +0x400
    unsigned int vertexStride;              // +0x440
    bool simulationResultsPending;          // +0x444
    bool hasUploadedSimulationResults;      // +0x445
    bool simulateGate;                      // +0x446 structs.csv
    bool simulationEnabled;                 // +0x447 structs.csv
    bool simulationTransformChanged;        // +0x448
    char pad_0449[7];
    Math::Sphere clothBounds;                 // +0x450
    char *workingVertices;                    // +0x480
    unsigned int restVertexCount;             // +0x484 structs.csv
    D3DDriver::D3DVertexStream *vertexBuffer; // +0x488
    Graphics::IndexRenderStream *indexBuffer; // +0x48C
    bool windEnabled;                         // +0x490 structs.csv
    char pad_0491[0x3];                       // +0x491 nothing proves a field here
    unsigned int windSpace;                   // +0x494
    char pad_0498[0x8];                       // +0x498 nothing proves a field here
    GraphicsStructures::ClothWind wind;       // +0x4A0 structs.csv
    Math::Matrix4x4f windWorldMatrix;         // +0x570
    bool unk5B0;                              // +0x5B0
    bool beyondUpdateDistance;                // +0x5B1
    float windDeltaTime;                      // +0x5B4
    static float s_updateDistanceSq;
};
} // namespace GraphicsStructures
typedef char GraphicsStructures__ObjectNodeCloth_off_lightState
    [offsetof(GraphicsStructures::ObjectNodeCloth, lightState) == 0x1B0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_blueprintFlag
    [offsetof(GraphicsStructures::ObjectNodeCloth, blueprintFlag) == 0x3D0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_physicsCloth
    [offsetof(GraphicsStructures::ObjectNodeCloth, physicsCloth) == 0x3D4 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_restMesh
    [offsetof(GraphicsStructures::ObjectNodeCloth, restMesh) == 0x3D8 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_tearable
    [offsetof(GraphicsStructures::ObjectNodeCloth, tearable) == 0x3DC ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_uvRanges
    [offsetof(GraphicsStructures::ObjectNodeCloth, uvRanges) == 0x3E0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_vertexDeclaration
    [offsetof(GraphicsStructures::ObjectNodeCloth, vertexDeclaration) == 0x3F0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_simulationWorldMatrix
    [offsetof(GraphicsStructures::ObjectNodeCloth, simulationWorldMatrix) == 0x400 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_vertexStride
    [offsetof(GraphicsStructures::ObjectNodeCloth, vertexStride) == 0x440 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_hasUploadedSimulationResults
    [offsetof(GraphicsStructures::ObjectNodeCloth, hasUploadedSimulationResults) == 0x445 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_simulateGate
    [offsetof(GraphicsStructures::ObjectNodeCloth, simulateGate) == 0x446 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_simulationEnabled
    [offsetof(GraphicsStructures::ObjectNodeCloth, simulationEnabled) == 0x447 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_clothBounds
    [offsetof(GraphicsStructures::ObjectNodeCloth, clothBounds) == 0x450 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_workingVertices
    [offsetof(GraphicsStructures::ObjectNodeCloth, workingVertices) == 0x480 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_restVertexCount
    [offsetof(GraphicsStructures::ObjectNodeCloth, restVertexCount) == 0x484 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_vertexBuffer
    [offsetof(GraphicsStructures::ObjectNodeCloth, vertexBuffer) == 0x488 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_indexBuffer
    [offsetof(GraphicsStructures::ObjectNodeCloth, indexBuffer) == 0x48C ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_windEnabled
    [offsetof(GraphicsStructures::ObjectNodeCloth, windEnabled) == 0x490 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_windSpace
    [offsetof(GraphicsStructures::ObjectNodeCloth, windSpace) == 0x494 ? 1 : -1];
typedef char
    GraphicsStructures__ObjectNodeCloth_off_wind[offsetof(GraphicsStructures::ObjectNodeCloth, wind) == 0x4A0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_size[sizeof(GraphicsStructures::ObjectNodeCloth) == 0x5C0 ? 1 : -1];
