#pragma once
// Drafted by tools/gen_headers.py for GraphicsStructures::ObjectNodeCloth: verify and fix; every line is from what matched files prove.
// sizeof 0x5C0 (structs.csv / matched files), 0 virtual slots own, 7 overrides.
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ClothWind.h"
#include "GraphicsStructures/ObjectNode.h"
#include <stddef.h>
#include <utility>
class ClothSourceLevel1; class MeshBuffers; class NxMeshData;
namespace GraphicsStructures { class MeshChunk; struct VertexElement; }
namespace Physics { class ClothHandle; class PhysicsCloth; }

namespace GraphicsStructures {
class ObjectNodeCloth : public GraphicsStructures::ObjectNode, public Graphics::IRenderableNode {
public:
    virtual ~ObjectNodeCloth();  // override slot 0, 0x00564A90
    virtual void* GetName();  // override slot 10, 0x005B0F00
    virtual void vf2C();  // override slot 11, 0x0055B420
    virtual int GetKind();  // override slot 13, 0x00564940
    virtual void UpdateWorldTransform(void*,void*,void*);  // override slot 17, 0x005637B0
    virtual void CreatePhysicsActors(void*);  // override slot 21, 0x00565740
    virtual void CollectResourceFootprint(void*);  // override slot 28, 0x00563F80
    // virtual ~ObjectNodeCloth();  // override slot 0 of the table at +4, 0x00564900 (not declared: secondary table)
    // virtual void ClearPhysicsActor();  // override slot 4 of the table at +4, 0x00563500 (not declared: secondary table)
    // virtual void Update();  // override slot 6 of the table at +4, 0x00563950 (not declared: secondary table)
    // virtual ~ObjectNodeCloth();  // override slot 0 of the table at +8, 0x00564910 (not declared: secondary table)
    // virtual ~ObjectNodeCloth();  // override slot 0 of the table at +12, 0x00564930 (not declared: secondary table)
    // virtual int GetPrimitiveCount();  // override slot 0 of the table at +384, 0x00559FA0 (not declared: secondary table)
    // virtual int GetVertexCount();  // override slot 1 of the table at +384, 0x00563790 (not declared: secondary table)
    // virtual void GetIdentity();  // override slot 2 of the table at +384, 0x00564980 (not declared: secondary table)
    // virtual void GetIdentity_slot3();  // override slot 3 of the table at +384, 0x00564980 (not declared: secondary table)
    // virtual void Render(void* context);  // override slot 5 of the table at +384, 0x00564700 (not declared: secondary table)
    // virtual void* GetMaterialInstance();  // override slot 6 of the table at +384, 0x0055B440 (not declared: secondary table)
    // virtual IBaseObject* GetOwnerObject();  // override slot 14 of the table at +384, 0x00541610 (not declared: secondary table)
    // virtual void vf3C();  // override slot 15 of the table at +384, 0x004137C0 (not declared: secondary table)
    // virtual void UpdateDrawIndexCount();  // override slot 16 of the table at +384, 0x00563510 (not declared: secondary table)
    // virtual void RenderPasses(void*, void*, void*);  // override slot 17 of the table at +384, 0x00564760 (not declared: secondary table)
    // virtual bool SetTextureParameter(void* name, void* texture);  // override slot 22 of the table at +384, 0x005B2260 (not declared: secondary table)
    // virtual bool RemoveTextureParameter(unsigned int name);  // override slot 23 of the table at +384, 0x005B0CB0 (not declared: secondary table)
    // virtual Renderer::LightState* GetLightState();  // override slot 26 of the table at +384, 0x0050FC90 (not declared: secondary table)
    // virtual int GetRoomId();  // override slot 27 of the table at +384, 0x00564950 (not declared: secondary table)
    // virtual IRenderable* GetOwnerRenderable();  // override slot 33 of the table at +384, 0x0053D9A0 (not declared: secondary table)
    // virtual ~ObjectNodeCloth();  // override slot 34 of the table at +384, 0x00564920 (not declared: secondary table)
    bool BuildVertexDeclaration(void* vertexElements);  // 0x00563E20
    static void __stdcall CollectVertexRanges(void* elements, int* outOffset, void* ranges);  // 0x005651F0
    void CollectVertexRanges(VertexElement* elements, int* outOffset, ECBase::ECDynArray<std::pair<unsigned int, unsigned int> >* ranges);
    bool CopyParentVertexData();  // 0x005641B0
    bool CreateDrawBatch(MeshBuffers* meshData);  // 0x005650E0
    bool CreateMaterialInstance(void* materialName);  // 0x00563740
    NxMeshData* CreateMeshData();  // 0x005653A0
    bool CreateRenderBuffers(MeshBuffers* meshData);  // 0x00563D60
    void DisableSimulation();  // 0x00563590
    void EnableSimulation();  // 0x00563570
    void FreeVertexDeclaration();  // 0x00563720
    virtual void* GetBoundingSphere();  // 0x00563780 (IRenderableNode slot at +0x70, secondary table at +384)
    ObjectNodeCloth(void* owner, void* blueprint);  // 0x00564EB0
    void ReleaseMeshData(MeshBuffers* meshData);  // 0x00563630
    void ReleaseRenderBuffers();  // 0x005636D0
    bool SetRestMesh(int unused, MeshChunk* prototype, bool tearable);  // 0x00563550
    void SetWindEnabled(bool enabled);  // 0x005635B0
    void SetWindSpace(int space);  // 0x00563620
    void UploadSimulationResults();  // 0x00564300

