#pragma once
#include <xmmintrin.h>
#include <vector>
#include <string>
#include <ResourceHandle.h>
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    basic_string(const wchar_t*);
    ~basic_string();
    basic_string& operator=(const basic_string&);
    int find(const wchar_t*, unsigned int);
    basic_string operator+(const wchar_t*) const;
    unsigned unk0; wchar_t buffer[8]; unsigned size, capacity;
};
}
// Reconciled declarations: existing physics headers redefine each other's
// shared classes; the PHYBuilder header still uses untyped slot placeholders.
namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void*);
    SynchSafePointer(const SynchSafePointer&);
    ~SynchSafePointer() { Release(); }
    void Release();
    void* ptr; int unk4;
};
}
namespace ECBase {
class ECString {
public:
    std::wstring text;
    bool operator==(const ECString&);
    void Assign(void*);
    bool FUN_004C0E80(void*);
};
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& At(unsigned i) {
        if (i < this->size()) return (*this)[i];
        return s_default;
    }
};
}
namespace std {
// The constructor, resize and push_back declarations are independently proven.
template<> class vector<unsigned int> {
public:
    vector(unsigned int);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int);
    void push_back(unsigned int);
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    int proxy; unsigned int* first; unsigned int* last; unsigned int* end;
};
}
namespace General {
class SafePointer { public: void Assign(void*); void* ptr; };
}
namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    int pad0[0xc0/4]; ECBase::ECString name; int padDC[0x1c/4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
};
class ObjectNodeMeshBlueprint : public ObjectNodeBlueprint {
public: ObjectNodeMeshBlueprint(); int pad108[0xc8/4];
};
class ObjectBlueprint { public: ObjectBlueprint(int); int pad[0x58]; };
struct VolumeHolder { int pad[0x40]; float volume; };
}
struct __declspec(align(16)) Vec4 { float x,y,z,w; };
namespace GraphicsStructures { struct __declspec(align(16)) Vec4f { float x,y,z,w; }; }
namespace Physics {
class RigidBodyPrototype {
public:
    RigidBodyPrototype(); void AddJoint(void*);
    int pad[0x50/4]; int unk50,unk54; float density,volume;
    unsigned unk60; int pad64[(0x80-0x64)/4];
};
class ShapePrototype {
public:
    int unk0;
    void SetPose(int,int);
    int unk4; std::wstring name; int pad24[3]; Vec4 v30;
    int pad40[0x30/4]; bool flag70,flag71; short pad72;
    std::wstring materialName; int pad90[0x40/4];
    unsigned collisionMask,collisionGroup; float volume; bool allowEmitterSpawn;
};
class BoxShapePrototype { public: BoxShapePrototype(); int pad[0xf0/4]; };
class CapsuleShapePrototype { public: CapsuleShapePrototype(); int pad[0xf0/4]; };
class SphereShapePrototype { public: SphereShapePrototype(); int pad[0xf0/4]; };
class MeshShapePrototype { public: MeshShapePrototype(); void SetMesh(void*); void SetMesh(const void*); int pad[0x110/4]; };
class ConvexShapePrototype { public: ConvexShapePrototype(); int pad[0x110/4]; };
class CylindricalJointPrototype { public: CylindricalJointPrototype(); int pad[0xa0/4]; };
class D6JointPrototype { public: D6JointPrototype(); int pad[0x1d0/4]; };
class DistanceJointPrototype { public: DistanceJointPrototype(); int pad[0xc0/4]; };
class FixedJointPrototype { public: FixedJointPrototype(); int pad[0xa0/4]; };
class PointInPlaneJointPrototype { public: PointInPlaneJointPrototype(); int pad[0xa0/4]; };
class PointOnLineJointPrototype { public: PointOnLineJointPrototype(); int pad[0xa0/4]; };
class PrismaticJointPrototype { public: PrismaticJointPrototype(); int pad[0xa0/4]; };
class PulleyJointPrototype { public: PulleyJointPrototype(); int pad[0xe0/4]; };
class RevoluteJointPrototype { public: RevoluteJointPrototype(); int pad[0xe0/4]; };
class SphericalJointPrototype { public: SphericalJointPrototype(); int pad[0x110/4]; };

}
class ShapeData {
public:
    int unk0;
    int unk4; std::wstring name; int pad24[3]; Vec4 v30;
    int pad40[0x30/4]; bool flag70,flag71; short pad72;
    std::wstring materialName; int pad90[0x50/4];
    union { float radius; float field0xe0; };
    union { float height; float unkE4; };
    int padE8[7]; float unk104; int unk108; bool unk10C;
};
typedef ShapeData PHYShapeTarget;
struct PHYBlueprintJointData { int pad[0x50/4]; __m128 localAnchorA,localAnchorB; };
struct PHYToBlueprintBuilderData { int pad[0x170/4]; __m128 d6Position; };
struct PHYD6Drive { int pad[0x1a0/4]; __m128 angularVelocity; };
namespace GraphicsStructures {
struct PHYToBlueprintData {
    int unk0;
    int pad4[0x70/4-1]; float maxForce,maxTorque;
    unsigned char unk78; char pad79[3]; ECBase::ECString target;
    int pad98[2];
    union { int unkA0; float distanceMax; };
    union { int unkA4; float distanceMin; };
    int unkA8,unkAC;
    union { int unkB0; float sphericalProjection; };
    unsigned d6TwistFlags;
    float revoluteVelocityTarget,revoluteMaxForce;
    union { bool revoluteFreeSpin; float pulleyDistance; };
    float pulleyStiffness,pulleyRatio; unsigned pulleyFlags;
    union { float velocityTarget; float projectionA; };
    union { float maxForceMotor; float projectionB; };
    union { bool freeSpin; int revoluteFlags; };
    int projectionModeRevolute; int padE0[8]; int unk100;
    int pad104[(0x170-0x104)/4]; __m128 d6Position;
    float d6Orientation[4]; __m128 d6LinearVelocity,angularVelocity;
    unsigned projectionMode; float distance,angle,gearRatio;
    int unk1C0; int sphericalFlags;
};
class PHYBuilder {
public:
    virtual ~PHYBuilder() {}  // slot 0, 0x005B01D0
    virtual void GetXml(void* outWString);
    virtual Multithreading::SynchSafePointer GetBlueprint();
    virtual void BeginRoot(void* wideName);
    virtual void SetObjectVolume(float value);
    virtual void BeginNode(const ECBase::ECString& name);
    virtual void EndNode();
    virtual void BeginCollisionObject();
    virtual void SetCollisionObjectDensity(float density);
    virtual void SetCollisionObjectVolume(float volume);
    virtual void SetCollisionObjectType(int type);
    virtual void SetCollisionObjectCollisionGroup(unsigned int group);
    virtual /*?*/ void EndCollisionObject(/* signature not read: see the disassembly */);
    virtual void BeginShape();
    virtual void SetShapeName(void* wideName);
    virtual void SetShapeType(int type);
    virtual void SetShapeAllowEmitterSpawn(bool allow);
    virtual void SetShapeFadeable(bool fadeable);
    virtual void SetShapeRadius(float radius);
    virtual void SetShapeHeight(float height);
    virtual void SetShapeBoxDimensions(float x, float y, float z);
    virtual void SetShapePose(int a, int b);
    virtual void SetShapeCollisionMask(unsigned int maskBits0);
    virtual void SetShapePhysicsMaterialName(void* wideName);
    virtual void SetShapeVolume(float volume);
    virtual void SetShapeCollisionGroup(unsigned int group);
    virtual void SetShapeMeshHeightFieldAxis(int axis);
    virtual void SetShapeMeshHeightFieldExtent(float extent);
    virtual void SetShapeCookedData(void* cookedStream);
    virtual void AddShape();
    virtual void CancelShape();
    virtual void BeginJoint();
    virtual void SetJointType(int type);
    virtual void SetJointTarget(void* wideTarget);
    virtual void SetJointLocalAnchors(const __m128* a, const __m128* b);
    virtual void SetJointLocalAxes(const __m128* a, const __m128* b);
    virtual void SetJointLocalNormals(__m128* a, __m128* b);
    virtual void SetJointMaxForce(float maxForce);
    virtual void SetJointMaxTorque(float torque);
    virtual void SetJointCollisionEnabled(bool enabled);
    virtual void AddJoint();
    virtual void CancelJoint();
    virtual void SetD6LinearMotion(int a, int b, int c);
    virtual void SetD6SwingMotion(int a, int b);
    virtual void SetD6TwistMotionOrDistanceFlags(unsigned int motion);
    virtual /*?*/ void SetD6LinearLimit(/* signature not read: see the disassembly */);
    virtual void SetD6SwingLimits(float* a, float* b);
    virtual void SetD6TwistLimits(float* a, float* b);
    virtual void SetD6DriveOrientation(const float* orientation);
    virtual void SetD6DrivePosition(const __m128* position);
    virtual void SetD6Drive(unsigned int index, unsigned int driveType, float spring, float damping, float forceLimit);
    virtual void SetD6DriveLinearVelocity(const __m128& v);
    virtual void SetD6DriveAngularVelocity(const __m128* v);
    virtual void SetD6Projection(unsigned int projectionMode, float distance, float angle);
    virtual void SetD6GearRatio(float gearRatio);
    virtual void SetD6Flags(int value);
    virtual void SetDistanceLimits(float a, float b);
    virtual void SetDistanceFlags(unsigned int flags);
    virtual /*?*/ void SetDistanceSpring(/* signature not read: see the disassembly */);
    virtual void SetPulleyPoints(const __m128* a, const __m128* b);
    virtual void SetPulleyDistance(float distance);
    virtual void SetPulleyStiffness(float v);
    virtual void SetPulleyRatio(float ratio);
    virtual void SetPulleyMotor(float velocityTarget, float maxForce, bool freeSpin);
    virtual void SetPulleyFlags(unsigned int flags);
    virtual void SetRevoluteLimits(float* a, float* b);
    virtual void SetRevoluteProjection(int mode, float a, float b);
    virtual /*?*/ void SetRevoluteSpring(/* signature not read: see the disassembly */);
    virtual void SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin);
    virtual void SetRevoluteFlags(int flags);
    virtual void SetSphericalSwingAxis(void* axis);
    virtual void SetSphericalProjectionMode(float value, int mode);
    virtual void SetSphericalTwistLimits(float* a, float* b);
    virtual /*?*/ void SetSphericalSwingLimit(/* signature not read: see the disassembly */);
    virtual /*?*/ void SetSphericalTwistSpring(/* signature not read: see the disassembly */);
    virtual /*?*/ void SetSphericalSwingSpring(/* signature not read: see the disassembly */);
    virtual /*?*/ void SetSphericalJointSpring(/* signature not read: see the disassembly */);
    virtual void SetSphericalFlags(int flags);
};
class PHYToBlueprintBuilder : public PHYBuilder {
public:
    virtual ~PHYToBlueprintBuilder();  // slot 0, 0x005B01D0
    virtual void GetXml(void* outWString);  // override slot 1, matched, 0x005AED20
    virtual Multithreading::SynchSafePointer GetBlueprint();  // override slot 2, matched, 0x0057F3F0
    virtual void BeginRoot(void* wideName);  // override slot 3, matched, 0x005B04A0
    virtual void SetObjectVolume(float value);  // override slot 4, matched, 0x005AF520
    virtual void BeginNode(const ECBase::ECString& name);  // override slot 5, matched, 0x005B01F0
    virtual void EndNode();  // override slot 6, matched, 0x005B0370
    virtual void BeginCollisionObject();  // override slot 7, matched, 0x005AED30
    virtual void SetCollisionObjectDensity(float density);  // override slot 8, matched, 0x005AF540
    virtual void SetCollisionObjectVolume(float volume);  // override slot 9, matched, 0x005AF550
    virtual void SetCollisionObjectType(int type);  // override slot 10, matched, 0x005AF560
    virtual void SetCollisionObjectCollisionGroup(unsigned int group);  // override slot 11, matched, 0x005AF570
    virtual /*?*/ void EndCollisionObject(/* signature not read: see the disassembly */);  /* override slot 12, not yet matched */
    virtual void BeginShape();  // override slot 13, matched, 0x005AEDB0
    virtual void SetShapeName(void* wideName);  // override slot 14, matched, 0x005AF580
    virtual void SetShapeType(int type);  // override slot 15, matched, 0x005AF600
    virtual void SetShapeAllowEmitterSpawn(bool allow);  // override slot 16, matched, 0x005AF730
    virtual void SetShapeFadeable(bool fadeable);  /* override slot 17, not yet matched, named after GraphicsStructures::PHYToXMLBuilder::SetShapeFadeable */
    virtual void SetShapeRadius(float radius);  // override slot 18, matched, 0x005AF750
    virtual void SetShapeHeight(float height);  // override slot 19, matched, 0x005AF7E0
    virtual void SetShapeBoxDimensions(float x, float y, float z);  // override slot 20, matched, 0x005AF860
    virtual void SetShapePose(int a, int b);  // override slot 21, matched, 0x005AEDC0
    virtual void SetShapeCollisionMask(unsigned int maskBits0);  // override slot 22, matched, 0x005AF8A0
    virtual void SetShapePhysicsMaterialName(void* wideName);  // override slot 23, matched, 0x005AF8C0
    virtual void SetShapeVolume(float volume);  // override slot 24, matched, 0x005AF940
    virtual void SetShapeCollisionGroup(unsigned int group);  // override slot 25, matched, 0x005AF960
    virtual void SetShapeMeshHeightFieldAxis(int axis);  // override slot 26, matched, 0x005AF980
    virtual void SetShapeMeshHeightFieldExtent(float extent);  // override slot 27, matched, 0x005AF9B0
    virtual void SetShapeCookedData(void* cookedStream);  // override slot 28, matched, 0x005AEDD0
    virtual void AddShape();  // override slot 29, matched, 0x005AEE20
    virtual void CancelShape();  // override slot 30, matched, 0x005AEE40
    virtual void BeginJoint();  // override slot 31, matched, 0x005AEE70
    virtual void SetJointType(int type);  // override slot 32, matched, 0x005AF9D0
    virtual void SetJointTarget(void* wideTarget);  // override slot 33, matched, 0x005AFC30
    virtual void SetJointLocalAnchors(const __m128* a, const __m128* b);  // override slot 34, matched, 0x005AFC50
    virtual void SetJointLocalAxes(const __m128* a, const __m128* b);  // override slot 35, matched, 0x005AFC80
    virtual void SetJointLocalNormals(__m128* a, __m128* b);  // override slot 36, matched, 0x005AFCB0
    virtual void SetJointMaxForce(float maxForce);  // override slot 37, matched, 0x005AFCE0
    virtual void SetJointMaxTorque(float torque);  // override slot 38, matched, 0x005AFD00
    virtual void SetJointCollisionEnabled(bool enabled);  // override slot 39, matched, 0x005AFD20
    virtual void AddJoint();  // override slot 40, matched, 0x005AEE80
    virtual void CancelJoint();  // override slot 41, matched, 0x005AEEA0
    virtual void SetD6LinearMotion(int a, int b, int c);  // override slot 42, matched, 0x005AEED0
    virtual void SetD6SwingMotion(int a, int b);  // override slot 43, matched, 0x005AEF00
    virtual void SetD6TwistMotionOrDistanceFlags(unsigned int motion);  // override slot 44, matched, 0x005AEF30
    virtual /*?*/ void SetD6LinearLimit(/* signature not read: see the disassembly */);  /* override slot 45, not yet matched */
    virtual void SetD6SwingLimits(float* a, float* b);  // override slot 46, matched, 0x005AFEB0
    virtual void SetD6TwistLimits(float* a, float* b);  // override slot 47, matched, 0x005AFEF0
    virtual void SetD6DriveOrientation(const float* orientation);  // override slot 48, matched, 0x005AFD40
    virtual void SetD6DrivePosition(const __m128* position);  // override slot 49, matched, 0x005AFD80
    virtual void SetD6Drive(unsigned int index, unsigned int driveType, float spring, float damping, float forceLimit);  // override slot 50, matched, 0x005AEF50
    virtual void SetD6DriveLinearVelocity(const __m128& v);  // override slot 51, matched, 0x005AFDA0
    virtual void SetD6DriveAngularVelocity(const __m128* v);  // override slot 52, matched, 0x005AFDC0
    virtual void SetD6Projection(unsigned int projectionMode, float distance, float angle);  // override slot 53, matched, 0x005AEFD0
    virtual void SetD6GearRatio(float gearRatio);  // override slot 54, matched, 0x005AF000
    virtual void SetD6Flags(int value);  // override slot 55, matched, 0x005AF020
    virtual void SetDistanceLimits(float a, float b);  // override slot 56, matched, 0x005AF040
    virtual void SetDistanceFlags(unsigned int flags);
    virtual /*?*/ void SetDistanceSpring(/* signature not read: see the disassembly */);  /* override slot 58, not yet matched */
    virtual void SetPulleyPoints(const __m128* a, const __m128* b);  // override slot 59, matched, 0x005AFDE0
    virtual void SetPulleyDistance(float distance);  // override slot 60, matched, 0x005AF070
    virtual void SetPulleyStiffness(float v);  // override slot 61, matched, 0x005AF090
    virtual void SetPulleyRatio(float ratio);  // override slot 62, matched, 0x005AF0B0
    virtual void SetPulleyMotor(float velocityTarget, float maxForce, bool freeSpin);  // override slot 63, matched, 0x005AF0D0
    virtual void SetPulleyFlags(unsigned int flags);  // override slot 64, matched, 0x005AF100
    virtual void SetRevoluteLimits(float* a, float* b);  // override slot 65, matched, 0x005AFF50
    virtual void SetRevoluteProjection(int mode, float a, float b);  // override slot 66, matched, 0x005AF120
    virtual /*?*/ void SetRevoluteSpring(/* signature not read: see the disassembly */);  /* override slot 67, not yet matched */
    virtual void SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin);  // override slot 68, matched, 0x005AF150
    virtual void SetRevoluteFlags(int flags);  // override slot 69, matched, 0x005AF180
    virtual void SetSphericalSwingAxis(void* axis);  // override slot 70, matched, 0x005AFE20
    virtual void SetSphericalProjectionMode(float value, int mode);  // override slot 71, matched, 0x005AF1A0
    virtual void SetSphericalTwistLimits(float* a, float* b);  // override slot 72, matched, 0x005AFFB0
    virtual /*?*/ void SetSphericalSwingLimit(/* signature not read: see the disassembly */);  /* override slot 73, not yet matched */
    virtual /*?*/ void SetSphericalTwistSpring(/* signature not read: see the disassembly */);  /* override slot 74, not yet matched */
    virtual /*?*/ void SetSphericalSwingSpring(/* signature not read: see the disassembly */);  /* override slot 75, not yet matched */
    virtual /*?*/ void SetSphericalJointSpring(/* signature not read: see the disassembly */);  /* override slot 76, not yet matched */
    virtual void SetSphericalFlags(int flags);  // override slot 77, matched, 0x005AF1D0

    PHYToBlueprintBuilder();
    void SetBlueprint(Multithreading::SynchSafePointer bp);
    Multithreading::SynchSafePointer data; // +4, 8 bytes
    std::vector<unsigned int> list; // +C, 16 bytes
    Physics::RigidBodyPrototype* unk1C;
    Physics::ShapePrototype* shape;
    int unk24;
    PHYToBlueprintData* data28;
    int unk2C;
};
}
