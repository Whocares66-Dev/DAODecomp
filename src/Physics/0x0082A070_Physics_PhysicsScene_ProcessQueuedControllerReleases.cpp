#include "Physics/PhysicsControllerHitReport.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
// Keep the repository matrix declaration from shadowing the complete SDK type.
#define NxMat34 NxRepositoryMat34
#include <NxMat34.h>
#undef NxMat34
#include <../../Foundation/include/NxMat34.h>
// The verified callback declaration differs from the SDK callback interface.
#define NxUserControllerHitReport NxSDKUserControllerHitReport
#include <NxController.h>
#undef NxUserControllerHitReport
#include <NxControllerManager.h>

// PhysX 2.8.1 defines the callback base destructor as an empty inline method.
inline NxUserControllerHitReport::~NxUserControllerHitReport() {}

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
 __forceinline T* Begin() {
  if(size()) { CheckedDynIter<T> it(first,this); return &*it; }
  return 0;
 }
 __forceinline T* End() {
  if(size()) { CheckedDynIter<T> it(last,this); return &*(it-1)+1; }
  return 0;
 }
 void DeleteAll(bool);
};
}
namespace ECMemory {
void __cdecl operator_delete(void* p);
}

namespace Physics {
class IPhysicsControllerCapsule {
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
    virtual NxController* vf60();
};
}

namespace Physics {
class PhysicsScene {
public:
    char pad0[0x28];
    NxControllerManager* controllerManager;
    char pad1[0x134 - 0x2C];
    ECBase::ECDynArray<IPhysicsControllerCapsule*> queue134;
    void ProcessQueuedControllerReleases();
};
}

// FUNCTION: 0x0082A070
namespace Physics {
void PhysicsScene::ProcessQueuedControllerReleases()
{
    IPhysicsControllerCapsule** cur = queue134.Begin();
    for (;;) {
        IPhysicsControllerCapsule** end = queue134.End();
        if (cur == end) break;
        NxController* c = (*cur)->vf60();
        if (c != 0) {
            void* p = c->getUserData();
            if (p != 0) {
                ((PhysicsControllerHitReport*)((char*)p + 4))->PhysicsControllerHitReport::~PhysicsControllerHitReport();
                ECMemory::operator_delete(p);
            }
            controllerManager->releaseController(*c);
        }
        cur = cur + 1;
    }
    queue134.DeleteAll(false);
}
}

