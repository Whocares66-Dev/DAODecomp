#pragma once
// GraphicsStructures::ObjectNodeEmitterSprite<T>: the billboard emitter, a
// class template over its particle type (SpriteParticle,
// PhysicsSpriteParticle). ObjectNodeEmitter (0x500 bytes) plus the particle
// array at +0x500 (Array, 12 bytes), a flag at +0x50C and a counter at +0x510.
// Vftables (SpriteParticle): 0x00AF87F4 and the secondary tables
// 0x00AF87D4/87C0/87B4/8724; (PhysicsSpriteParticle): 0x00AF8984, ...
// The particle types are only named here (the array and the pointers do not
// need them complete).
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/Array.h"
namespace Math
{
class Matrix4x4f;
}
namespace Physics
{
class IPhysicsScene;
}

namespace GraphicsStructures
{
class SpriteParticle;
class PhysicsSpriteParticle;
class VertexElement;

template <class T> class ObjectNodeEmitterSprite : public ObjectNodeEmitter
{
  public:
    ObjectNodeEmitterSprite(Object *owner, ObjectNodeBlueprint *blueprint); // 0x00552840 / 0x00552340
    virtual ~ObjectNodeEmitterSprite();                                     // 0x00550780 / 0x00551370
    virtual int GetKind();                                                  // 0x00550030
    virtual void UpdateWorldTransform(Math::Matrix4x4f *, Math::Matrix4x4f *, Math::Matrix4x4f *); // 0x00550040
    virtual void BakeWorldPlacement();                                                             // 0x00552260
    virtual void GetMemoryFootprint(int *a, int *b);                                               // 0x00550050
    virtual void Render(Renderer::RenderContext *context);                                         // 0x005500E0
    virtual void UpdateBonePalette()
    {
    } // 0x005BDCF0, folded
    virtual int GetRoomId()
    {
        return -1;
    } // 0x004E13D0, folded
    virtual void RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass,
                              unsigned int index); // 0x005847F0
    virtual bool InitializeDrawBatch();            // 0x00553C90
    virtual void Update(bool presimulate,
                        float dt); // 0x00552CF0 (ret 8: the byte at [ebp+8], dt at [ebp+0xC])
    virtual void RegisterPhysics(Physics::IPhysicsScene *physicsWorld);   // 0x00550370
    virtual void UnregisterPhysics(Physics::IPhysicsScene *physicsWorld); // 0x00550310
    virtual void SpawnParticle(float *position, float *direction, EmitterUpdateContext *updateContext,
                               bool directionGiven);                             // 0x00552AF0
    virtual unsigned GetParticleCount();                                         // 0x00550300
    virtual void UpdateParticles(EmitterUpdateContext *updateContext, float dt); // 0x005528E0
    virtual void Clear();                                                        // 0x00552A90
    virtual bool CreateDrawBatch(VertexElement *vertexDeclaration);              // 0x00553E50
    virtual void Fill();                                                         // 0x00550260
    virtual void FillQuadsStandardVertex();                                      // 0x00550860
    virtual void FillQuadsTangentVertex();                                       // 0x00550D80
    // swaps the last particle into index and shrinks the array; a member
    // (UpdateParticles 0x0055249A passes this in ecx) that does not use this, ret
    // 8
    void RemoveParticleSwapLast(unsigned int index,
                                Array<T> *particles); // 0x005521E0 (PhysicsSpriteParticle)

    // not in the vftables (<SpriteParticle>): the vertex layout for the format at
    // +0x510 (0: standard, 1: tangent)
    int GetVertexStride();                                 // 0x005500C0 (0x20 or 0x44)
    bool GetVertexDeclaration(VertexElement *outElements); // 0x00550160 (ret 4; 4 or 7 elements)

    Array<T> particles;   // +0x500
    bool drawBatchFilled; // +0x50C
    int vertexFormat;     // +0x510: 0 = ParticleVertexStandard, 1 = ParticleVertexTangent
};
} // namespace GraphicsStructures

// Free functions defined in ObjectNodeEmitterSprite.cpp, declared here once for all users.
namespace GraphicsStructures
{
void UnlockParticleVertexPools();
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void LockParticleVertexPools();
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void CreateParticleVertexPools();
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void DestroyParticleVertexPools();
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void ResetParticleVertexPools();
} // namespace GraphicsStructures
