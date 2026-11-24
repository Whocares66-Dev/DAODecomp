#pragma once
// GraphicsStructures::ObjectNode. Its math and support types come from their own headers; classes it only points at
// are declared.
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Math/Float4.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Sphere.h"
#include "General/Token.h"
#include "Graphics/IAnimatableNode.h"
#include "Graphics/IMemoryFootprint.h"
#include "Physics/ISimulatableNode.h"
#include <xmmintrin.h>
#include "dao_vc8_intrin.h"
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

// Physics/PhysicsObject.h carries its own Quaternion and ECString copies (it cascades): this view stays as on master.
namespace Physics {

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

// No header yet for these two: kept as on master.
namespace Graphics {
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
namespace Umbra { class Object { public: void set(int,bool); void setObjectToCellMatrix(const float*); }; }

namespace ObjectNodeStorage {
typedef std::wstring WideString;
struct Name {
    unsigned storage[7];
    WideString& value() { return *reinterpret_cast<WideString*>(this); }
};
}

// Private copies kept for the ObjectNode-cluster step (after group 0): IFaceAnimatableNode (the real header's two
// signatures are not settled yet) and the Object view below.
namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
    virtual void SetFaceFXTransform(const float*,const float*,int)=0;
    virtual ECBase::ECDynArray<Math::Float4>* GetOrCreateVector4ArrayParameter(const std::wstring&)=0;
    virtual void* SetVector4ArrayParameter(void*,void*)=0;
};
}

namespace GraphicsStructures {
class Object;
class ObjectNodeBlueprint;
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
    int pad8[3]; ECBase::ECString name;
    int pad30[(0xec-0x30)/4]; bool unkEC,unkED;
    void SetVariationTint(const void* tint);
    void ReleaseNodePhysicsActor(void*);
    void EnsureTransformsUpdated();
};
// No headers yet: kept as on master (PhysicsDescription with the blueprint; Mat16 with the matrix question).
class PhysicsDescription { public: void* GetAddress_0x64(); };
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
    virtual void* GetName();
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
    virtual void GetWorldMatrix(void*);
    virtual int GetPhysicsActor();
    virtual void* GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void SetFaceFXTransform(const float*,const float*,int);
    virtual ECBase::ECDynArray<Math::Float4>* GetOrCreateVector4ArrayParameter(const std::wstring&);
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
    void CollectAttachmentEmitters(std::vector<ObjectNode*, std::allocator<ObjectNode*> >*);

    ECBase::ECDynArray<ObjectNode*> children; // +0x10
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
    Math::Sphere* boundSphere; // +0x164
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
