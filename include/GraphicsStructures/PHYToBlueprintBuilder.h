#pragma once
#include <vector>
#include <string>
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "GraphicsStructures/PHYBuilder.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/CylindricalJointPrototype.h"
#include "Physics/D6JointPrototype.h"
#include "Physics/DistanceJointPrototype.h"
#include "Physics/FixedJointPrototype.h"
#include "Physics/PointInPlaneJointPrototype.h"
#include "Physics/PointOnLineJointPrototype.h"
#include "Physics/PrismaticJointPrototype.h"
#include "Physics/PulleyJointPrototype.h"
#include "Physics/RevoluteJointPrototype.h"
#include "Physics/SphericalJointPrototype.h"

namespace Physics
{
class CapsuleShapePrototype;
class MeshShapePrototype;
class ShapePrototype;
} // namespace Physics
namespace GraphicsStructures
{
class PHYToBlueprintBuilder : public PHYBuilder
{
  public:
    virtual ~PHYToBlueprintBuilder();                                         // slot 0, 0x005B01D0
    virtual void GetXml(ECBase::ECString *outWString);                        // override slot 1, matched, 0x005AED20
    virtual Multithreading::SynchSafePointer<ObjectBlueprint> GetBlueprint(); // override slot 2, matched, 0x0057F3F0
    virtual void BeginRoot(const wchar_t *wideName);                          // override slot 3, matched, 0x005B04A0
    virtual void SetObjectVolume(float value);                                // override slot 4, matched, 0x005AF520
    virtual void BeginNode(const ECBase::ECString &name);                     // override slot 5, matched, 0x005B01F0
    virtual void EndNode();                                                   // override slot 6, matched, 0x005B0370
    virtual void BeginCollisionObject();                                      // override slot 7, matched, 0x005AED30
    virtual void SetCollisionObjectDensity(float density);                    // override slot 8, matched, 0x005AF540
    virtual void SetCollisionObjectVolume(float volume);                      // override slot 9, matched, 0x005AF550
    virtual void SetCollisionObjectType(int type);                            // override slot 10, matched, 0x005AF560
    virtual void SetCollisionObjectCollisionGroup(unsigned int group);        // override slot 11, matched, 0x005AF570
    virtual void EndCollisionObject();                                        // override slot 12, matched, 0x005B00D0
    virtual void BeginShape();                                                // override slot 13, matched, 0x005AEDB0
    virtual void SetShapeName(const wchar_t *wideName);                       // override slot 14, matched, 0x005AF580
    virtual void SetShapeType(int type);                                      // override slot 15, matched, 0x005AF600
    virtual void SetShapeAllowEmitterSpawn(bool allow);                       // override slot 16, matched, 0x005AF730
    virtual void SetShapeFadeable(bool fadeable); /* override slot 17, not yet matched, named after
                                                     GraphicsStructures::PHYToXMLBuilder::SetShapeFadeable */
    virtual void SetShapeRadius(float radius);    // override slot 18, matched, 0x005AF750
    virtual void SetShapeHeight(float height);    // override slot 19, matched, 0x005AF7E0
    virtual void SetShapeBoxDimensions(float x, float y,
                                       float z); // override slot 20, matched, 0x005AF860
    virtual void SetShapePose(const Math::Vector4f *position,
                              const Quaternion *rotation);                   // override slot 21, matched, 0x005AEDC0
    virtual void SetShapeCollisionMask(unsigned int maskBits0);              // override slot 22, matched, 0x005AF8A0
    virtual void SetShapePhysicsMaterialName(const wchar_t *wideName);       // override slot 23, matched, 0x005AF8C0
    virtual void SetShapeVolume(float volume);                               // override slot 24, matched, 0x005AF940
    virtual void SetShapeCollisionGroup(unsigned int group);                 // override slot 25, matched, 0x005AF960
    virtual void SetShapeMeshHeightFieldAxis(int axis);                      // override slot 26, matched, 0x005AF980
    virtual void SetShapeMeshHeightFieldExtent(float extent);                // override slot 27, matched, 0x005AF9B0
    virtual void SetShapeCookedData(Physics::MemoryStream *cookedStream);    // override slot 28, matched, 0x005AEDD0
    virtual void AddShape();                                                 // override slot 29, matched, 0x005AEE20
    virtual void CancelShape();                                              // override slot 30, matched, 0x005AEE40
    virtual void BeginJoint();                                               // override slot 31, matched, 0x005AEE70
    virtual void SetJointType(int type);                                     // override slot 32, matched, 0x005AF9D0
    virtual void SetJointTarget(const wchar_t *wideTarget);                  // override slot 33, matched, 0x005AFC30
    virtual void SetJointLocalAnchors(const Vector3f *anchorA,
                                      const Vector3f *anchorB);              // override slot 34, matched, 0x005AFC50
    virtual void SetJointLocalAxes(const Vector3f *axisA,
                                   const Vector3f *axisB);                   // override slot 35, matched, 0x005AFC80
    virtual void SetJointLocalNormals(const Vector3f *normalA,
                                      const Vector3f *normalB);              // override slot 36, matched, 0x005AFCB0
    virtual void SetJointMaxForce(float maxForce);                           // override slot 37, matched, 0x005AFCE0
    virtual void SetJointMaxTorque(float torque);                            // override slot 38, matched, 0x005AFD00
    virtual void SetJointCollisionEnabled(bool enabled);                     // override slot 39, matched, 0x005AFD20
    virtual void AddJoint();                                                 // override slot 40, matched, 0x005AEE80
    virtual void CancelJoint();                                              // override slot 41, matched, 0x005AEEA0
    virtual void SetD6LinearMotion(int a, int b,
                                   int c); // override slot 42, matched, 0x005AEED0
    virtual void SetD6SwingMotion(int a,
                                  int b);                              // override slot 43, matched, 0x005AEF00
    virtual void SetD6TwistMotionOrDistanceFlags(unsigned int motion); // override slot 44, matched, 0x005AEF30
    virtual void SetD6LinearLimit(const Math::Vector4f &desc);         // override slot 45, matched, 0x005AFE90
    virtual void SetD6SwingLimits(const Math::Vector4f &a,
                                  const Math::Vector4f &b); // override slot 46, matched, 0x005AFEB0
    virtual void SetD6TwistLimits(const Math::Vector4f &a,
                                  const Math::Vector4f &b);            // override slot 47, matched, 0x005AFEF0
    virtual void SetD6DriveOrientation(const Quaternion &orientation); // override slot 48, matched, 0x005AFD40
    virtual void SetD6DrivePosition(const Math::Vector4f &position);   // override slot 49, matched, 0x005AFD80
    virtual void SetD6Drive(unsigned int index, unsigned int driveType, float spring, float damping,
                            float forceLimit);                       // override slot 50, matched, 0x005AEF50
    virtual void SetD6DriveLinearVelocity(const Math::Vector4f &v);  // override slot 51, matched, 0x005AFDA0
    virtual void SetD6DriveAngularVelocity(const Math::Vector4f &v); // override slot 52, matched, 0x005AFDC0
    virtual void SetD6Projection(unsigned int projectionMode, float distance,
                                 float angle);        // override slot 53, matched, 0x005AEFD0
    virtual void SetD6GearRatio(float gearRatio);     // override slot 54, matched, 0x005AF000
    virtual void SetD6Flags(int value);               // override slot 55, matched, 0x005AF020
    virtual void SetDistanceLimits(float a, float b); // override slot 56, matched, 0x005AF040
    virtual void SetDistanceFlags(unsigned int flags);
    virtual void SetDistanceSpring(const Math::Vector4f &desc);         // override slot 58, matched, 0x005AFF30
    virtual void SetPulleyPoints(const Vector3f *a, const Vector3f *b); // override slot 59, matched, 0x005AFDE0
    virtual void SetPulleyDistance(float distance);                     // override slot 60, matched, 0x005AF070
    virtual void SetPulleyStiffness(float v);                           // override slot 61, matched, 0x005AF090
    virtual void SetPulleyRatio(float ratio);                           // override slot 62, matched, 0x005AF0B0
    virtual void SetPulleyMotor(float velocityTarget, float maxForce,
                                bool freeSpin);                                // override slot 63, matched, 0x005AF0D0
    virtual void SetPulleyFlags(unsigned int flags);                           // override slot 64, matched, 0x005AF100
    virtual void SetRevoluteLimits(const Vector3f *low, const Vector3f *high); // override slot 65, matched, 0x005AFF50
    virtual void SetRevoluteProjection(int mode, float a,
                                       float b);                // override slot 66, matched, 0x005AF120
    virtual void SetRevoluteSpring(const Math::Vector4f &desc); // override slot 67, matched, 0x005AFF90
    virtual void SetRevoluteMotor(float velocityTarget, float maxForce,
                                  bool freeSpin);                   // override slot 68, matched, 0x005AF150
    virtual void SetRevoluteFlags(unsigned flags);                  // override slot 69, matched, 0x005AF180
    virtual void SetSphericalSwingAxis(const Math::Vector4f &axis); // override slot 70, matched, 0x005AFE20
    virtual void SetSphericalProjectionMode(float value,
                                            int mode); // override slot 71, matched, 0x005AF1A0
    virtual void SetSphericalTwistLimits(const Vector3f *low,
                                         const Vector3f *high);       // override slot 72, matched, 0x005AFFB0
    virtual void SetSphericalSwingLimit(const Math::Vector4f &desc);  // override slot 73, matched, 0x005AFFF0
    virtual void SetSphericalTwistSpring(const Math::Vector4f &desc); // override slot 74, matched, 0x005B0010
    virtual void SetSphericalSwingSpring(const Math::Vector4f &desc); // override slot 75, matched, 0x005B0030
    virtual void SetSphericalJointSpring(const Math::Vector4f &desc); // override slot 76, matched, 0x005B0050
    virtual void SetSphericalFlags(unsigned flags);                   // override slot 77, matched, 0x005AF1D0

