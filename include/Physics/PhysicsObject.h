#pragma once
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma include_alias("NxConvexForceFieldShapeDesc.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Physics/include/NxConvexForceFieldShapeDesc.h")
#include <NxScene.h>
#include <NxActor.h>
#include <vector>
#include <string>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Physics { class PhysicsActor; class PhysicsCloth; class ShapePrototype; }
namespace std {
template<> class vector<Physics::ShapePrototype*> {
public:
 Physics::ShapePrototype** first; Physics::ShapePrototype** last; Physics::ShapePrototype** end; static Physics::ShapePrototype* s_default;
 __forceinline unsigned size() const { if(first==0) return 0; return last-first; }
 __forceinline Physics::ShapePrototype*& at(unsigned i) const { if(!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline Physics::ShapePrototype*& operator[](unsigned i) const { if(i<size()) return at(i); return s_default; }
};
}
class Quaternion {
public:
 float x,y,z,w;
 Quaternion* Conjugate(Quaternion* __restrict out);
 void Normalize();
 static Quaternion Multiply(const Quaternion&,const Quaternion&);
};
#if defined(IMemoryFootprint)
namespace Graphics {
class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(int*,int*) = 0; };
}
#else
#include "Graphics/IMemoryFootprint.h"
#endif
namespace ECBase {
class ECString {
public:
 int proxy;
 union { wchar_t buf[8]; wchar_t* ptr; } u;
 unsigned size, cap;
 bool operator==(void*);
 __forceinline const wchar_t* data() const { if (cap >= 8) return u.ptr; return u.buf; }
 __forceinline wchar_t operator[](unsigned i) const { if (i <= size) return data()[i]; return 0; }
};
template<class T> class ECDynArray : public std::_Container_base {
public:
 int proxy; T* _Myfirst; T* _Mylast; T* _Myend;
 typedef std::_Vector_iterator<T, std::allocator<T> > iterator;
 __forceinline iterator begin() { return iterator(_Myfirst,this); }
 __forceinline iterator end() { return iterator(_Mylast,this); }
 __forceinline T& front() { return *begin(); }
 __forceinline T& back() { return *(end()-1); }
 static T s_default;
 __forceinline unsigned size() const { return _Myfirst == 0 ? 0 : _Mylast-_Myfirst; }
 __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(_Myfirst+i); }
 __forceinline T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; }
 __forceinline T* GetAt(unsigned i) { return i < size() ? &at(i) : &s_default; }
 void Clear(bool);
 T* GetData() { return size() ? &front() : 0; }
 T* GetEnd() { return size() ? &back()+1 : 0; }
 struct Iter {
  ECDynArray* owner; T* ptr;
  __forceinline Iter(ECDynArray* v,T* p):owner(v),ptr(p) {}
  __forceinline Iter& operator-=(int n) { if (ptr-n > owner->_Mylast || ptr-n < owner->_Myfirst) _invalid_parameter_noinfo(); ptr-=n; return *this; }
  __forceinline Iter operator-(int n) const { Iter t=*this; t-=n; return t; }
  __forceinline T& operator*() { if(ptr >= owner->_Mylast) _invalid_parameter_noinfo(); return *ptr; }
 };
 struct RangeIterator {
  ECDynArray* owner; T* ptr;
  __forceinline RangeIterator(T* p,ECDynArray* a):owner(a),ptr(p) { if (!(a && a->_Myfirst <= p && p <= a->_Mylast)) _invalid_parameter_noinfo(); }
  __forceinline RangeIterator& operator+=(int n) { if(!owner) _invalid_parameter_noinfo(); if (!(ptr+n <= owner->_Mylast && ptr+n >= owner->_Myfirst)) _invalid_parameter_noinfo(); ptr+=n; return *this; }
  __forceinline RangeIterator& operator-=(int n) { return *this += -n; }
  __forceinline RangeIterator operator-(int n) const { RangeIterator tmp=*this; return tmp-=n; }
  __forceinline T& operator*() const { if(!owner) _invalid_parameter_noinfo(); if(!(ptr < owner->_Mylast)) _invalid_parameter_noinfo(); return *ptr; }
 };
 __forceinline T* firstPtr() { if(size()) return &*RangeIterator(_Myfirst,this); return 0; }
 __forceinline T* endPtr() { return size() ? &*(RangeIterator(_Mylast,this)-1)+1 : 0; }
 __forceinline T* positionBegin() {
  T* p=_Myfirst; if(p!=0) { if(size()!=0) { if(p>_Mylast) _invalid_parameter_noinfo(); if(p>=_Mylast) _invalid_parameter_noinfo(); return p; } } return 0;
 }
 __forceinline T* positionEnd() {
  T* f=_Myfirst; if(f!=0) { T* l=_Mylast; if(size()!=0) { if(f>l) _invalid_parameter_noinfo(); struct {T* volatile a;T* volatile b;} sv; T* old=l; sv.b=old; if(old-1>_Mylast || old-1<_Myfirst) _invalid_parameter_noinfo(); T* p=l-1; if(p>=_Mylast) _invalid_parameter_noinfo(); return p+1; } } return 0;
 }
 T* orientationBegin() { T* f=_Myfirst; if((f==0?0:(int)(_Mylast-f))!=0) { if(f>_Mylast) _invalid_parameter_noinfo(); if(f>=_Mylast) _invalid_parameter_noinfo(); return f; } return 0; }
 T* orientationEnd(T* volatile& saved) { T* f=_Myfirst; if((f==0?0:(int)(_Mylast-f))!=0) { T* l=_Mylast; if(f>l) _invalid_parameter_noinfo(); saved=l; if(l-1>_Mylast||l-1<_Myfirst) _invalid_parameter_noinfo(); T* p=l-1; if(p>=_Mylast) _invalid_parameter_noinfo(); return p+1; } return 0; }
};
}
namespace std {
template<> class vector<Physics::PhysicsActor*> : public ECBase::ECDynArray<Physics::PhysicsActor*> {
public:
 vector(unsigned);
 ~vector() { _Tidy(); }
 void _Tidy() throw();
 void push_back(Physics::PhysicsActor* const&);
 bool empty() const;
};
template<> class vector<Physics::PhysicsCloth*> : public ECBase::ECDynArray<Physics::PhysicsCloth*> {
public:
 vector(unsigned);
 ~vector() { _Tidy(); }
 void _Tidy() throw();
 void push_back(Physics::PhysicsCloth* const&);
 bool empty() const;
};
}

