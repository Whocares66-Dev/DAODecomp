#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/EmitterRenderData.h"
// Preserve the executable's out-of-line library calls.
template<> std::basic_string<wchar_t>::~basic_string();
inline Math::Sphere::~Sphere() {}
inline Math::CollisionObject::~CollisionObject() {}

// FUNCTION: 0x005414E0
GraphicsStructures::ObjectNodeEmitter::~ObjectNodeEmitter()
{
    if (updateTask)
        delete updateTask;
    if (splatObject)
        delete reinterpret_cast<EmitterRenderData*>(splatObject);
}