    char pad_01AC[0xA8];  // +0x1AC nothing proves a field here
    ClothSourceLevel1* drawSource;  // +0x254
    char pad_0258[0x178];  // +0x258 nothing proves a field here
    int unk3D0;  // +0x3D0
    Physics::PhysicsCloth* physicsCloth;  // +0x3D4 structs.csv
    GraphicsStructures::MeshChunk* restMesh;  // +0x3D8 structs.csv
    bool tearable;  // +0x3DC
    char pad_03DD[0x3];  // +0x3DD nothing proves a field here
    ECBase::ECDynArray<std::pair<unsigned int, unsigned int> > uvRanges;  // +0x3E0 structs.csv
    void* vertexDeclaration;  // +0x3F0
    char pad_03F4[0x4C];  // +0x3F4 nothing proves a field here
    unsigned int vertexStride;  // +0x440
    char pad_0444[0x1];  // +0x444 nothing proves a field here
    bool unk445;  // +0x445
    bool simulateGate;  // +0x446 structs.csv
    bool simulationEnabled;  // +0x447 structs.csv
    char pad_0448[0x8];  // +0x448 nothing proves a field here
    int unk450;  // +0x450
    char pad_0454[0x2C];  // +0x454 nothing proves a field here
    void* workingVertices;  // +0x480
    unsigned int restVertexCount;  // +0x484 structs.csv
    void* vertexBuffer;  // +0x488
    void* indexBuffer;  // +0x48C
    bool windEnabled;  // +0x490 structs.csv
    char pad_0491[0x3];  // +0x491 nothing proves a field here
    unsigned int windSpace;  // +0x494
    char pad_0498[0x8];  // +0x498 nothing proves a field here
    GraphicsStructures::ClothWind wind;  // +0x4A0 structs.csv
    char pad_0570[0x50];  // +0x570 to the end, nothing proves a field
};
}
typedef char GraphicsStructures__ObjectNodeCloth_off_drawSource[offsetof(GraphicsStructures::ObjectNodeCloth, drawSource) == 0x254 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_unk3D0[offsetof(GraphicsStructures::ObjectNodeCloth, unk3D0) == 0x3D0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_physicsCloth[offsetof(GraphicsStructures::ObjectNodeCloth, physicsCloth) == 0x3D4 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_restMesh[offsetof(GraphicsStructures::ObjectNodeCloth, restMesh) == 0x3D8 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_tearable[offsetof(GraphicsStructures::ObjectNodeCloth, tearable) == 0x3DC ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_uvRanges[offsetof(GraphicsStructures::ObjectNodeCloth, uvRanges) == 0x3E0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_vertexDeclaration[offsetof(GraphicsStructures::ObjectNodeCloth, vertexDeclaration) == 0x3F0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_vertexStride[offsetof(GraphicsStructures::ObjectNodeCloth, vertexStride) == 0x440 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_unk445[offsetof(GraphicsStructures::ObjectNodeCloth, unk445) == 0x445 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_simulateGate[offsetof(GraphicsStructures::ObjectNodeCloth, simulateGate) == 0x446 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_simulationEnabled[offsetof(GraphicsStructures::ObjectNodeCloth, simulationEnabled) == 0x447 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_unk450[offsetof(GraphicsStructures::ObjectNodeCloth, unk450) == 0x450 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_workingVertices[offsetof(GraphicsStructures::ObjectNodeCloth, workingVertices) == 0x480 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_restVertexCount[offsetof(GraphicsStructures::ObjectNodeCloth, restVertexCount) == 0x484 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_vertexBuffer[offsetof(GraphicsStructures::ObjectNodeCloth, vertexBuffer) == 0x488 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_indexBuffer[offsetof(GraphicsStructures::ObjectNodeCloth, indexBuffer) == 0x48C ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_windEnabled[offsetof(GraphicsStructures::ObjectNodeCloth, windEnabled) == 0x490 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_windSpace[offsetof(GraphicsStructures::ObjectNodeCloth, windSpace) == 0x494 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_off_wind[offsetof(GraphicsStructures::ObjectNodeCloth, wind) == 0x4A0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeCloth_size[sizeof(GraphicsStructures::ObjectNodeCloth) == 0x5C0 ? 1 : -1];
