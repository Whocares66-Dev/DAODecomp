#pragma once
// GraphicsStructures::ObjectNodeTerrain: the terrain's render node, an
// ObjectNode (0x180 bytes) with the IObjectNodeTerrain interface at +0x180
// (Graphics::IRenderableNode, 0x2C). Size 0x470: the node blueprint's
// Instantiate 0x005B2B90 advances its arena cursor by 0x470 (add [edi], 0x470)
// around the constructor 0x005B2720 (via the placement wrapper 0x005B2B30), and
// 0x250 + sizeof(Renderer::LightStateOwner) 0x220 reaches it exactly. The
// constructor stores the five vftables (+0, +4, +8, +0xC and the interface's
// +0x180), then the members in order: SynchSafePointer 0x00534A70, two ints,
// three strings (0x004C0D90), Sphere 0x004D4F40, the flag byte, LightState
// 0x0046C440.
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/IObjectNodeTerrain.h"
#include "Multithreading/SynchSafePointer.h"
#include "Math/Sphere.h"
#include "Renderer/LightState.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class ResourceHandle;

namespace GraphicsStructures
{
class ObjectNodeTerrain : public ObjectNode, public IObjectNodeTerrain
{
  public:
    static ObjectNodeTerrain *Create(void *memory, void *owner, void *blueprint); // 0x005B2B30
    virtual float *GetWorldMatrix();                                              // 0x0055B430
    virtual float *GetModelWorldMatrix();                                         // 0x005B0EE0
    virtual void *GetName();                                                      // secondary table thunk 0x005B2480
    virtual void *GetMaterialInstance();                                          // 0x0055B440
    virtual int GetKind();                                                        // secondary table thunk 0x005B2490
    virtual Graphics::IBaseObject *GetOwnerObject();                              // 0x00541610
    virtual bool SetTextureParameter(void *name, void *texture);                  // 0x005B2260
    virtual bool RemoveTextureParameter(unsigned int name);                       // 0x005B0CB0
    virtual int GetRoomId();                                                      // 0x00564950
    virtual void *GetBoundingSphere();                                            // 0x00537D70
    virtual void GetWorldTranslationXYZ(float *out);                              // secondary table thunk 0x005B2430
    virtual bool slot1E();                                                        // secondary table thunk 0x005B2450
    ObjectNodeTerrain(void *owner, void *blueprint);                              // 0x005B2720
    virtual ~ObjectNodeTerrain();                            // slot 0, 0x005B2700 (body 0x005B2300)
    virtual void CollectResourceFootprint(void *visitor);    // 0x005B2210
    virtual void GetMemoryFootprint(int *size, int *shared); // 0x005B1F50
    // Overrides in the interface table at +0x180 ("this" there is the interface).
    virtual void Render(void *context);                           // 0x005B2010
    virtual bool SetVector4ArrayParameter(int name, void *array); // 0x005B1EF0
    virtual unsigned char SetVectorParameter(void *name,
                                             void *value); // 0x005B1EC0
    virtual unsigned char SetFloatParameter(void *name,
                                            float value); // 0x005B1E90
    virtual Renderer::LightState *GetLightState();        // 0x005B2470
    // IObjectNodeTerrain's own slots (unnamed there): bodies take the interface
    // pointer as "this".
    virtual bool SetMatrixParameter(void *name, void *matrix); // 0x005B1F20
    virtual void *LockVertexBuffer(unsigned int flags);        // 0x005B2050
    virtual void *LockIndexBuffer(unsigned int flags);         // 0x005B2090
    virtual void UnlockVertexBuffer();                         // 0x005B20D0
    virtual void UnlockIndexBuffer();                          // 0x005B2100
    virtual void SetTransform(void *sphere);                   // 0x005B2130
    virtual void SetMaskTexture(void *name,
                                Multithreading::SynchSafePointer<ResourceHandle> texture); // 0x005B2690
    // The interface's overrides (the table at +0x180; "this" there is the
    // interface): Render 0x005B2010, GetLightState 0x005B2470, SetFloatParameter
    // 0x005B1E90, SetVectorParameter 0x005B1EC0, SetVector4ArrayParameter
    // 0x005B1EF0, SetMatrixParameter 0x005B1F20, SetTextureParameter 0x005B2260,
    // RemoveTextureParameter 0x005B0CB0, LockVertexBuffer 0x005B2050,
    // LockIndexBuffer 0x005B2090, UnlockVertexBuffer 0x005B20D0,
    // UnlockIndexBuffer 0x005B2100, SetTransform 0x005B2130, CreateMaskTextures
    // 0x005B24A0, SetMaskTexture 0x005B2690, LockMaskTextures 0x005B2CC0,
    // UnlockMaskTextures 0x005B2E40, GetRoomId 0x00564950.
    virtual bool CreateMaskTextures(int width, int height, void *nameV, void *nameA,
                                    void *nameA2); // 0x005B24A0
    virtual bool CreateMesh(void *vertices, unsigned int vertexCount, void *indices, unsigned int indexCount,
                            void *vertexDeclaration, int indexSize,
                            int unread); // slot 35, 0x005B2860
    virtual bool LockMaskTextures(int *width, int *height, int *pitch, void **bitsV, void **bitsA,
                                  void **bitsA2); // 0x005B2CC0
    virtual bool UnlockMaskTextures();            // 0x005B2E40

    Multithreading::SynchSafePointer<ResourceHandle> mesh; // +0x1AC: the terrain mesh (vertex buffer at +0x2C, index
                                                           // buffer at +0x30)
    int maskWidth;                        // +0x1B4: CreateMaskTextures stores its width and height here
    int maskHeight;                       // +0x1B8
    ECBase::ECString maskNameV;           // +0x1BC: the mask texture parameter names
    ECBase::ECString maskNameA;           // +0x1D8
    ECBase::ECString maskNameA2;          // +0x1F4
    Math::Sphere bounds;                  // +0x210 (aligned 16, 0x30 bytes)
    unsigned char flag240;                // +0x240: cleared by the constructor
    Renderer::LightStateOwner lightState; // +0x250 (0x220: LightState_Complete 0x0046C440)
};
} // namespace GraphicsStructures

typedef char ObjectNodeTerrain_o1ac[offsetof(GraphicsStructures::ObjectNodeTerrain, mesh) == 0x1AC ? 1 : -1];
typedef char ObjectNodeTerrain_o1bc[offsetof(GraphicsStructures::ObjectNodeTerrain, maskNameV) == 0x1BC ? 1 : -1];
typedef char ObjectNodeTerrain_o210[offsetof(GraphicsStructures::ObjectNodeTerrain, bounds) == 0x210 ? 1 : -1];
typedef char ObjectNodeTerrain_o240[offsetof(GraphicsStructures::ObjectNodeTerrain, flag240) == 0x240 ? 1 : -1];
typedef char ObjectNodeTerrain_o250[offsetof(GraphicsStructures::ObjectNodeTerrain, lightState) == 0x250 ? 1 : -1];
typedef char ObjectNodeTerrain_size[sizeof(GraphicsStructures::ObjectNodeTerrain) == 0x470 ? 1 : -1];
