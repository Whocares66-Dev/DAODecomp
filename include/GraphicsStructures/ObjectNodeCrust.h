#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include <new>
#include <FacialAnimation/IFaceAnimatableNode.h>
#include <Graphics/IAnimatableNode.h>
#include <Physics/ISimulatableNode.h>
#include <Graphics/IMemoryFootprint.h>
namespace Math
{
class Matrix4x4f;
}
namespace GraphicsStructures
{
class Dependency;
class ObjectNodeCrustBlueprint;
class __declspec(align(16)) ObjectNodeCrust : public ObjectNode
{
  public:
    ObjectNodeCrust(Object *owner, ObjectNodeCrustBlueprint *blueprint);
    virtual ~ObjectNodeCrust();
    virtual ECBase::ECString *GetName();
    virtual void UpdateWorldTransform(Math::Matrix4x4f *, Math::Matrix4x4f *, Math::Matrix4x4f *);
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual int GetKind() const;
    virtual void GetMemoryFootprint(int *, int *);
    static ObjectNodeCrust *Create(void *memory, Object *owner, ObjectNodeCrustBlueprint *blueprint); // 0x005B3020
    int GetHookID();
    void SetAttachDependency(Dependency *);
    Dependency *GetAttachDependency();
    int hookId;
    Dependency *attachDependency;
};
} // namespace GraphicsStructures
