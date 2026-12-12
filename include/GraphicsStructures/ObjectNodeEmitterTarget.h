#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include "Math/Vector4f.h"
namespace Math
{
class Matrix4x4f;
}
namespace GraphicsStructures
{
class Dependency;
class ObjectNodeEmitterTarget : public GraphicsStructures::ObjectNode
{
  public:
    virtual int GetKind(); // override slot 13, folded with 0x009C89F0
    virtual void UpdateWorldTransform(Math::Matrix4x4f *a, Math::Matrix4x4f *b,
                                      Math::Matrix4x4f *c); // override slot 17, matched, 0x00568F70
    virtual void ClearAttachDependency();                   // override slot 26, matched, 0x00568F30
    virtual void DeleteAttachDependency();                  // override slot 27, matched, 0x00568F40
    virtual void GetMemoryFootprint(int *a,
                                    int *b); // override slot 1 of the table at +12, matched, 0x0057B9A0
    void SetFollowObject(Dependency *target);
    __forceinline void UpdateChildren(unsigned count, Math::Vector4f *sc, Math::Matrix4x4f *inv, Math::Matrix4x4f *prod)
    {
        for (unsigned i = 0; i < count; i++)
        {
            children[i]->UpdateWorldTransform(
                &worldMatrix, &objectWorldMatrix,
                Math::Matrix4x4f::Multiply(prod, &modelSpaceMatrix, worldMatrix.InverseScaled(inv, *sc)));
        }
    }
    ObjectNodeEmitterTarget(Object *owner, ObjectNodeBlueprint *blueprint) : ObjectNode(owner, blueprint)
    {
        followDependency = 0;
    }
    static ObjectNodeEmitterTarget *Create(void *mem, Object *owner, ObjectNodeBlueprint *blueprint); // 0x005B0AE0
    // The destructor is the implicit one
    Dependency *followDependency; // +0x180
};
} // namespace GraphicsStructures
