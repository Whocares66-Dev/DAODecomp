#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DaoUnusedNxMat34
#include <NxMat34.h>
#undef NxMat34
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h"
#include <NxPhysics.h>
#include <xmmintrin.h>
#include <float.h>
#include <Multithreading/ScopedLock.h>
#include <Physics/IPhysicsScene.h>
namespace Math {
class CollisionOutputParameter {
public:
 CollisionOutputParameter() { float z=0;
    unk3C=0;
    unk8=z;
    unkC=z;
    unk10=z;
    unk14=z;
    unk18=z;
    unk1C=1.0f;
    unk20=0;
    unk24=0;
    unk30=z;
    unk28=-1;
    unk2C=0;
    unk4=0;
    unk34=-1;
    unk38=-1;
   
    }
    virtual ~CollisionOutputParameter() {}
    virtual void Reset();
    unsigned unk4;
    float unk8,unkC,unk10,unk14,unk18,unk1C;
    int unk20,unk24,unk28,unk2C;
    float unk30;
    int unk34,unk38,unk3C;
};
}
namespace std {
template<class T> class vector {
public:
 void* alloc;
    T* first;
    T* last;
    T* end;
    ~vector(){_Tidy();} void _Tidy() throw();
    // The copied element does not escape through push_back.
__declspec(noalias) void push_back(const T&);
};
}
class Core {
public:
 template<class T> void VectorClear(bool);
    template<class T> __declspec(noalias) void GetVectorRange(T**, T**);
};
__declspec(align(16)) class Vector3 {
public:
 float x,y,z,w;
 Vector3(__m128 v) { *(__m128*)this=v; }
 static Vector3 DivideScalar(const Vector3&,float);
 __forceinline Vector3 operator+(const Vector3& b) const { return Vector3(_mm_add_ps(*(__m128*)this,*(__m128*)&b)); }
};
namespace Physics {
class PhysicsObject {
public:
 virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual int f48();
};
PhysicsObject* GetActorOwner(NxActor*);
    unsigned GetActorObjectId(NxActor*);
    int GetActorRoomId(NxActor*);
    int GetActorSoundMaterial(NxActor*);
    NxVec3 ToNxVec3(const Vector3&);
class PhysicsScene : public IPhysicsScene {
public:

 template<class T> class PhysicsEntityReport : public NxUserEntityReport<T> {
public:
 std::vector<void*> items;
    int unk14;
    PhysicsEntityReport(int);
    virtual ~PhysicsEntityReport() {}
    virtual bool onEvent(NxU32,T*);
};
 Multithreading::Mutex mutex;
    NxScene* nxScene;
 void PushFilter(int,void*,void*);
    void PushFilterOps(int,int,int);
    void PopFilterOps();
    void PopFilter();
 bool OverlapCapsule(const Vector3&,const Vector3&,float,unsigned,std::vector<Math::CollisionOutputParameter>*,int);
};

}


__declspec(align(16)) struct Vec4 { float x,y,z,w; };
// FUNCTION: 0x0082EC20
bool Physics::PhysicsScene::OverlapCapsule(const Vector3& p0,const Vector3& p1,float radius,unsigned mask,std::vector<Math::CollisionOutputParameter>* hits,int arg)
{
 NxGroupsMask filter; int n;
 NxShape** begin; NxShape** end;
 int count=0;
 Multithreading::ScopedLock lock(&mutex,false);
 lock.Lock(-1);
 PhysicsEntityReport<NxShape*> report(arg);
 NxCapsule capsule(NxSegment(ToNxVec3(p0),ToNxVec3(p1)),radius);
 filter.bits0=mask; filter.bits1=0; filter.bits2=0; filter.bits3=0;
 ((Core*)&report.items)->VectorClear<void*>(false);
 PushFilter(1,&filter,&filter); PushFilterOps(0,0,0);
 if (report.items.first == 0) n=0; else n=report.items.last-report.items.first;
 nxScene->overlapCapsuleShapes(capsule,NX_ALL_SHAPES,n,0,&report,0xffffffff,&filter,true);
 PopFilterOps(); PopFilter();
 NxBounds3 box;
 box.setCenterExtents(ToNxVec3(Vector3::DivideScalar(p0+p1,2.0f)),NxVec3(radius,radius,p1.z-p0.z));
 PhysicsEntityReport<unsigned int> ids(0);
 ((Core*)&report.items)->GetVectorRange(&begin,&end);
 for(;begin!=end;++begin) {
  NxShape* shape=*begin; NxActor* actor=&shape->getActor();
  if(shape->getType()==NX_SHAPE_MESH) { if(((NxTriangleMeshShape*)shape)->overlapAABBTriangles(box,3,&ids)) ++count; } else { ++count; }
  if(hits) {
   Math::CollisionOutputParameter e;
   PhysicsObject* owner=GetActorOwner(actor);
   if(owner) { e.unk24=owner->f48(); e.unk4|=8; }
   e.unk20=shape->getGroupsMask().bits0; e.unk4|=4;
   e.unk28=GetActorObjectId(actor); e.unk4|=16;
   e.unk34=GetActorRoomId(actor); e.unk38=GetActorSoundMaterial(actor);
   hits->push_back(e);
  }
 }
 return count>0;
}





