#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
#include "FacialAnimation/IFaceAnimatableNode.h"
#include <xutility>

namespace std {
template<class T> class vector { public:
 int unk0; T* _Myfirst; T* _Mylast; T* _Myend;
 class const_iterator { public:
 const vector* _Mycont; T* _Myptr;
 __forceinline const_iterator(T* p,const vector* v):_Mycont(v),_Myptr(p) {
 if(!(v->_Myfirst<=p && p<=v->_Mylast)) _invalid_parameter_noinfo();
 }
 __forceinline const T& operator*() const {
 if(!(_Myptr<_Mycont->_Mylast)) _invalid_parameter_noinfo();
 return *_Myptr;
 }
 __forceinline const_iterator& operator+=(int n) {
 if(!(_Myptr+n<=_Mycont->_Mylast && _Myptr+n>=_Mycont->_Myfirst)) _invalid_parameter_noinfo();
 _Myptr+=n; return *this;
 }
 __forceinline const_iterator operator-(int n) const { const_iterator t=*this; return t+=-n; }
 };
 __forceinline unsigned size() const {return _Myfirst==0?0:unsigned(_Mylast-_Myfirst);}
 __forceinline const_iterator begin() const {return const_iterator(_Myfirst,this);}
 __forceinline const_iterator end() const {return const_iterator(_Mylast,this);}
 __forceinline const T* first() const { if(size()) return &*begin(); return 0; }
 __forceinline const T* last() const {return size()? &*(end()-1)+1:0;}
};
}


struct NodeOwner { int pad0[0x2d4 / 4]; float tint0, tint1, tint2, tint3; };
class CRoom { public: int pad0[5]; int roomId; };
namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void* owner, void* blueprint);
    virtual ~ObjectNode();
    virtual int* GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float*);
    virtual void GetWorldRotation(float*);
    virtual void UpdateAndGetWorldTranslation(float*);
    virtual void UpdateAndGetWorldRotation(float*);
    virtual void EnsureTransformsUpdated();
    virtual int* GetVertexStreamMask();
    virtual int* GetLocalTranslation();
    virtual void GetBindMatrices(float*, float*);
    virtual void* GetName();
    virtual void vf2C(); virtual void vf30();
    virtual void GetWorldMatrix(void*);
    virtual int GetPhysicsActor();
    virtual void* GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void Update();
    virtual void SetFaceFXTransform(const float*, const float*, int);
    virtual FacialAnimation::IFaceAnimatableNode::Vector4Array* GetOrCreateVector4ArrayParameter(const ECBase::ECString& name);
    virtual void* SetVector4ArrayParameter(void* name, void* values);
    virtual void GetKind();
    virtual int GetExportValue(int, int);
    virtual void SetRoom(CRoom*);
    std::vector<ObjectNode*> children;
    virtual void vf40(); virtual void UpdateWorldTransform(); virtual void UpdateBindPose(); virtual void ApplyMorph();
    virtual void BakeWorldPlacement(); virtual void CreatePhysicsActors(); virtual void AttachPhysicsActors(); virtual void DetachPhysicsActors();
    virtual void vf60(); virtual void AttachToObject(); virtual void vf68(); virtual void vf6C();
    virtual void CollectResourceFootprint(); virtual void vf74(); virtual void CopyLocalTransformFrom(); virtual void vf7C();
    virtual void SetOwner();
    char pad20[0x154-0x20];
    NodeOwner* owner;
    char pad158[0x168-0x158];
    int roomIdMember;
    char pad16c[0x180-0x16c];
};
class ILight {
public:
    virtual ~ILight() {}
    virtual void MarkPriority() = 0;
    virtual void vf08() = 0; virtual void vf0C() = 0; virtual void vf10() = 0; virtual int Get() = 0;
};
class ObjectNodeLight : public ObjectNode, public ILight {
public:
    ObjectNodeLight(void* owner, void* blueprint);
    virtual ~ObjectNodeLight();
    virtual void GetKind();
    virtual int GetExportValue(int a0, int a1);
    virtual void SetRoom(CRoom* r);
    virtual void _purecall() = 0;
    virtual void RefreshBrightness();
    virtual void MarkPriority();
    virtual void vf08(); virtual void vf0C();
    virtual void vf10();
    virtual int Get();
    float score;
    CRoom* room;
    int affectDomain;
    int mmhId;
    bool priority;
    bool canBeOccluded;
    char useVariationTint;
    unsigned char version;
    int pad3[(0x1a0 - 0x198) / 4];
    float colorR, colorG, colorB, colorA;
    void Color(float* out);
    bool PassesRoomTest(int roomId);
};
}
