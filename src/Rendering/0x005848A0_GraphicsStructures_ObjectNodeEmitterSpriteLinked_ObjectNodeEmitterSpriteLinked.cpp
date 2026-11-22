namespace GraphicsStructures {
class IfaceAt180 {
public:
    virtual void Notify180();
};
}

// The emitter's secondary interface occupies the first word of pad180.
// Scope the additional base to the emitter declaration in the shared header.
#pragma push_macro("ObjectNode")
#define ObjectNode ObjectNode, public IfaceAt180
#pragma push_macro("ObjectNode")
#undef ObjectNode
#define flags130 flags130; __pragma(pop_macro("ObjectNode"))
#define pad180 pad184[(0x310 - 0x184) / 4]; typedef int OriginalPadding
#define emitterBlueprint emitterBlueprint; virtual void* GetExportValue(int, unsigned char*); virtual void CollectResourceFootprint(void*); __pragma(pop_macro("ObjectNode"))

#include "GraphicsStructures/ObjectNode.h"
#undef emitterBlueprint
#undef pad180
#undef flags130
#undef ObjectNode

namespace GraphicsStructures {

class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitterSprite();
};

class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite {
public:
    virtual ~ObjectNodeEmitterSpriteLinked();
};

}

// FUNCTION: 0x005848A0
GraphicsStructures::ObjectNodeEmitterSpriteLinked::~ObjectNodeEmitterSpriteLinked()
{
    ObjectNode::ReleaseDrawBatch();
}
