#pragma once
class CRoom;
namespace Graphics
{
class MemoryFootprintTally;
}
// GraphicsStructures::ObjectNode. Its math and support types come from their
// own headers; classes it only points at are declared.
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Quaternion.h"
#include "Math/Float4.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Sphere.h"
#include "General/Token.h"
#include "Graphics/IAnimatableNode.h"
#include "Graphics/IMemoryFootprint.h"
#include "Physics/ISimulatableNode.h"
#include "Umbra/ReferenceCount.h"
#include <xmmintrin.h>
#include <new>
#include <string>
#include <vector>
#include <xutility>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/Batch.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "Graphics/MaterialObjectInstance.h"

#include "Math/Matrix4x4f.h"

namespace Physics
{
class PhysicsObject;
class PhysicsActor;
} // namespace Physics

#include "Graphics/GraphicsDriver.h"
namespace Renderer { struct UmbraBinding; }
namespace Umbra
{
class Model;
class Cell;
class Matrix4x4;
class Object : public ReferenceCount
{
  public:
    static Object *create(Model *model); // 0x00A1C756
    void setCell(Cell *cell);            // 0x00A1C750
    // The enumerators' names are not in the exe; the callers pass the numbers.
    enum Property
    {
    };
    bool test(Property) const;                     // imported (UMBRA.DLL)
    void set(Property, bool);                      // imported
    void setObjectToCellMatrix(const Matrix4x4 &); // imported
    bool test(int property) const
    {
        return test(static_cast<Property>(property));
    }
    void set(int property, bool value)
    {
        set(static_cast<Property>(property), value);
    }
    void setObjectToCellMatrix(const float *matrix)
    {
        setObjectToCellMatrix(*reinterpret_cast<const Matrix4x4 *>(matrix));
    }
};
} // namespace Umbra

namespace ObjectNodeStorage
{
typedef std::wstring WideString;
struct Name
{
    unsigned storage[7];
    WideString &value()
    {
        return *reinterpret_cast<WideString *>(this);
    }
};
} // namespace ObjectNodeStorage

#include "FacialAnimation/IFaceAnimatableNode.h"
#include "GraphicsStructures/Object.h"
class IRoomLayout;

// The Object view below stays until the ObjectNode cluster moves its
// Object-method units onto Object.h.
namespace GraphicsStructures
{
class Object;
class Morph;
class ObjectNodeBlueprint;
// No headers yet: kept as on master (Mat16 with the matrix question).
struct __declspec(align(16)) Mat16
{
    float m[16];
};
class ObjectNode : public Graphics::IAnimatableNode,
                   public Physics::ISimulatableNode,
                   public FacialAnimation::IFaceAnimatableNode,
                   public Graphics::IMemoryFootprint
{
  public:
    ObjectNode(Object *, ObjectNodeBlueprint *);
    virtual ~ObjectNode();
    virtual int *GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float *);
    virtual void GetWorldRotation(float *);
    virtual void UpdateAndGetWorldTranslation(float *);
    virtual void UpdateAndGetWorldRotation(float *);
    virtual bool EnsureTransformsUpdated(); // 0x0055DB50
    virtual int *GetVertexStreamMask();
    virtual int *GetLocalTranslation();
    virtual void GetBindMatrices(float *, float *);
    virtual ECBase::ECString *GetName();
    virtual int GetKind();
    virtual void *GetExportValue(int, unsigned char *);
    virtual void SetRoom(IRoomLayout *);
    virtual int GetAssignedRoomId(); // 0x0086B4D0, slot 16 returns roomId
    virtual void UpdateWorldTransform(Math::Matrix4x4f *, Math::Matrix4x4f *, Math::Matrix4x4f *);
    virtual void UpdateBindPose(Math::Matrix4x4f *);
    virtual bool ApplyMorph(GraphicsStructures::Morph *, bool highLod, int);
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors(Physics::PhysicsObject *);
    virtual void AttachPhysicsActors(Physics::PhysicsObject *);
    virtual void DetachPhysicsActors(Physics::PhysicsObject *);
    virtual bool IsWorldPlacementBaked();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *);
    virtual void GetWorldTranslationXYZ(float *);
    virtual void CopyLocalTransformFrom(const ObjectNode *);
    virtual void *GetSimulatableNode();
    virtual void SetOwner(Object *);
    virtual void GetWorldMatrix(void *);
    virtual Physics::PhysicsActor *GetPhysicsActor();
    virtual Physics::ISimulatable *GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void SetFaceFXTransform(const float *, const float *, const float *);
    virtual ECBase::ECDynArray<Math::VectorUA4f> *GetOrCreateVector4ArrayParameter(
        const ECBase::ECString &name); // 0x0055F080
    virtual ECBase::ECDynArray<Math::VectorUA4f> *SetVector4ArrayParameter(
        const ECBase::ECString *name, ECBase::ECDynArray<Math::VectorUA4f> *values); // 0x0055DCB0
    virtual void GetMemoryFootprint(int *, int *);
    void ReleaseDrawBatch();
    void SetPhysicsActor(Physics::PhysicsActor *);
    Graphics::Batch *GetDrawBatch();
    void UpdateUmbraObjectBounds(Umbra::Object **);
    GraphicsStructures::ObjectNode *GetChild(unsigned);
    int GetChildCount();
    void ResetToRestPose();
    ObjectNode *FindNodeByName(const ECBase::ECString *);
    ObjectNode *FindDescendant(const ECBase::ECString *); // 0x0055E8D0
    Physics::ISimulatableNode *FindSimulatableNodeByName(const ECBase::ECString *);
    void AddChild(ObjectNode *);
    void CollectAttachmentEmitters(std::vector<ObjectNode *, std::allocator<ObjectNode *> > *);

    ECBase::ECDynArray<ObjectNode *> children;          // +0x10
    Math::Matrix4x4f objectWorldMatrix;                 // +0x20
    Math::Matrix4x4f worldMatrix;                       // +0x60
    Math::Matrix4x4f modelSpaceMatrix;                  // +0xA0
    Quaternion localRotation;                           // +0xE0
    Quaternion faceRotation;                            // +0xF0
    Math::Vector4f restTranslation;                     // +0x100
    Math::Vector4f localScale;                          // +0x110
    Vector3f animationTranslation;                      // +0x120
    Vector3f faceTranslation;                           // +0x130
    Vector3f localTranslationSum;                       // +0x140
    Graphics::MaterialObjectInstance *materialInstance; // +0x150
    Object *owner;                                      // +0x154
    int instanceCount;
    Physics::PhysicsActor *physicsActor; // +0x15C (the node's actor:
                                         // Object::CreateNodePhysicsActors attaches a PhysicsActor)
    char dirty;
    Math::Sphere *boundSphere; // +0x164
    int roomId;
    Graphics::Batch *drawBatch;
    ObjectNode *parent;
    ObjectNodeBlueprint *blueprint;
    char instantiated;
    bool baked;
};
class ObjectNodeEmitterBlueprint;
class ObjectNodeEmitter;
} // namespace GraphicsStructures
