#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray;
template<class T> struct CheckedDynIter {
 const ECDynArray<T>* _Mycont;
 T* _Myptr;
 __forceinline CheckedDynIter(T* p, const ECDynArray<T>* c) {
  if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
  _Mycont=c; _Myptr=p;
 }
 __forceinline CheckedDynIter operator-(int off) const {
  CheckedDynIter tmp=*this;
  if (!tmp._Mycont) _invalid_parameter_noinfo();
  if (!(tmp._Myptr-off <= tmp._Mycont->last && tmp._Myptr-off >= tmp._Mycont->first)) _invalid_parameter_noinfo();
  tmp._Myptr-=off;
  return tmp;
 }
 __forceinline T& operator*() const {
  if (!_Mycont) _invalid_parameter_noinfo();
  if (!(_Myptr < _Mycont->last)) _invalid_parameter_noinfo();
  return *_Myptr;
 }
};
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last; T* capacity;
 __forceinline int size() const { return first == 0 ? 0 : (int)(last-first); }
 __forceinline T* begin() {
  if(size()) { CheckedDynIter<T> it(first,this); return &*it; }
  return 0;
 }
 __forceinline T* end() {
  if(size()) { CheckedDynIter<T> it(last,this); return &*(it-1)+1; }
  return 0;
 }
 void DeleteAll(bool);
};
}
namespace Physics {
class PhysicsActor {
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
    virtual NxActor* GetNxActor(unsigned int index);
    virtual void ReleaseOwner();
    virtual void RemoveFromScene();
};

class PhysicsScene {
public:
 int pad0[0x114/4];
 ECBase::ECDynArray<PhysicsActor*> queue;
 void RemoveVariableSetsOfActor(NxActor*);
 void ProcessQueuedObjectReleases();
};
}
// FUNCTION: 0x00829E90
void Physics::PhysicsScene::ProcessQueuedObjectReleases() {
 ECBase::ECDynArray<PhysicsActor*>& q=queue;
 PhysicsActor** cur=q.begin();
 while(cur != q.end()) {
  for(unsigned int i=0; (*cur)->GetNxActor(i); ++i)
   RemoveVariableSetsOfActor((*cur)->GetNxActor(i));
  ++cur;
 }
 q.DeleteAll(false);
}
