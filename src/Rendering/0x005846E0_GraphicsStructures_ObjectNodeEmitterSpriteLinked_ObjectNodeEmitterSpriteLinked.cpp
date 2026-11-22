// The shared emitter view omits its renderable base and virtual overrides.
#define ObjectNodeEmitter ObjectNodeEmitterHeaderView
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#undef ObjectNodeEmitter

namespace Graphics {
class IRenderableNode {
public:
    virtual ~IRenderableNode();
};
}

namespace GraphicsStructures {

class SpriteParticle;

class ObjectNodeEmitter : public ObjectNode, public Graphics::IRenderableNode {
public:
    virtual void* GetExportValue(int, unsigned char*);
    virtual void CollectResourceFootprint(void*);
};

class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitterSprite();
};

template<class T>
class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite {
public:
    virtual ~ObjectNodeEmitterSpriteLinked();
};

}

// FUNCTION: 0x005846E0
template<class T>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::~ObjectNodeEmitterSpriteLinked()
{
    ObjectNode::ReleaseDrawBatch();
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>;
