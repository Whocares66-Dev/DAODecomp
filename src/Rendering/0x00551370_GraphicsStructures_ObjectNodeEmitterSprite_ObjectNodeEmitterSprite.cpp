// Candidate for 0x00551370 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::~ObjectNodeEmitterSprite.

#define ObjectNodeEmitter ObjectNodeEmitterFields
#include "GraphicsStructures/ObjectNode.h"
#undef ObjectNodeEmitter
// These headers carry independent declarations for their incidental dependencies.
#define __PLACEMENT_NEW_INLINE
#define wstring PhysicsParticleWstring
#define IMemoryFootprint PhysicsParticleMemoryFootprint
#define Matrix4x4f PhysicsParticleMatrix4x4f
#define ObjectNodeEmitterBlueprint PhysicsParticleEmitterBlueprint
#define ObjectNodeEmitter PhysicsParticleEmitter
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#undef ObjectNodeEmitter
#undef ObjectNodeEmitterBlueprint
#undef Matrix4x4f
#undef IMemoryFootprint
#undef wstring

namespace GraphicsStructures {
template<class T>
class Array {
public:
    ~Array();
private:
    int pad0[4];
};

class RenderablePart { public: virtual void GetPrimitiveCount(); };
class ObjectNodeEmitter : public ObjectNode, public RenderablePart {
public:
    virtual ~ObjectNodeEmitter();
    virtual void* GetExportValue(int,unsigned char*);
    virtual void CollectResourceFootprint(void*);
private:
    char emitterFields[0x4f0 - 0x184];
};

class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitterSprite();
private:
    char pad0[0x500 - sizeof(ObjectNodeEmitter)];
    Array<PhysicsSpriteParticle> particles;
};
}

// FUNCTION: 0x00551370
GraphicsStructures::ObjectNodeEmitterSprite::~ObjectNodeEmitterSprite()
{
    ReleaseDrawBatch();
}
