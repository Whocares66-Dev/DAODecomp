#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <msxml.h>
#include <xmmintrin.h>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/PHYBuilder.h"

// Out-of-line vector / ECDynArray / PoolString instantiations called by
// PHYToXMLBuilder: ECDynArray<void*>: ctor 0x0040D610, _Tidy 0x0046C760,
// push_back 0x0049D170, resize 0x005AE960 PoolString::resize: 0x004C3F90
template <> ECBase::ECDynArray<void *>::ECDynArray(unsigned int);
template <> __declspec(nothrow) void std::vector<void *>::_Tidy();
template <> inline ECBase::ECDynArray<void *>::~ECDynArray()
{
}
template <> void std::vector<void *>::push_back(void *const &);
template <> void std::vector<void *>::resize(std::vector<void *>::size_type);
template <> void ECBase::PoolString::resize(ECBase::PoolString::size_type);

namespace GraphicsStructures
{
class PHYToXMLBuilder : public GraphicsStructures::PHYBuilder
{
  public:
    virtual ~PHYToXMLBuilder();                                               // slot 0, 0x005AE940
    virtual void GetXml(ECBase::ECString *outWString);                        // override slot 1, matched, 0x005ACD50
    virtual Multithreading::SynchSafePointer<ObjectBlueprint> GetBlueprint(); // override slot 2, matched, 0x005AED00
    virtual void BeginRoot(void *wideName);               /* override slot 3, not yet matched, named after
                                                             GraphicsStructures::PHYToBlueprintBuilder::BeginRoot */
    virtual void SetObjectVolume(float value);            /* override slot 4, not yet matched, named after
                                                             GraphicsStructures::PHYToBlueprintBuilder::SetObjectVolume
                                                           */
    virtual void BeginNode(const ECBase::ECString &node); // override slot 5, matched, 0x005AEAD0
    virtual void EndNode();                               // override slot 6, matched, 0x005AEB60
    virtual void BeginCollisionObject();                  // override slot 7, matched, 0x005AEB70
    virtual void SetCollisionObjectDensity(
        float density); /* override slot 8, not yet matched, named after
                           GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectDensity
                         */
    virtual void SetCollisionObjectVolume(
        float volume);                             /* override slot 9, not yet matched, named after
                                                      GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectVolume
                                                    */
    virtual void SetCollisionObjectType(int type); // override slot 10, matched, 0x005AD000
    virtual void SetCollisionObjectCollisionGroup(
        unsigned int group); /* override slot 11, not yet matched, named after
                                GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectCollisionGroup
                              */
    virtual void EndCollisionObject()
    {
        PopNode();
    }
    virtual void BeginShape();                          // override slot 13, matched, 0x005AEBE0
    virtual void SetShapeName(void *target);            // override slot 14, matched, 0x005AD110
    virtual void SetShapeType(int shape);               // override slot 15, matched, 0x005AD170
    virtual void SetShapeAllowEmitterSpawn(bool allow); // override slot 16, matched, 0x005AD220
    virtual void SetShapeFadeable(bool fadeable);       // override slot 17, matched, 0x005AD290
    virtual void SetShapeRadius(float radius);          // override slot 18, matched, 0x005AD300
    virtual void SetShapeHeight(float height);          // override slot 19, matched, 0x005AD390
    virtual void SetShapeBoxDimensions(float x, float y,
                                       float z); // override slot 20, matched, 0x005AD430
    virtual void SetShapePose(void *param_1,
                              void *param_2);          // override slot 21, matched, 0x005AD580
    virtual void SetShapeCollisionMask(unsigned mask); // override slot 22, matched, 0x005AD630
    virtual void SetShapePhysicsMaterialName(
        void *wideName);                       /* override slot 23, not yet matched, named after
                                                  GraphicsStructures::PHYToBlueprintBuilder::SetShapePhysicsMaterialName
                                                */
    virtual void SetShapeVolume(float volume); /* override slot 24, not yet matched, named after
                                                  GraphicsStructures::PHYToBlueprintBuilder::SetShapeVolume
                                                */
    virtual void SetShapeCollisionGroup(
        unsigned int group); /* override slot 25, not yet matched, named after
                                GraphicsStructures::PHYToBlueprintBuilder::SetShapeCollisionGroup
                              */
    virtual void SetShapeMeshHeightFieldAxis(
        int axis); /* override slot 26, not yet matched, named after
                      GraphicsStructures::PHYToBlueprintBuilder::SetShapeMeshHeightFieldAxis
                    */
    virtual void SetShapeMeshHeightFieldExtent(
        float extent);                                   /* override slot 27, not yet matched, named after
                                                            GraphicsStructures::PHYToBlueprintBuilder::SetShapeMeshHeightFieldExtent
                                                          */
    virtual void SetShapeCookedData(void *cookedStream); /* override slot 28, not yet matched */
    virtual void AddShape();                             // override slot 29, matched, 0x005AEC60
    virtual void CancelShape()
    {
        shapeType = -1;
        PopNode();
    }
    virtual void BeginJoint();                 // override slot 31, matched, 0x005AEC70
    virtual void SetJointType(int type);       // override slot 32, matched, 0x005ADE50
    virtual void SetJointTarget(void *target); // override slot 33, matched, 0x005ADF30
    virtual void SetJointLocalAnchors(void *param_1,
                                      void *param_2); // override slot 34, matched, 0x005ADF90
    virtual void SetJointLocalAxes(void *a, void *b); // override slot 35, matched, 0x005AE040
    virtual void SetJointLocalNormals(void *param_1,
                                      void *param_2);    // override slot 36, matched, 0x005AE0F0
    virtual void SetJointMaxForce(float maxForce);       /* override slot 37, not yet matched, named after
                                                            GraphicsStructures::PHYToBlueprintBuilder::SetJointMaxForce
                                                          */
    virtual void SetJointMaxTorque(float torque);        /* override slot 38, not yet matched, named after
                                                            GraphicsStructures::PHYToBlueprintBuilder::SetJointMaxTorque
                                                          */
    virtual void SetJointCollisionEnabled(bool enabled); // override slot 39, matched, 0x005AE1A0
    virtual void AddJoint();                             // override slot 40, matched, 0x005AECF0
    virtual void CancelJoint()
    {
        jointType = -1;
        PopNode();
    }
    virtual void SetD6LinearMotion(int a, int b,
                                   int c);       /* override slot 42, not yet matched, named after
                                                    GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearMotion */
    virtual void SetD6SwingMotion(int a, int b); /* override slot 43, not yet matched, named after
                                                    GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingMotion */
    virtual void SetD6TwistMotionOrDistanceFlags(
        unsigned int motion);                                  /* override slot 44, not yet matched, named after
                                                                  GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistMotionOrDistanceFlags
                                                                */
    virtual void SetD6LinearLimit(const Math::Vector4f &desc); /* override slot 45, not yet matched, named after
                                                   GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearLimit
                                                 */
    virtual void SetD6SwingLimits(float *a, float *b);         /* override slot 46, not yet matched, named after
                                                                  GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingLimits */
    virtual void SetD6TwistLimits(float *a, float *b);         /* override slot 47, not yet matched, named after
                                                                  GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistLimits */
    virtual void SetD6DriveOrientation(
        const Quaternion &orientation); /* override slot 48, not yet matched, named after
                                      GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveOrientation
                                    */
    virtual void SetD6DrivePosition(
        const Math::Vector4f &position); /* override slot 49, not yet matched, named after
                                    GraphicsStructures::PHYToBlueprintBuilder::SetD6DrivePosition
                                  */
    virtual void SetD6Drive(unsigned int index, unsigned int driveType, float spring, float damping,
                            float forceLimit); /* override slot 50, not yet matched, named after
                                                  GraphicsStructures::PHYToBlueprintBuilder::SetD6Drive
                                                */
    virtual void SetD6DriveLinearVelocity(
        const Math::Vector4f &v); /* override slot 51, not yet matched, named after
                             GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveLinearVelocity
                           */
    virtual void SetD6DriveAngularVelocity(
        const Math::Vector4f &v); /* override slot 52, not yet matched, named after
                             GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveAngularVelocity
                           */
    virtual void SetD6Projection(unsigned int projectionMode, float distance,
                                 float angle);                   /* override slot 53, not yet matched, named after
                                                                    GraphicsStructures::PHYToBlueprintBuilder::SetD6Projection
                                                                  */
    virtual void SetD6GearRatio(float gearRatio);                /* override slot 54, not yet matched, named after
                                                                    GraphicsStructures::PHYToBlueprintBuilder::SetD6GearRatio
                                                                  */
    virtual void SetD6Flags(int value);                          /* override slot 55, not yet matched, named after
                                                                    GraphicsStructures::PHYToBlueprintBuilder::SetD6Flags */
    virtual void SetDistanceLimits(float a, float b);            // override slot 56, matched, 0x005AE230
    virtual void SetDistanceFlags(unsigned flags);               // override slot 57, matched, 0x005AE330
    virtual void SetDistanceSpring(const Math::Vector4f &param); // override slot 58, matched, 0x005AE3D0
    virtual void SetPulleyPoints(const __m128 *a,
                                 const __m128 *b);  /* override slot 59, not yet matched, named after
                                                       GraphicsStructures::PHYToBlueprintBuilder::SetPulleyPoints */
    virtual void SetPulleyDistance(float distance); /* override slot 60, not yet matched, named after
                                                       GraphicsStructures::PHYToBlueprintBuilder::SetPulleyDistance
                                                     */
    virtual void SetPulleyStiffness(float v);       /* override slot 61, not yet matched, named after
                                                       GraphicsStructures::PHYToBlueprintBuilder::SetPulleyStiffness
                                                     */
    virtual void SetPulleyRatio(float ratio);       /* override slot 62, not yet matched, named after
                                                       GraphicsStructures::PHYToBlueprintBuilder::SetPulleyRatio
                                                     */
    virtual void SetPulleyMotor(float velocityTarget, float maxForce,
                                bool freeSpin);      /* override slot 63, not yet matched, named after
                                                        GraphicsStructures::PHYToBlueprintBuilder::SetPulleyMotor
                                                      */
    virtual void SetPulleyFlags(unsigned int flags); /* override slot 64, not yet matched, named after
                                                        GraphicsStructures::PHYToBlueprintBuilder::SetPulleyFlags
                                                      */
    virtual void SetRevoluteLimits(float *a,
                                   float *b); // override slot 65, matched, 0x005AE430
    virtual void SetRevoluteProjection(int mode, float a,
                                       float b);                 /* override slot 66, not yet matched, named after
                                                                    GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteProjection
                                                                  */
    virtual void SetRevoluteSpring(const Math::Vector4f &param); // override slot 67, matched, 0x005AE4E0
    virtual void SetRevoluteMotor(float velocityTarget, float maxForce,
                                  bool freeSpin);                    // override slot 68, matched, 0x005AE540
    virtual void SetRevoluteFlags(unsigned flags);                   // override slot 69, matched, 0x005AE5E0
    virtual void SetSphericalSwingAxis(const Math::Vector4f &param); // override slot 70, matched, 0x005AE680
    virtual void SetSphericalProjectionMode(
        float value, int mode); /* override slot 71, not yet matched, named after
                                   GraphicsStructures::PHYToBlueprintBuilder::SetSphericalProjectionMode
                                 */
    virtual void SetSphericalTwistLimits(float *a,
                                         float *b);                    // override slot 72, matched, 0x005AE6E0
    virtual void SetSphericalSwingLimit(const Math::Vector4f &param);  // override slot 73, matched, 0x005AE790
    virtual void SetSphericalTwistSpring(const Math::Vector4f &param); // override slot 74, matched, 0x005AE7F0
    virtual void SetSphericalSwingSpring(const Math::Vector4f &param); // override slot 75, matched, 0x005AE850
    virtual void SetSphericalJointSpring(
        const Math::Vector4f &param);               /* override slot 76, not yet matched, named after
                                       GraphicsStructures::PHYToBlueprintBuilder::SetSphericalJointSpring
                                     */
    virtual void SetSphericalFlags(unsigned flags); // override slot 77, matched, 0x005AE8B0
    __declspec(noalias) __declspec(noinline) bool CreateElement(void *document, void *parent, void *name,
                                                                void **outElement);
    __declspec(noinline) bool SetAttribute(void *element, void *name, void *value);
    __declspec(noinline) void *FormatVec3(void *v);
    __declspec(noinline) void *FormatVec4(void *v);
    __declspec(noinline) void PushNode(void *element);
    __declspec(noinline) int PopNode();
    PHYToXMLBuilder();
    IXMLDOMDocument *obj4;             // +0x4 own, 6 files; also: IXMLDOMDocument* obj4 (own,
                                       // 1 files), PHYObj* obj4 (own, 1 files)
    ECBase::ECDynArray<void *> nodes8; // +0x8 own, 16 files [width from tsv]
    int shapeType;                     // +0x18
    int jointType;                     // +0x1C
    ECBase::ECString str20;            // +0x20 own, 4 files [width from tsv]; also: std::wstring str20
                                       // (own, 2 files), ? str20 (own, 2 files)
};
} // namespace GraphicsStructures
