#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/EmitterUpdateTask.h"
inline Math::Sphere::~Sphere() {}
inline Math::CollisionObject::~CollisionObject() {}

// FUNCTION: 0x00541E00
GraphicsStructures::ObjectNodeEmitter::ObjectNodeEmitter(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNode(owner, blueprint), boundsMin(0.0f, 0.0f, 0.0f), boundsMax(0.0f, 0.0f, 0.0f), emitterBlueprint(0),
      b410(false), unk414(0), targetNode(0), previousWorldPosition(0.0f, 0.0f, 0.0f), worldPosition(0.0f, 0.0f, 0.0f),
      inheritPosition(0.0f, 0.0f, 0.0f), previousInheritPosition(0.0f, 0.0f, 0.0f),
      worldRotation(0.0f, 0.0f, 0.0f, 1.0f), inheritRotation(0.0f, 0.0f, 0.0f, 1.0f),
      previousInheritRotationConjugate(0.0f, 0.0f, 0.0f, 1.0f),
      b4c0(false), shapes(0), f4d4(0), splatObject(0), b4dc(false), opacity(1), manager(0), index(0),
      distanceFade(1), distanceFadeDirection(0)
{
    Math::Vector4f* __restrict lower = &boundsMin;
    Math::Vector4f* upper = &boundsMax;
    { Vector3f t(Vector3(-s_infinity, -s_infinity, -s_infinity)); lower->v = *(const __m128*)&t; }
    { Vector3f t(Vector3(s_infinity, s_infinity, s_infinity)); upper->v = *(const __m128*)&t; }
    b4ec = false;
    updateTask = new EmitterUpdateTask(this);
}
