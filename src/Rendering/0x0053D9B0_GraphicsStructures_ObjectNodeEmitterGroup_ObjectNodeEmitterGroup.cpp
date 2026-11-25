#include "GraphicsStructures/ObjectNodeEmitterGroup.h"

inline Math::Sphere::~Sphere() {}

class Core {
public:
    template<class T> void VectorClear(bool release);
};

// FUNCTION: 0x0053D9B0
GraphicsStructures::ObjectNodeEmitterGroup::~ObjectNodeEmitterGroup()
{
    ((Core*)&emitters)->VectorClear<GraphicsStructures::ObjectNodeEmitter*>(false);
}
