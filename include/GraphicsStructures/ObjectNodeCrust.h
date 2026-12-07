#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include <new>
#include <FacialAnimation/IFaceAnimatableNode.h>
#include <Graphics/IAnimatableNode.h>
#include <Physics/ISimulatableNode.h>
#include <Graphics/IMemoryFootprint.h>
namespace GraphicsStructures
{
class AttachDependency;
class __declspec(align(16)) ObjectNodeCrust : public ObjectNode
{
  public:
    ObjectNodeCrust(Object *owner, ObjectNodeBlueprint *blueprint);
    virtual ~ObjectNodeCrust();
    virtual ECBase::ECString *GetName();
    virtual void UpdateWorldTransform(void *, void *, void *);
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual int GetKind() const;
    virtual void GetMemoryFootprint(int *, int *);
    static void *Create(void *, void *, void *);
    static void *CreateObjectNodeCrust(void *, void *, void *);
    int GetHookID();
    void SetAttachDependency(void *);
    int GetAttachDependency();
    int hookId;
    union {
        void *unk184;
        AttachDependency *attachDependency;
    };
};
} // namespace GraphicsStructures
