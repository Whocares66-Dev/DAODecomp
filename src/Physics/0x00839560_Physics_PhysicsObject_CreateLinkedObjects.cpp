extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Physics { class PhysicsActor { public: void CreateLinkedObjects(); }; }
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last;
 struct iterator {
  ECDynArray* owner; T* ptr;
  __forceinline iterator(T* p, ECDynArray* a) : owner(a), ptr(p) { if (!(a && a->first <= p && p <= a->last)) _invalid_parameter_noinfo(); }
  __forceinline iterator& operator+=(int n) { if (!owner) _invalid_parameter_noinfo(); if (!(ptr+n <= owner->last && ptr+n >= owner->first)) _invalid_parameter_noinfo(); ptr += n; return *this; }
  __forceinline iterator& operator-=(int n) { return *this += -n; }
  __forceinline iterator operator-(int n) const { iterator tmp=*this; return tmp-=n; }
  __forceinline T& operator*() const { if (!owner) _invalid_parameter_noinfo(); if (!(ptr < owner->last)) _invalid_parameter_noinfo(); return *ptr; }
 };
 __forceinline unsigned int size() const { if (!first) return 0; return last-first; }
 __forceinline iterator begin() { return iterator(first,this); }
 __forceinline iterator end() { return iterator(last,this); }
 __forceinline T* firstPtr() { if (size()) return &*iterator(first,this); return 0; }
 __forceinline T* endPtr() { return size() ? &*(iterator(last,this)-1)+1 : 0; }
 __forceinline T& front() { return *begin(); }
 __forceinline T& back() { return *(end()-1); }
};
}
namespace Physics {
class PhysicsObject { public:
 virtual ~PhysicsObject(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual int HasActorsOrCloths(); virtual void CreateJoints(); virtual void CreateLinkedObjects();
 int scene; ECBase::ECDynArray<PhysicsActor*> actors;
};
}
// FUNCTION: 0x00839560
void Physics::PhysicsObject::CreateLinkedObjects() {
 PhysicsActor** it = actors.firstPtr();
 while (it != actors.endPtr()) { (*it)->CreateLinkedObjects(); ++it; }
}





