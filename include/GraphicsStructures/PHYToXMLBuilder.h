#pragma once
#ifndef WIN32
#define WIN32
#endif
#define NOMINMAX
#include <windows.h>
#include <msxml.h>
#include <xmmintrin.h>
#include <NxConvexMesh.h>
#include <NxTriangleMesh.h>
#include <cloth/NxClothMesh.h>
#include <NxConvexMeshDesc.h>
#include <NxTriangleMeshDesc.h>
#include <cloth/NxClothMeshDesc.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <iterator>
namespace std {
template<class T> class vector : public _Container_base {
    char allocator;
    T* _Myfirst;
    T* _Mylast;
    T* limit;
public:
    vector(unsigned); void _Tidy() throw(); ~vector() { _Tidy(); }
    void resize(int); void push_back(const T&);
    class iterator : public _Ranit<T, ptrdiff_t, T*, T&> {
    public:
        T* _Myptr;
        __forceinline iterator(T* p, const vector* owner) {
            _SCL_SECURE_VALIDATE(owner && owner->_Myfirst <= p && p <= owner->_Mylast);
            this->_Mycont = owner; _Myptr = p;
        }
        __forceinline iterator& operator--() {
            _SCL_SECURE_VALIDATE(this->_Mycont);
            _SCL_SECURE_VALIDATE_RANGE(_Myptr > static_cast<const vector*>(this->_Mycont)->_Myfirst);
            --_Myptr; return *this;
        }
        __forceinline T& operator*() const {
            _SCL_SECURE_VALIDATE(this->_Mycont);
            _SCL_SECURE_VALIDATE_RANGE(_Myptr < static_cast<const vector*>(this->_Mycont)->_Mylast);
            return *_Myptr;
        }
    };
    typedef std::reverse_iterator<iterator> reverse_iterator;
    __forceinline iterator end() { return iterator(_Mylast, this); }
    __forceinline reverse_iterator rbegin() { return reverse_iterator(end()); }
    struct _Iter {
        vector* _Mycont; T* _Myptr;
        _Iter(vector* c, T* p):_Mycont(c),_Myptr(p) {}
        _Iter& operator-=(int n) { if (_Myptr <= _Mycont->_Myfirst) _invalid_parameter_noinfo(); _Myptr -= n; return *this; }
        _Iter operator-(int n) const { _Iter t=*this; t-=n; return t; }
        T& operator*() const { if (_Myptr >= _Mycont->_Mylast) _invalid_parameter_noinfo(); return *_Myptr; }
    };
    __forceinline T& back() { T* e=_Mylast; if (_Myfirst>e) _invalid_parameter_noinfo(); return *(_Iter(this,e)-1); }
}; class wstring { public: int proxy; union { wchar_t* ptr; wchar_t buf[8]; } storage; unsigned length, capacity; wstring(); ~wstring(); wstring& append(const wstring&); void resize(unsigned); const wchar_t* c_str() const { const wchar_t* p=storage.ptr; if(capacity<8) p=storage.buf; return p; } }; }
namespace ECBase { class ECString { public: std::wstring text; ECString* Assign(const wchar_t*); void Set(BSTR value, UINT length) { if(length) Assign(value); else text.resize(0); } static void __cdecl Format(void*, unsigned short*, ...); static void __cdecl Format(void*, const wchar_t*, ...); void* c_str() { return text.capacity >= 8 ? text.storage.ptr : text.storage.buf; } }; }
namespace GraphicsStructures { struct NodeVec { unsigned f0, f4, f8; }; }
namespace GraphicsStructures { class PHYBuilder { public:
    virtual ~PHYBuilder() {}
virtual void GetXml(ECBase::ECString* outWString) = 0;
virtual void* GetBlueprint(void* outBlueprintPtr) = 0;
virtual void BeginRoot(void* wideName) = 0;
virtual void SetObjectVolume(float value) = 0;
virtual void BeginNode(ECBase::ECString* node) = 0;
virtual int EndNode() = 0;
virtual void BeginCollisionObject() = 0;
virtual void SetCollisionObjectDensity(float density) = 0;
virtual void SetCollisionObjectVolume(float volume) = 0;
virtual void SetCollisionObjectType(int type) = 0;
virtual void SetCollisionObjectCollisionGroup(unsigned int group) = 0;
    virtual void slot12() = 0;
virtual void BeginShape() = 0;
virtual void SetShapeName(void* target) = 0;
virtual void SetShapeType(int shape) = 0;
virtual void SetShapeAllowEmitterSpawn(bool allow) = 0;
virtual void SetShapeFadeable(bool fadeable) = 0;
virtual void SetShapeRadius(float radius) = 0;
virtual void SetShapeHeight(float height) = 0;
virtual void SetShapeBoxDimensions(float x,float y,float z) = 0;
virtual void SetShapePose(void* param_1, void* param_2) = 0;
virtual void SetShapeCollisionMask(unsigned mask) = 0;
virtual void SetShapePhysicsMaterialName(void* wideName) = 0;
virtual void SetShapeVolume(float volume) = 0;
virtual void SetShapeCollisionGroup(unsigned int group) = 0;
virtual void SetShapeMeshHeightFieldAxis(int axis) = 0;
virtual void SetShapeMeshHeightFieldExtent(float extent) = 0;
virtual void SetShapeCookedData(void* cookedStream) = 0;
virtual void EndShape() = 0;
    virtual void slot30() = 0;
virtual void BeginJoint() = 0;
virtual void SetJointType(int type) = 0;
virtual void SetJointTarget(void* target) = 0;
virtual void SetJointLocalAnchors(void* param_1, void* param_2) = 0;
virtual void SetJointLocalAxes(void* a, void* b) = 0;
virtual void SetJointLocalNormals(void* param_1, void* param_2) = 0;
virtual void SetJointMaxForce(float maxForce) = 0;
virtual void SetJointMaxTorque(float torque) = 0;
virtual void SetJointCollisionEnabled(bool enabled) = 0;
virtual void EndJoint() = 0;
    virtual void slot41() = 0;
virtual void SetD6LinearMotion(int a, int b, int c) = 0;
virtual void SetD6SwingMotion(int a, int b) = 0;
virtual void SetD6TwistMotionOrDistanceFlags(unsigned int motion) = 0;
virtual /*?*/ void SetD6LinearLimit(/* signature not read: see the disassembly */) = 0;
virtual void SetD6SwingLimits(float* a, float* b) = 0;
virtual void SetD6TwistLimits(float* a, float* b) = 0;
virtual void SetD6DriveOrientation(const float* orientation) = 0;
virtual void SetD6DrivePosition(const __m128* position) = 0;
virtual void SetD6Drive(unsigned int index, unsigned int driveType, float spring, float damping, float forceLimit) = 0;
virtual void SetD6DriveLinearVelocity(const __m128& v) = 0;
virtual void SetD6DriveAngularVelocity(const __m128* v) = 0;
virtual void SetD6Projection(unsigned int projectionMode, float distance, float angle) = 0;
virtual void SetD6GearRatio(float gearRatio) = 0;
virtual void SetD6Flags(int value) = 0;
virtual void SetDistanceLimits(float a, float b) = 0;
virtual void SetDistanceFlags(unsigned flags) = 0;
virtual void SetDistanceSpring(void* param) = 0;
virtual void SetPulleyPoints(const __m128* a, const __m128* b) = 0;
virtual void SetPulleyDistance(float distance) = 0;
virtual void SetPulleyStiffness(float v) = 0;
virtual void SetPulleyRatio(float ratio) = 0;
virtual void SetPulleyMotor(float velocityTarget, float maxForce, bool freeSpin) = 0;
virtual void SetPulleyFlags(unsigned int flags) = 0;
virtual void SetRevoluteLimits(float* a, float* b) = 0;
virtual void SetRevoluteProjection(int mode, float a, float b) = 0;
virtual void SetRevoluteSpring(void* param) = 0;
virtual void SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin) = 0;
virtual void SetRevoluteFlags(unsigned flags) = 0;
virtual void SetSphericalSwingAxis(void* param) = 0;
virtual void SetSphericalProjectionMode(float value, int mode) = 0;
virtual void SetSphericalTwistLimits(float* a, float* b) = 0;
virtual void SetSphericalSwingLimit(void* param) = 0;
virtual void SetSphericalTwistSpring(void* param) = 0;
virtual void SetSphericalSwingSpring(void* param) = 0;
virtual /*?*/ void SetSphericalJointSpring(/* signature not read: see the disassembly */) = 0;
virtual void SetSphericalFlags(unsigned flags) = 0;
}; }
namespace GraphicsStructures {
class PHYToXMLBuilder : public GraphicsStructures::PHYBuilder {
public:
    virtual ~PHYToXMLBuilder();  // slot 0, 0x005AE940
    virtual void GetXml(ECBase::ECString* outWString);  // override slot 1, matched, 0x005ACD50
    virtual void* GetBlueprint(void* outBlueprintPtr);  // override slot 2, matched, 0x005AED00
    virtual void BeginRoot(void* wideName);  /* override slot 3, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::BeginRoot */
    virtual void SetObjectVolume(float value);  /* override slot 4, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetObjectVolume */
    virtual void BeginNode(ECBase::ECString* node);  // override slot 5, matched, 0x005AEAD0
    virtual int EndNode();  // override slot 6, matched, 0x005AEB60
    virtual void BeginCollisionObject();  // override slot 7, matched, 0x005AEB70
    virtual void SetCollisionObjectDensity(float density);  /* override slot 8, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectDensity */
    virtual void SetCollisionObjectVolume(float volume);  /* override slot 9, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectVolume */
    virtual void SetCollisionObjectType(int type);  // override slot 10, matched, 0x005AD000
    virtual void SetCollisionObjectCollisionGroup(unsigned int group);  /* override slot 11, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectCollisionGroup */
    virtual void slot12() { PopNode(); }
    virtual void BeginShape();  // override slot 13, matched, 0x005AEBE0
    virtual void SetShapeName(void* target);  // override slot 14, matched, 0x005AD110
    virtual void SetShapeType(int shape);  // override slot 15, matched, 0x005AD170
    virtual void SetShapeAllowEmitterSpawn(bool allow);  // override slot 16, matched, 0x005AD220
    virtual void SetShapeFadeable(bool fadeable);  // override slot 17, matched, 0x005AD290
    virtual void SetShapeRadius(float radius);  // override slot 18, matched, 0x005AD300
    virtual void SetShapeHeight(float height);  // override slot 19, matched, 0x005AD390
    virtual void SetShapeBoxDimensions(float x,float y,float z);  // override slot 20, matched, 0x005AD430
    virtual void SetShapePose(void* param_1, void* param_2);  // override slot 21, matched, 0x005AD580
    virtual void SetShapeCollisionMask(unsigned mask);  // override slot 22, matched, 0x005AD630
    virtual void SetShapePhysicsMaterialName(void* wideName);  /* override slot 23, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetShapePhysicsMaterialName */
    virtual void SetShapeVolume(float volume);  /* override slot 24, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetShapeVolume */
    virtual void SetShapeCollisionGroup(unsigned int group);  /* override slot 25, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetShapeCollisionGroup */
    virtual void SetShapeMeshHeightFieldAxis(int axis);  /* override slot 26, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetShapeMeshHeightFieldAxis */
    virtual void SetShapeMeshHeightFieldExtent(float extent);  /* override slot 27, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetShapeMeshHeightFieldExtent */
    virtual void SetShapeCookedData(void* cookedStream);  /* override slot 28, not yet matched */
    virtual void EndShape();  // override slot 29, matched, 0x005AEC60
    virtual void slot30() { unk18 = -1; PopNode(); }
    virtual void BeginJoint();  // override slot 31, matched, 0x005AEC70
    virtual void SetJointType(int type);  // override slot 32, matched, 0x005ADE50
    virtual void SetJointTarget(void* target);  // override slot 33, matched, 0x005ADF30
    virtual void SetJointLocalAnchors(void* param_1, void* param_2);  // override slot 34, matched, 0x005ADF90
    virtual void SetJointLocalAxes(void* a, void* b);  // override slot 35, matched, 0x005AE040
    virtual void SetJointLocalNormals(void* param_1, void* param_2);  // override slot 36, matched, 0x005AE0F0
    virtual void SetJointMaxForce(float maxForce);  /* override slot 37, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetJointMaxForce */
    virtual void SetJointMaxTorque(float torque);  /* override slot 38, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetJointMaxTorque */
    virtual void SetJointCollisionEnabled(bool enabled);  // override slot 39, matched, 0x005AE1A0
    virtual void EndJoint();  // override slot 40, matched, 0x005AECF0
    virtual void slot41() { unk1C = -1; PopNode(); }
    virtual void SetD6LinearMotion(int a, int b, int c);  /* override slot 42, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearMotion */
    virtual void SetD6SwingMotion(int a, int b);  /* override slot 43, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingMotion */
    virtual void SetD6TwistMotionOrDistanceFlags(unsigned int motion);  /* override slot 44, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistMotionOrDistanceFlags */
    virtual /*?*/ void SetD6LinearLimit(/* signature not read: see the disassembly */);  /* override slot 45, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearLimit */
    virtual void SetD6SwingLimits(float* a, float* b);  /* override slot 46, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingLimits */
    virtual void SetD6TwistLimits(float* a, float* b);  /* override slot 47, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistLimits */
    virtual void SetD6DriveOrientation(const float* orientation);  /* override slot 48, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveOrientation */
    virtual void SetD6DrivePosition(const __m128* position);  /* override slot 49, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6DrivePosition */
    virtual void SetD6Drive(unsigned int index, unsigned int driveType, float spring, float damping, float forceLimit);  /* override slot 50, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6Drive */
    virtual void SetD6DriveLinearVelocity(const __m128& v);  /* override slot 51, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveLinearVelocity */
    virtual void SetD6DriveAngularVelocity(const __m128* v);  /* override slot 52, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveAngularVelocity */
    virtual void SetD6Projection(unsigned int projectionMode, float distance, float angle);  /* override slot 53, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6Projection */
    virtual void SetD6GearRatio(float gearRatio);  /* override slot 54, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6GearRatio */
    virtual void SetD6Flags(int value);  /* override slot 55, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetD6Flags */
    virtual void SetDistanceLimits(float a, float b);  // override slot 56, matched, 0x005AE230
    virtual void SetDistanceFlags(unsigned flags);  // override slot 57, matched, 0x005AE330
    virtual void SetDistanceSpring(void* param);  // override slot 58, matched, 0x005AE3D0
    virtual void SetPulleyPoints(const __m128* a, const __m128* b);  /* override slot 59, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetPulleyPoints */
    virtual void SetPulleyDistance(float distance);  /* override slot 60, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetPulleyDistance */
    virtual void SetPulleyStiffness(float v);  /* override slot 61, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetPulleyStiffness */
    virtual void SetPulleyRatio(float ratio);  /* override slot 62, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetPulleyRatio */
    virtual void SetPulleyMotor(float velocityTarget, float maxForce, bool freeSpin);  /* override slot 63, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetPulleyMotor */
    virtual void SetPulleyFlags(unsigned int flags);  /* override slot 64, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetPulleyFlags */
    virtual void SetRevoluteLimits(float* a, float* b);  // override slot 65, matched, 0x005AE430
    virtual void SetRevoluteProjection(int mode, float a, float b);  /* override slot 66, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteProjection */
    virtual void SetRevoluteSpring(void* param);  // override slot 67, matched, 0x005AE4E0
    virtual void SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin);  // override slot 68, matched, 0x005AE540
    virtual void SetRevoluteFlags(unsigned flags);  // override slot 69, matched, 0x005AE5E0
    virtual void SetSphericalSwingAxis(void* param);  // override slot 70, matched, 0x005AE680
    virtual void SetSphericalProjectionMode(float value, int mode);  /* override slot 71, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetSphericalProjectionMode */
    virtual void SetSphericalTwistLimits(float* a, float* b);  // override slot 72, matched, 0x005AE6E0
    virtual void SetSphericalSwingLimit(void* param);  // override slot 73, matched, 0x005AE790
    virtual void SetSphericalTwistSpring(void* param);  // override slot 74, matched, 0x005AE7F0
    virtual void SetSphericalSwingSpring(void* param);  // override slot 75, matched, 0x005AE850
    virtual /*?*/ void SetSphericalJointSpring(/* signature not read: see the disassembly */);  /* override slot 76, not yet matched, named after GraphicsStructures::PHYToBlueprintBuilder::SetSphericalJointSpring */
    virtual void SetSphericalFlags(unsigned flags);  // override slot 77, matched, 0x005AE8B0
    __declspec(noalias) __declspec(noinline) bool CreateElement(void* document, void* parent, void* name, void** outElement);
    __declspec(noinline) bool SetAttribute(void* element, void* name, void* value);
    __declspec(noinline) void* FormatVec3(void* v);
    __declspec(noinline) void* FormatVec4(void* v);
    __declspec(noinline) void PushNode(void* element);
    __declspec(noinline) int PopNode();
    PHYToXMLBuilder();
    IXMLDOMDocument* obj4;  // +0x4 own, 6 files; also: IXMLDOMDocument* obj4 (own, 1 files), PHYObj* obj4 (own, 1 files)
    std::vector<void*> nodes8;  // +0x8 own, 16 files [width from tsv]; also: std::vector<void*> nodes8 (own, 15 files), std::vector<unsigned int> nodes8 (own, 2 files), std::vector<IXMLDOMElement*> nodes8 (own, 1 files)
    int unk18;  // +0x18 own, 10 files; also: ? unk18 (own, 2 files)
    int unk1C;  // +0x1C own, 5 files; also: ? unk1C (own, 2 files)
    ECBase::ECString str20;  // +0x20 own, 4 files [width from tsv]; also: std::wstring str20 (own, 2 files), ? str20 (own, 2 files)
};
}
