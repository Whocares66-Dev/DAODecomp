// The shared ObjectNode header contains an incomplete nonvirtual blueprint declaration.
// This local copy extends that declaration without modifying the verified ObjectNode layout.
#include <xmmintrin.h>
#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
inline void* operator new(unsigned int, void* p) throw() { return p; }

namespace GraphicsStructures { class ObjectNode; }
namespace ECBase { template<class T> class ECDynArray; }
namespace std {
class wstring { public: int pad[7]; wstring& operator=(const wstring&); };
template<class T> class vector {
public:
    int unk0; T* first; T* last; T* capacity;
    explicit vector(unsigned);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const T&);
    void _Insert_n(T*,unsigned,const T&);
    __forceinline unsigned Size() const { return size(); }
    __forceinline int Count() const { return size(); }
    __forceinline T& operator[](unsigned i) { if(i<size()) return at(i); return ECBase::ECDynArray<T>::s_default; }
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline T& at(unsigned i) { if (!(i<size())) _invalid_parameter_noinfo(); return *(first+i); }
    __forceinline T* data() { if (size()==0) return 0; T* p=first; if(p>last) _invalid_parameter_noinfo(); if(p>=last) _invalid_parameter_noinfo(); return p; }
};
}
namespace ECBase {
class ECString { public: int pad0[5]; unsigned unk14; bool EqualsNoCase(ECString*); bool operator==(const ECString&); };
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    ECDynArray(unsigned n) : std::vector<T>(n) {}
    void Clear(bool);
    __forceinline unsigned Size() const { return size(); }
    __forceinline int Count() const { return size(); }
    __forceinline T& operator[](unsigned i) { if(i<size()) return at(i); return s_default; }
};
}
struct Vector3 {
    float x,y,z;
    __forceinline Vector3() : x(0.0f),y(0.0f),z(0.0f) {}
    static __forceinline const Vector3& Zero() { static Vector3 s_vector; return s_vector; }
    void* CopyXYZ(void*);
};
struct __declspec(align(16)) Vector3f {
    float x,y,z;
    __forceinline Vector3f() : x(0.0f),y(0.0f),z(0.0f) {}
    __forceinline Vector3f(const Vector3& v) : x(v.x),y(v.y),z(v.z) {}
};
namespace Math {
struct __declspec(align(16)) Vector4f {
    float x,y,z,w;
    Vector4f() {}
    Vector4f(bool);
    __forceinline Vector4f(float a,float b,float c) : x(a),y(b),z(c) {}
    __forceinline Vector4f(float a,float b,float c,float d) : x(a),y(b),z(c),w(d) {}
    static const Vector4f& Zero();
};
struct __declspec(align(16)) Matrix4x4f {
    union { struct { float m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23,m30,m31,m32,m33; }; float m[16]; __m128 row[4]; };
    __forceinline Matrix4x4f& operator=(const Matrix4x4f& s) { row[0]=s.row[0]; row[1]=s.row[1]; row[2]=s.row[2]; row[3]=s.row[3]; return *this; }
    void ToQuaternion(float*,float);
    void GetTranslationDivW(float*);
    static const Matrix4x4f& GetIdentity();
    static Matrix4x4f* Multiply(Matrix4x4f*,const Matrix4x4f*,const Matrix4x4f*);
    static Matrix4x4f* FromScale(Matrix4x4f*,const void*);
    static void FromScale(float*,float*);
    static Matrix4x4f* FromQuaternionTranslation(Matrix4x4f*,const void*,const void*);
};
class Sphere {
public:
    virtual ~Sphere() {}
    int pad0[3]; float tx,ty,tz; int pad1; float radius;
    Sphere(const Vector4f& c) { tx=c.x; ty=c.y; tz=c.z; radius=0.0f; }
};
}
class Quaternion { public: float x,y,z,w; static Quaternion Multiply(const Quaternion&,const Quaternion&); };
typedef std::vector<Math::Vector4f> Vector4Array;
namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
    virtual int* GetModelSpaceMatrix()=0;
    virtual void GetWorldTranslation(float*)=0;
    virtual void GetWorldRotation(float*)=0;
    virtual void UpdateAndGetWorldTranslation(float*)=0;
    virtual void UpdateAndGetWorldRotation(float*)=0;
    virtual void EnsureTransformsUpdated()=0;
    virtual int* GetVertexStreamMask()=0;
    virtual int* GetLocalTranslation()=0;
    virtual void GetBindMatrices(float*,float*)=0;
    virtual ECBase::ECString* GetName()=0;
    virtual void vf2C();
    virtual void vf30();
};
class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(int*,int*)=0; };
class MaterialObjectInstance : public IMemoryFootprint {
public:
    virtual ~MaterialObjectInstance();
    virtual void GetMemoryFootprint(int*,int*);
    int pad4[(0xec-4)/4]; bool unkEC,unkED;
    void SetVector4ArrayParameter(void*,void*,bool);
    void* GetVector4ArrayParameter(void*);
    Vector4Array* GetVector4ArrayParameter(const std::wstring&);
    void SetVector4ArrayParameter(const std::wstring&,const Vector4Array&,bool);
};
}
namespace General { class Token { public: virtual ~Token(); }; }
namespace Graphics {
class Batch : public General::Token, public IMemoryFootprint { public: virtual ~Batch(); virtual void GetMemoryFootprint(int*,int*); };
class GraphicsDriver {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void DestroyBatch(void*);
};
GraphicsDriver* GetSubmitDriver();
}
namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
    virtual void GetWorldMatrix(float*)=0;
    virtual int GetPhysicsActor()=0;
    virtual void* GetOwnerSimulatable()=0;
    virtual void ClearPhysicsActor()=0;
    virtual void MarkPhysicsMoved() {}
    virtual void Update() {}
};
class PhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void GetMemoryFootprint(int*,int*);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
};
}
namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
    virtual void SetFaceFXTransform(const float*,const float*,int)=0;
    virtual Vector4Array* GetOrCreateVector4ArrayParameter(const std::wstring&)=0;
    virtual void* SetVector4ArrayParameter(void*,void*)=0;
};
}
namespace Umbra { class Object { public: void set(int,bool); void setObjectToCellMatrix(const float*); }; }
namespace Core {
class Vec { public: void GetVectorRange(void*,void*); };
class VectorBase { public: int unk0[4]; void GetVectorRange(void**,void**); };
class Vector { public: int pad[4]; template<class T> void GetVectorRange(T**,T**); };
}
namespace GraphicsStructures {
class OwnerPart { public: virtual void Update(int); };
class Object {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual float GetScale();
    OwnerPart part;
    int pad8[3]; std::wstring name;
    int pad30[(0xec-0x30)/4]; bool unkEC,unkED;
    void ReleaseNodePhysicsActor(void*);
    void EnsureTransformsUpdated();
};
class PhysicsDescription { public: void* GetAddress_0x64(); };
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(void* a, int* b, void* c, int d, void* e, void* f);
    virtual void GetNodeSize();
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void* names);
    virtual unsigned char GetUseVariationTint();
    virtual void CollectResourceFootprint(void* collector);
    virtual unsigned char vf30();
    virtual bool vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();

    int pad0[(0xf8 - 4)/4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    int pad1[(0x11c - 0x108)/4];
    void* physicsDescription;

    ECBase::ECString* GetAddress_0xC0();
    bool UpdateNodeTree(ObjectNode* node, void* a, void* b, void* c, void* d);
};
typedef Math::Sphere BoundSphere;
struct __declspec(align(16)) Mat16 { float m[16]; };
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(Object*,ObjectNodeBlueprint*);
    virtual ~ObjectNode();
    virtual int* GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float*);
    virtual void GetWorldRotation(float*);
    virtual void UpdateAndGetWorldTranslation(float*);
    virtual void UpdateAndGetWorldRotation(float*);
    virtual void EnsureTransformsUpdated();
    virtual int* GetVertexStreamMask();
    virtual int* GetLocalTranslation();
    virtual void GetBindMatrices(float*,float*);
    virtual ECBase::ECString* GetName();
    virtual int GetKind();
    virtual void* GetExportValue(int,unsigned char*);
    virtual void SetRoom(void*);
    virtual void vf40();
    virtual void UpdateWorldTransform(void*,void*,void*);
    virtual void UpdateBindPose(void*);
    virtual bool ApplyMorph(void*,int,int);
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors(void*);
    virtual void AttachPhysicsActors(void*);
    virtual void DetachPhysicsActors(void*);
    virtual bool IsWorldPlacementBaked();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint(void*);
    virtual void GetWorldTranslationXYZ(float*);
    virtual void CopyLocalTransformFrom(const void*);
    virtual void* GetSimulatableNode();
    virtual void SetOwner(Object*);
    virtual void GetWorldMatrix(float*);
    virtual int GetPhysicsActor();
    virtual void* GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void SetFaceFXTransform(const float*,const float*,int);
    virtual Vector4Array* GetOrCreateVector4ArrayParameter(const std::wstring&);
    virtual void* SetVector4ArrayParameter(void*,void*);
    virtual void GetMemoryFootprint(int*,int*);
    void ReleaseDrawBatch();
    void SetPhysicsActor(void*);
    void* GetDrawBatch();
    void UpdateUmbraObjectBounds(void**);
    void* GetChild(unsigned);
    int GetChildCount();
    void ResetToRestPose();
    ObjectNode* FindNodeByName(const ECBase::ECString*);
    void* FindSimulatableNodeByName(const ECBase::ECString*);
    void AddChild(ObjectNode*);
    void CollectAttachmentEmitters(std::vector<ObjectNode*>*);

    std::vector<ObjectNode*> children; // +0x10
    Math::Matrix4x4f unk20; // +0x20
    Math::Matrix4x4f worldMatrix; // +0x60
    Math::Matrix4x4f modelSpaceMatrix; // +0xA0
    Math::Vector4f localRotation; // +0xE0
    Math::Vector4f faceRotation; // +0xF0
    Math::Vector4f restTranslation; // +0x100
    Math::Vector4f localScale; // +0x110
    Vector3f unk120; // +0x120
    Vector3f unk130; // +0x130
    Vector3f localTranslationSum; // +0x140
    Graphics::MaterialObjectInstance* materialInstance; // +0x150
    Object* owner; // +0x154
    int unk158;
    Physics::PhysicsObject* physicsActor; // +0x15C
    char dirty;
    BoundSphere* boundSphere; // +0x164
    int roomId;
    Graphics::Batch* drawBatch;
    ObjectNode* parent;
    ObjectNodeBlueprint* blueprint;
    char instantiated;
    bool baked;
};
struct ObjectNodeEmitterBlueprint { int pad0[0x130/4]; unsigned char flags130; };
class ObjectNodeEmitter : public ObjectNode { public: int pad180[(0x310-0x180)/4]; ObjectNodeEmitterBlueprint* emitterBlueprint; };
}



