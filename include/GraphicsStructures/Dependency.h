#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"

namespace GraphicsStructures
{
class Object;
class ObjectNode;

// The base of the engine's attachment dependencies (ObjectAttachDependency,
// NodeAttachDependency), read from the exe: vftable 0x00AF832C, 0x2C bytes. The
// constructor 0x00542CE0 stores the vftable, zeroes target and targetNode,
// builds targetNodeName with ECString's default constructor (0x004C0D90) and
// clears appliedThisFrame. Slots 5 and 6 are type queries, Stub::ReturnFalse
// here: NodeAttachDependency answers true to slot 5 only,
// ObjectAttachDependency to both (names INFERRED). Slots 7 and 8 are
// Stub::NoOp, which takes no argument (a plain ret).
class Dependency : public Graphics::IMemoryFootprint
{
  public:
    Dependency();                                                // 0x00542CE0
    virtual ~Dependency();                                       // slot 0, 0x00542D40
    virtual void GetMemoryFootprint(int *total, int *other) = 0; // slot 1
    virtual void RemoveFromFollower() = 0;                       // slot 2 (NodeAttachDependency
                                                                 // 0x00542F20: no argument)
    virtual void SetTarget(void *target);                        // slot 3, 0x00568C40 (ret 4)
    virtual bool Update() = 0;         // slot 4 (NodeAttachDependency 0x00568CF0: mov al,1; ret)
    virtual bool IsAttachment();       // slot 5, Stub::ReturnFalse
    virtual bool IsObjectAttachment(); // slot 6, Stub::ReturnFalse
    virtual void OnAttached();         // slot 7, Stub::NoOp
    virtual void OnDetached();         // slot 8, Stub::NoOp
    void Initialize(void *target, void *node,
                    const ECBase::ECString *nodeName); // 0x00568BB0
    void Clear();                                      // 0x00568C00
    bool IsBoundToNode(void *node);                    // 0x00568C20
    void Forget();                                     // 0x00568C30
    void Detach();                                     // 0x00568D90

    Object *target;                  // +0x04
    ObjectNode *targetNode;          // +0x08
    ECBase::ECString targetNodeName; // +0x0C
    bool appliedThisFrame;           // +0x28
};

// vftable 0x00AF8354; constructor 0x00542DD0 (ret 4) stores the follower at
// +0x2C, then copies (0,0,0,1) into the two offsets member by member: +0x30
// from Math::Vector4f::UnitW's static (0x00C1EEF0, built inline), +0x40 from
// Math::VectorUA4f::UnitW 0x004CC020's result. The offsets are kept as float
// storage here until the class's own files move onto the math headers.
class ObjectAttachDependency : public Dependency
{
  public:
    ObjectAttachDependency(Object *follower); // 0x00542DD0
    virtual ~ObjectAttachDependency()
    {
    }                                                        // slot 0, 0x00542EF0 (scalar deleting)
    virtual void GetMemoryFootprint(int *total, int *other); // slot 1, 0x00568C70
    virtual void RemoveFromFollower();                       // slot 2, 0x0054A3E0
    virtual void SetTarget(void *target);                    // slot 3, 0x00568EF0
    virtual bool Update();                                   // slot 4, 0x00568DB0
    virtual bool IsAttachment()
    {
        return true;
    } // slot 5, Stub::ReturnTrue
    virtual bool IsObjectAttachment()
    {
        return true;
    }                          // slot 6, Stub::ReturnTrue
    virtual void OnAttached(); // slot 7, 0x00568C90
    virtual void OnDetached(); // slot 8, 0x00568CB0
    void SetOffsetTranslation(
        const Math::VectorUA4f *translation);          // 0x00542EA0 (a self-checked 16-byte copy into +0x30)
    void SetOffsetRotation(Math::VectorUA4f rotation); // 0x00542ED0 (by value, ret 0x10; stored
                                                       // member-wise at +0x40)
    Object *follower;                                  // +0x2C
    float offsetTranslation[4];                        // +0x30
    float offsetRotation[4];                           // +0x40
};
} // namespace GraphicsStructures
