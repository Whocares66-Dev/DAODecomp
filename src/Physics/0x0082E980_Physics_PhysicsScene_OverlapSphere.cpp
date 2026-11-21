#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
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
    template<class T> void GetVectorRange(T**, T**);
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
    float* ToNxVec3(float*,const float*);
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
 bool OverlapSphere(std::vector<Math::CollisionOutputParameter>*,const float*,float,unsigned,int);
};

}
// FUNCTION: 0x0082E980
bool Physics::PhysicsScene::OverlapSphere(std::vector<Math::CollisionOutputParameter>* hits,const float* center,float radius,unsigned mask,int arg)
{
 Multithreading::ScopedLock lock(&mutex,false);
   
    lock.Lock(-1);
 PhysicsEntityReport<NxShape*> report(arg);
 float tmp[3];
    float* v=ToNxVec3(tmp,center);
 NxSphere sphere;
    sphere.center.x=v[0];
    sphere.center.y=v[1];
    sphere.center.z=v[2];
    sphere.radius=radius;
 NxGroupsMask filter;
    filter.bits0=mask;
    filter.bits1=0;
    filter.bits2=0;
    filter.bits3=0;
 ((Core*)&report.items)->VectorClear<void*>(false);
 PushFilter(1,&filter,&filter);
    PushFilterOps(0,0,0);
 int n;
    if (report.items.first == 0) n=0;
    else n=report.items.last-report.items.first;
 nxScene->overlapSphereShapes(sphere,NX_ALL_SHAPES,n,0,&report,0xffffffff,(NxGroupsMask*)&filter,true);
 PopFilterOps();
    PopFilter();
 NxShape** end;
    NxShape** begin;
 ((Core*)&report.items)->GetVectorRange(&begin,&end);
 NxShape** it=begin;
    while (it!=end) {
  Math::CollisionOutputParameter e;
  NxActor* actor=&(*it)->getActor();
    PhysicsObject* owner=GetActorOwner(actor);
 
    if (owner) { e.unk24=owner->f48();
    e.unk4|=8;
    }
  e.unk20=mask;
    e.unk4|=4;
    e.unk28=GetActorObjectId(actor);
    e.unk4|=16;
    e.unk34=GetActorRoomId(actor);
    e.unk38=GetActorSoundMaterial(actor);
   
    hits->push_back(e);
    ++it;
 }
 int count;
    if (hits->first == 0) count=0;
    else count=hits->last-hits->first;
    return (unsigned)count > 0;
}
