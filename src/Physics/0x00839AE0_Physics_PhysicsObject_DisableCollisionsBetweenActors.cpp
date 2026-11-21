#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
 void* unused; T* first; T* last; T* finish;
 struct iterator {
  vector* owner; T* ptr;
  __forceinline iterator(vector* v, T* p): owner(v), ptr(p) { if (v->first > v->last) _invalid_parameter_noinfo(); }
  __forceinline bool operator!=(const iterator& x) const { if (owner != x.owner) _invalid_parameter_noinfo(); return ptr != x.ptr; }
  __forceinline T& operator*() const { if (ptr >= owner->last) _invalid_parameter_noinfo(); return *ptr; }
  __forceinline iterator& operator++() { if (ptr >= owner->last) _invalid_parameter_noinfo(); ++ptr; return *this; }
 };
 __forceinline iterator begin() { return iterator(this,first); }
 __forceinline iterator end() { return iterator(this,last); }
};
}
namespace Physics {
class PhysicsScene { public: char pad0[0x24]; NxScene* nxScene; };
class PhysicsActor { public:
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6c(); virtual NxActor* vf70(int);
};
template<class T> struct PtrVec { int unk0; T* first; T* last; T* end; };
class PhysicsObject { public: virtual ~PhysicsObject(); void DisableCollisionsBetweenActors(); PhysicsScene* scene; std::vector<PhysicsActor*> actors; };
}
// FUNCTION: 0x00839AE0
void Physics::PhysicsObject::DisableCollisionsBetweenActors() {
 if (!scene) return;
 NxScene* nx = scene->nxScene;
 if (!nx) return;
 for (std::vector<PhysicsActor*>::iterator i = actors.begin(); i != actors.end(); ++i) {
  for (std::vector<PhysicsActor*>::iterator j = actors.begin(); j != actors.end(); ++j) {
   if (i != j) {
    NxActor* a = (*i)->vf70(0);
    NxActor* b = (*j)->vf70(0);
    nx->setActorPairFlags(*a, *b, 1);
   }
  }
 }
}

