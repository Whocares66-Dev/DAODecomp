extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Physics {
class PhysicsScene;
class PhysicsCloth { public: void AttachToShapes(); };
}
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
class IPhysicsObject {};
class PhysicsObject : public IPhysicsObject { public:
 virtual ~PhysicsObject();
 virtual void GetMemoryFootprint();
 virtual void vf08();
 virtual void CreateActor();
 virtual void* FindActorByLooseName(void* name);
 virtual void ReleaseActor(void* actor);
 virtual void RemoveActor(void* actor);
 virtual void CreateCloth();
 virtual void ReleaseCloth();
 virtual int HasActorsOrCloths();
 virtual void CreateJoints();
 virtual void CreateLinkedObjects();
 virtual void AttachCloths();
 PhysicsScene* scene;
 int unk8[4];
 ECBase::ECDynArray<PhysicsCloth*> cloths;
};
}
// FUNCTION: 0x00839600
void Physics::PhysicsObject::AttachCloths() {
 PhysicsCloth** it = cloths.firstPtr();
 while (it != cloths.endPtr()) { (*it)->AttachToShapes(); ++it; }
}
