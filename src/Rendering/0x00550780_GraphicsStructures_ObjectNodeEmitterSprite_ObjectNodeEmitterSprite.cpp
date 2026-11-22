namespace Graphics {
class IRenderableNode {
public:
    virtual ~IRenderableNode();
private:
    int pad04[(0x30 - 4) / 4];
};
}

// The shared header counts the renderable base as part of pad180.
// Expose that base for destructor dispatch and retain the blueprint offset.
#pragma push_macro("ObjectNode")
#define ObjectNode ObjectNode, public Graphics::IRenderableNode
#pragma push_macro("ObjectNode")
#undef ObjectNode
#define flags130 flags130; __pragma(pop_macro("ObjectNode"))
#define pad180 pad1B0[(0x310 - 0x1b0) / 4]; __pragma(pop_macro("ObjectNode")) typedef int SharedEmitterPadding
#define emitterBlueprint emitterBlueprint; \
    virtual ~ObjectNodeEmitter(); \
    virtual void* GetExportValue(int, unsigned char*); \
    virtual void CollectResourceFootprint(void*)
#include "GraphicsStructures/ObjectNode.h"
#undef emitterBlueprint
#undef pad180
#undef flags130
#undef ObjectNode

namespace GraphicsStructures {

class SpriteParticle;

template<class T>
class Array {
public:
    ~Array();
private:
    int unk0;
};

class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitterSprite();
private:
    int pad320[(0x500 - sizeof(ObjectNodeEmitter)) / 4];
    Array<SpriteParticle> particles;
};

}

// FUNCTION: 0x00550780
GraphicsStructures::ObjectNodeEmitterSprite::~ObjectNodeEmitterSprite()
{
    ObjectNode::ReleaseDrawBatch();
}

