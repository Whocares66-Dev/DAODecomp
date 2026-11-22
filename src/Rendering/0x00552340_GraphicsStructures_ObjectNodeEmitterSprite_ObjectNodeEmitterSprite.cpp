// The node and particle headers each describe a partial view of the emitter.
#define ObjectNodeEmitter ObjectNodeEmitterNodeView
#include "GraphicsStructures/ObjectNode.h"
#undef ObjectNodeEmitter

#define __PLACEMENT_NEW_INLINE
#include <new>
#undef __PLACEMENT_NEW_INLINE
#define wstring ParticleMaterialString
#define IMemoryFootprint ParticleMemoryFootprint
#define Matrix4x4f ParticlePoseMatrix
#define ObjectNodeEmitterBlueprint ParticleEmitterBlueprint
#define ObjectNodeEmitter ObjectNodeEmitterParticleView
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#undef ObjectNodeEmitter
#undef ObjectNodeEmitterBlueprint
#undef Matrix4x4f
#undef IMemoryFootprint
#undef wstring

namespace Graphics {
class IRenderableNode {
public:
    virtual ~IRenderableNode();
};
}

namespace GraphicsStructures {

template<class T>
class Array {
public:
    Array(unsigned int n);
    ~Array();
private:
    int pad0[3];
};

// The emitter constructor also initializes the renderable interface at 0x180.
class ObjectNodeEmitter : public ObjectNode, public Graphics::IRenderableNode {
public:
    ObjectNodeEmitter(Object* owner, ObjectNodeBlueprint* blueprint);
    virtual ~ObjectNodeEmitter();
    virtual void* GetExportValue(int, unsigned char*);
    virtual void CollectResourceFootprint(void*);
private:
    char pad184[0x500 - 0x184];
};

class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    ObjectNodeEmitterSprite(Object* owner, ObjectNodeBlueprint* blueprint);
    virtual ~ObjectNodeEmitterSprite();
private:
    Array<PhysicsSpriteParticle> particles;
    bool unk50C;
    int unk510;
};

}

// FUNCTION: 0x00552340
GraphicsStructures::ObjectNodeEmitterSprite::ObjectNodeEmitterSprite(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100)
{
    unk50C = false;
    unk510 = 0;
}
