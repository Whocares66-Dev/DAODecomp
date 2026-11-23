#define NOMINMAX


#include "ECBase/ECString.h"


#ifndef WIN32
#define WIN32
#endif

class NxShape;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {

template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last; T* cap;
 struct iterator {
  ECDynArray* owner; T* ptr;
  __forceinline iterator(T* p, ECDynArray* v) { if (!(v && v->first <= p && p <= v->last)) _invalid_parameter_noinfo(); owner=v; ptr=p; }
  __forceinline T& operator*() const { if (!owner) _invalid_parameter_noinfo(); if (!(ptr < owner->last)) _invalid_parameter_noinfo(); return *ptr; }
  __forceinline iterator& operator+=(int n) { if (!owner) _invalid_parameter_noinfo(); if (!(ptr+n <= owner->last && ptr+n >= owner->first)) _invalid_parameter_noinfo(); ptr+=n; return *this; }
  __forceinline iterator operator-(int n) const { iterator tmp=*this; tmp+=-n; return tmp; }
 };
 __forceinline unsigned size() const { return first==0 ? 0 : last-first; }
 __forceinline iterator begin() { return iterator(first,this); }
 __forceinline iterator end() { return iterator(last,this); }
 __forceinline T& front() { return *begin(); }
 __forceinline T& back() { return *(end()-1); }

 __forceinline T* Begin() { return size() ? &front() : 0; }
 __forceinline T* End() { return size() ? &back()+1 : 0; }
};}
class Physics { public:
 class PhysicsActor { public: int pad0[0x4c/4]; ECBase::ECDynArray<NxShape*> v4C; struct ShapeRef { NxShape* ptr; ShapeRef(NxShape* p):ptr(p){} }; ShapeRef FindShapeByName(const ECBase::ECString& name); };
 ECBase::ECString& GetShapeName(ECBase::ECString*);
};
#pragma strict_gs_check(on)
// FUNCTION: 0x0081EBB0
Physics::PhysicsActor::ShapeRef Physics::PhysicsActor::FindShapeByName(const ECBase::ECString& name) {
 ECBase::ECString s;
 if (name.size() > 0) {
  for (NxShape** it=v4C.Begin(); it!=v4C.End(); ++it) {
   if (((Physics*)it)->GetShapeName(&s) == name) return ShapeRef(*it);
  }
 }
 return ShapeRef(0);
}
