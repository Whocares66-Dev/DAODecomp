#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"

class ObjectNodeEmitterSpriteLinked {
public:
    static unsigned int __stdcall NextRingIndex(unsigned int index);
};

// From src/Rendering/0x005846E0_GraphicsStructures_ObjectNodeEmitterSpriteLinked_ObjectNodeEmitterSpriteLinked.cpp
// FUNCTION: 0x005846E0
template<>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::~ObjectNodeEmitterSpriteLinked()
{
    ReleaseDrawBatch();
}

// From src/Rendering/0x005848A0_GraphicsStructures_ObjectNodeEmitterSpriteLinked_ObjectNodeEmitterSpriteLinked.cpp
// FUNCTION: 0x005848A0
template<>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::~ObjectNodeEmitterSpriteLinked()
{
    ReleaseDrawBatch();
}

// From src/Rendering/0x00584920_GraphicsStructures_ObjectNodeEmitterSpriteLinked_NextRingIndex.cpp
// FUNCTION: 0x00584920
unsigned int __stdcall ObjectNodeEmitterSpriteLinked::NextRingIndex(unsigned int index)
{
    return (index + 1) & 0xff;
}