    PHYToBlueprintBuilder();
    void SetBlueprint(Multithreading::SynchSafePointer<ObjectBlueprint> bp);
    Multithreading::SynchSafePointer<ObjectBlueprint> data; // +4, 8 bytes
    ECBase::ECDynArray<ObjectNodeBlueprint *> list;         // +C, 16 bytes
    Physics::RigidBodyPrototype *rigidBody;
    Physics::ShapePrototype *shape;
    int shapeType;
    Physics::JointPrototype *joint;
    int jointType;

  private:
    // The loader selects the prototype type before calling its setters. Each setter checks the active pointer.
    inline Physics::D6JointPrototype &GetD6Joint();
    inline Physics::DistanceJointPrototype &GetDistanceJoint();
    inline Physics::PulleyJointPrototype &GetPulleyJoint();
    inline Physics::RevoluteJointPrototype &GetRevoluteJoint();
    inline Physics::SphericalJointPrototype &GetSphericalJoint();
    inline Physics::CapsuleShapePrototype &GetCapsuleShape();
    inline Physics::MeshShapePrototype &GetMeshShape();

    void CopyJointLimitSoftDesc(Physics::D6JointPrototype::SoftLimit &dest, const Math::Vector4f &src);
    void CopyJointSpringDesc(Vector3 &dest, const Math::Vector4f &src);
    void CopyJointSpringDesc(Physics::RevoluteJointPrototype::Limit &dest, const Vector3f &src);
    void CopyJointSpringDesc(Physics::SphericalJointPrototype::Limit &dest, const Vector3f &src);
    void CopyJointSpringDesc(Physics::SphericalJointPrototype::Limit &dest, const Math::Vector4f &src);
    void CopyJointSpringDesc(Physics::SphericalJointPrototype::Spring &dest, const Math::Vector4f &src);
};
} // namespace GraphicsStructures
