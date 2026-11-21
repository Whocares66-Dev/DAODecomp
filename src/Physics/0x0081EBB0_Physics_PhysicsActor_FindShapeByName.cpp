#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring { public: wstring(); ~wstring(); int unk0; wchar_t buf[8]; unsigned length; unsigned capacity; };
template<class T> class vector {
public:
 int unk0; T* first; T* last; T* cap;
 struct iterator {
  vector* owner; T* ptr;
  iterator(T* p, vector* v) { if (!(v && v->first <= p && p <= v->last)) _invalid_parameter_noinfo(); owner=v; ptr=p; }
  T& operator*() const { if (!owner) _invalid_parameter_noinfo(); if (!(ptr < owner->last)) _invalid_parameter_noinfo(); return *ptr; }
  iterator& operator+=(int n) { if (!owner) _invalid_parameter_noinfo(); if (!(ptr+n <= owner->last && ptr+n >= owner->first)) _invalid_parameter_noinfo(); ptr+=n; return *this; }
  iterator operator-(int n) const { iterator tmp=*this; tmp+=-n; return tmp; }
 };
 unsigned size() const { return first==0 ? 0 : last-first; }
 iterator begin() { return iterator(first,this); }
 iterator end() { return iterator(last,this); }
 T& front() { return *begin(); }
 T& back() { return *(end()-1); }
};
}
namespace ECBase {
class ECString { public: int pad[5]; unsigned length; bool operator==(const ECString&); };
template<class T> class ECDynArray:public std::vector<T> { public:
 T* Begin() { return size() ? &front() : 0; }
 T* End() { return size() ? &back()+1 : 0; }
};
}
class Physics { public:
 class PhysicsActor { public: int pad0[0x4c/4]; ECBase::ECDynArray<NxShape*> v4C; struct ShapeRef { NxShape* ptr; ShapeRef(NxShape* p):ptr(p){} }; ShapeRef FindShapeByName(const ECBase::ECString& name); };
 ECBase::ECString& GetShapeName(std::wstring*);
};
// FUNCTION: 0x0081EBB0
Physics::PhysicsActor::ShapeRef Physics::PhysicsActor::FindShapeByName(const ECBase::ECString& name) {
 std::wstring s;
 if (name.length > 0) {
  for (NxShape** it=v4C.Begin(); it!=v4C.End(); ++it) {
   if (((Physics*)it)->GetShapeName(&s) == name) return ShapeRef(*it);
  }
 }
 return ShapeRef(0);
}