template<> __declspec(noinline) void std::vector<GraphicsStructures::ObjectNode*>::push_back(GraphicsStructures::ObjectNode* const& v);


// FUNCTION: 0x00571670
bool GraphicsStructures::ObjectNodeBlueprint::UpdateNodeTree(ObjectNode* node, void* a, void* b, void* c, void* d)
{
    bool result = *GetAddress_0xC0() == *node->blueprint->GetAddress_0xC0();
    unsigned ni = 0;
    unsigned bi = 0;
    unsigned nodeCount = node->children.size();
    ObjectNodeBlueprint** first = children.first;
    unsigned bpCount;
    if (!first) bpCount = 0;
    else {
        ObjectNodeBlueprint** last = children.last;
        __assume(first <= last);
        bpCount = unsigned(last - first);
    }
    if (physicsDescription) node->blueprint = this;
    while (bi < bpCount) {
        if (ni >= nodeCount) break;
        if (!children[bi]->vf34()) { ++bi; continue; }
        {
            if (node->children[ni]->blueprint->vf34()) {
                result &= children[bi]->UpdateNodeTree(node->children[ni], a, b, c, d);
                ++bi;
            }
            ++ni;
        }
    }
    for (unsigned i = 0; i < bpCount; ++i) {
        if (!children[i]->vf34()) {
            int count = 0;
            node->AddChild(children[i]->Instantiate(a, &count, b, 0, c, d));
        }
    }
    return result;
}