namespace Core {
class VectorRangeBase { public: void GetVectorRange(void**,void**); };
class Vector { public: template<class T> void VectorRemoveValue(T&); };
struct VectorStub { void VectorRemoveValue(void* const&); };
}
namespace Physics {
class PhysicsObject;
class PhysicsScene {
public:
 virtual void vf00();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void vf30();
 virtual void vf34();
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
 virtual bool vf78();
 char pad4[0x20]; NxScene* nxScene;
 void QueueObjectRelease(void*);
 void QueueObjectRelease(PhysicsActor*);
 void QueueClothRelease(PhysicsCloth*);
};
class IPhysicsObject : public Graphics::IMemoryFootprint {
public:
 IPhysicsObject() {}
 ~IPhysicsObject() {}
 PhysicsScene* scene;
};
class PhysicsOwner {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14();
 virtual void* FindActorBySimulatableNodeName(void*);
 virtual void vf1C(); virtual unsigned vf20();
};
class PhysicsFound { public: virtual void vf0(); virtual void vf1(); virtual void* vf2(); };
class PhysicsShape;
struct ShapeRef { PhysicsShape* ptr; ShapeRef():ptr(0) {} PhysicsShape* Get() const { return ptr; } };
class ShapePrototype { public: int unk0; int kind; };
class RigidBodyPrototype {
public:
 char pad0[8];
 std::vector<ShapePrototype*> shapes;
 char pad1[0x50-8-12]; int state; char pad2[0x60-0x54]; int field60;
};
class PhysicsActor {
public:
 virtual ~PhysicsActor();
 virtual void GetMemoryFootprint(int*,int*) const;
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void SetKinematic(bool);
 virtual void vf34();
 virtual void vf38();
 virtual bool vf3C();
 virtual void vf40();
 virtual void vf44();
 virtual void vf48();
 virtual void vf4C();
 virtual void vf50();
 virtual void vf54();
 virtual void AddGroupsMaskBits(unsigned,bool);
 virtual void vf5C();
 virtual void vf60();
 virtual int GetGroupsMask();
 virtual void vf68();
 virtual void vf6C();
 virtual NxActor* vf70(int);
 virtual void vf74();
 virtual void vf78();
 virtual void SetRoomId(int);
 virtual int vf80();
 virtual ECBase::ECString* GetName();
 char pad4[0xc8];
 PhysicsActor(int,int);
 void Create(RigidBodyPrototype*,void*,int,int);
 void CreateJoints(); void CreateTriggerShapes(float); ShapeRef FindShapeByName(void*); void CreateLinkedObjects();
 void SetGlobalPosition(float*); void SetGlobalOrientation(Quaternion*);
};
class ClothDesc { public: char pad0[0x68]; int meshRef; };
class PhysicsCloth {
public:
 virtual void vf00();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void vf30();
 virtual void vf34();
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
 virtual void SetGroupsMask(unsigned);
 int pad4[8];
 PhysicsCloth(void*,void*,PhysicsObject*,void*);
 bool Create(int); void AttachToShapes();
};
typedef std::vector<PhysicsActor*> PhysicsActorVec;
}
namespace Physics {
class PhysicsObject : public Physics::IPhysicsObject {
public:
    virtual ~PhysicsObject();  // slot 0, 0x0082B970
    virtual void GetMemoryFootprint(int* bytes, int* other);  // override slot 1, matched, 0x00839220
    virtual void vf08();  /* new slot 2, not yet matched */
    virtual Physics::PhysicsActor* CreateActor(Physics::RigidBodyPrototype* desc, int param2, bool flag);  // new slot 3, matched, 0x00839DA0
    virtual Physics::PhysicsActor* FindActorByLooseName(const ECBase::ECString& name);  // new slot 4, matched, 0x008398F0
    virtual void ReleaseActor(void* actor);  // new slot 5, matched, 0x00839BD0
    virtual void RemoveActor(void* actor);  // new slot 6, matched, 0x00839C00
    virtual Physics::PhysicsCloth* CreateCloth(ClothDesc* desc, Physics::PhysicsCloth* arg2, void* meshData);  // new slot 7, matched, 0x00839F10
    virtual /*?*/ void ReleaseCloth(/* signature not read: see the disassembly */);  /* new slot 8, not yet matched */
    virtual int HasActorsOrCloths();  // new slot 9, matched, 0x00838FF0
    virtual void CreateJoints();  // new slot 10, matched, 0x00839020
    virtual void CreateLinkedObjects();  // new slot 11, matched, 0x00839560
    virtual void AttachCloths();  // new slot 12, matched, 0x00839600
    virtual int GetColumnCount();  // new slot 13, matched, 0x004ECF70
    virtual void vf38();  /* new slot 14, not yet matched */
    virtual void SetPosition(float* pos);  // new slot 15, matched, 0x008393B0
    virtual void SetOrientation(Quaternion* q, Quaternion* other);  // new slot 16, matched, 0x00839470
    virtual void SetKinematic();  // new slot 17, matched, 0x008396A0
    virtual void SetDynamic();  // new slot 18, matched, 0x00839740
    virtual void AddGroupsMaskBits(unsigned int bits);  // new slot 19, matched, 0x008397F0
    virtual int GetGroupsMask();  // new slot 20, matched, 0x00839080
    virtual unsigned int GetCombinedGroupsMask();  // new slot 21, matched, 0x008390E0
    virtual void SetGroupsMask(unsigned int mask);  // new slot 22, matched, 0x008398A0
    virtual void CreateTriggerShapes(float radius);  // new slot 23, matched, 0x00839140
    virtual unsigned int GetActorNames(std::vector<std::wstring>* names);  // new slot 24, matched, 0x00839FC0
    virtual void* FindActorByName(void* name);  // new slot 25, matched, 0x008392B0
    virtual void DisableCollisionsBetweenActors();  // new slot 26, matched, 0x00839AE0
    virtual void SetRoomId(int roomId);  // new slot 27, matched, 0x00839340
    virtual void* FindActorBySimulatableNodeName(void* arg);  // new slot 28, matched, 0x0082B950
    PhysicsObject(PhysicsScene* scene, void* owner);
    ShapeRef FindShapeByName(void* name);
    std::vector<PhysicsActor*> actors;
    std::vector<PhysicsCloth*> cloths;
    PhysicsOwner* owner;
    int unk2C;
};
}
