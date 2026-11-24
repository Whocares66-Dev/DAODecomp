#ifndef WIN32
#define WIN32
#endif
extern "C" void __cdecl _invalid_parameter_noinfo();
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
namespace Physics { class PhysicsCloth; }
// Complete the shared header's scene prefix with the members used here.
// The final nested type consumes the header's remaining union terminator.
#define nxScene nxScene; }; int pad28[(0x124-0x28)/4]; ECBase::ECDynArray<PhysicsCloth*> clothQueue; void RemoveVariableSetsOfCloth(NxCloth*); void ProcessQueuedClothReleases(); struct SceneDeclarationEnd { typedef int unused
#include "Physics/PhysicsCloth.h"
#include "Physics/PhysicsScene.h"
#undef nxScene
// FUNCTION: 0x00829F70
void Physics::PhysicsScene::ProcessQueuedClothReleases() {
 ECBase::ECDynArray<PhysicsCloth*>& q=clothQueue;
 PhysicsCloth** cur=q.begin();
 while(cur != q.end()) {
  NxCloth* c=(*cur)->nxCloth;
  if(c) { RemoveVariableSetsOfCloth(c); nxScene->releaseCloth(*c); (*cur)->nxCloth=0; }
  NxClothMesh* m=(*cur)->nxClothMesh;
  if(m) { nxScene->getPhysicsSDK().releaseClothMesh(*m); (*cur)->nxClothMesh=0; }
  ++cur;
 }
 q.DeleteAll(false);
}
