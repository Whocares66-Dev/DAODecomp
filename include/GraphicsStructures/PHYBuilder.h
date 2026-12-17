#pragma once
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "Multithreading/SynchSafePointer.h"

class Quaternion;

// The PHY file reader's builder interface: 78 slots, named by the address
// library; the matched overrides in PHYToXMLBuilder (and PHYToBlueprintBuilder)
// fix the signatures.
namespace ECBase
{
class ECString;
}
namespace Physics
{
class MemoryStream;
}
namespace GraphicsStructures
{
class ObjectBlueprint;
class PHYBuilder
{
  public:
    virtual ~PHYBuilder()
    {
    } // inline (the builders inline it); the out-of-line copy is 0x005ACEC0
    virtual void GetXml(ECBase::ECString *outWString) = 0;
    virtual Multithreading::SynchSafePointer<ObjectBlueprint> GetBlueprint() = 0;
    virtual void BeginRoot(const wchar_t *wideName) = 0;
    virtual void SetObjectVolume(float value) = 0;
    virtual void BeginNode(const ECBase::ECString &node) = 0;
    virtual void EndNode() = 0;
    virtual void BeginCollisionObject() = 0;
    virtual void SetCollisionObjectDensity(float density) = 0;
    virtual void SetCollisionObjectVolume(float volume) = 0;
    virtual void SetCollisionObjectType(int type) = 0;
    virtual void SetCollisionObjectCollisionGroup(unsigned int group) = 0;
    virtual void EndCollisionObject() = 0;
    virtual void BeginShape() = 0;
    virtual void SetShapeName(const wchar_t *target) = 0;
    virtual void SetShapeType(int shape) = 0;
    virtual void SetShapeAllowEmitterSpawn(bool allow) = 0;
    virtual void SetShapeFadeable(bool fadeable) = 0;
    virtual void SetShapeRadius(float radius) = 0;
    virtual void SetShapeHeight(float height) = 0;
    virtual void SetShapeBoxDimensions(float x, float y, float z) = 0;
    virtual void SetShapePose(const Math::Vector4f *position, const Quaternion *rotation) = 0;
    virtual void SetShapeCollisionMask(unsigned mask) = 0;
    virtual void SetShapePhysicsMaterialName(const wchar_t *wideName) = 0;
    virtual void SetShapeVolume(float volume) = 0;
    virtual void SetShapeCollisionGroup(unsigned int group) = 0;
    virtual void SetShapeMeshHeightFieldAxis(int axis) = 0;
    virtual void SetShapeMeshHeightFieldExtent(float extent) = 0;
    virtual void SetShapeCookedData(Physics::MemoryStream *cookedStream) = 0;
    virtual void AddShape() = 0;
    virtual void CancelShape() = 0;
    virtual void BeginJoint() = 0;
    virtual void SetJointType(int type) = 0;
    virtual void SetJointTarget(const wchar_t *target) = 0;
    virtual void SetJointLocalAnchors(const Vector3f *anchor1, const Vector3f *anchor2) = 0;
    virtual void SetJointLocalAxes(const Vector3f *axis1, const Vector3f *axis2) = 0;
    virtual void SetJointLocalNormals(const Vector3f *normal1, const Vector3f *normal2) = 0;
    virtual void SetJointMaxForce(float maxForce) = 0;
    virtual void SetJointMaxTorque(float torque) = 0;
    virtual void SetJointCollisionEnabled(bool enabled) = 0;
    virtual void AddJoint() = 0;
    virtual void CancelJoint() = 0;
    virtual void SetD6LinearMotion(int a, int b, int c) = 0;
    virtual void SetD6SwingMotion(int a, int b) = 0;
    virtual void SetD6TwistMotionOrDistanceFlags(unsigned int motion) = 0;
    virtual void SetD6LinearLimit(const Math::Vector4f &desc) = 0;
    virtual void SetD6SwingLimits(const Math::Vector4f &a, const Math::Vector4f &b) = 0;
    virtual void SetD6TwistLimits(const Math::Vector4f &a, const Math::Vector4f &b) = 0;
    virtual void SetD6DriveOrientation(const Quaternion &orientation) = 0;
    virtual void SetD6DrivePosition(const Math::Vector4f &position) = 0;
    virtual void SetD6Drive(unsigned int index, unsigned int driveType, float spring, float damping,
                            float forceLimit) = 0;
    virtual void SetD6DriveLinearVelocity(const Math::Vector4f &v) = 0;
    virtual void SetD6DriveAngularVelocity(const Math::Vector4f &v) = 0;
    virtual void SetD6Projection(unsigned int projectionMode, float distance, float angle) = 0;
    virtual void SetD6GearRatio(float gearRatio) = 0;
    virtual void SetD6Flags(int value) = 0;
    virtual void SetDistanceLimits(float a, float b) = 0;
    virtual void SetDistanceFlags(unsigned flags) = 0;
    virtual void SetDistanceSpring(const Math::Vector4f &param) = 0;
    virtual void SetPulleyPoints(const Vector3f *a, const Vector3f *b) = 0;
    virtual void SetPulleyDistance(float distance) = 0;
    virtual void SetPulleyStiffness(float v) = 0;
    virtual void SetPulleyRatio(float ratio) = 0;
    virtual void SetPulleyMotor(float velocityTarget, float maxForce, bool freeSpin) = 0;
    virtual void SetPulleyFlags(unsigned int flags) = 0;
    virtual void SetRevoluteLimits(const Vector3f *low, const Vector3f *high) = 0;
    virtual void SetRevoluteProjection(int mode, float a, float b) = 0;
    virtual void SetRevoluteSpring(const Math::Vector4f &param) = 0;
    virtual void SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin) = 0;
    virtual void SetRevoluteFlags(unsigned flags) = 0;
    virtual void SetSphericalSwingAxis(const Math::Vector4f &param) = 0;
    virtual void SetSphericalProjectionMode(float value, int mode) = 0;
    virtual void SetSphericalTwistLimits(const Vector3f *low, const Vector3f *high) = 0;
    virtual void SetSphericalSwingLimit(const Math::Vector4f &param) = 0;
    virtual void SetSphericalTwistSpring(const Math::Vector4f &param) = 0;
    virtual void SetSphericalSwingSpring(const Math::Vector4f &param) = 0;
    virtual void SetSphericalJointSpring(const Math::Vector4f &param) = 0;
    virtual void SetSphericalFlags(unsigned flags) = 0;
};
} // namespace GraphicsStructures
