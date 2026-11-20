#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace ECBase {
template<class T> class ECDynArray {
public:
 T* m_first; T* m_last; T* m_end;
 static T s_default;
 __forceinline unsigned size() const { return m_first == 0 ? 0 : (unsigned)(m_last - m_first); }
 __forceinline T& at(unsigned i) {
  if (!(i < size())) _invalid_parameter_noinfo();
  return *(m_first + i);
 }
 __forceinline T& operator[](unsigned i) {
  if (i < size()) return at(i);
  return s_default;
 }
};
}
namespace Physics {
class PhysicsScene { public: void SetActorGlobalOrientation(NxActor*, const NxQuat*); };
void* __cdecl ToNxQuat(void*, void*);
class PhysicsActor {
public:
 void SetGlobalOrientation(void* quat);
 int pad0[2]; PhysicsScene* scene; int pad0C;
 ECBase::ECDynArray<NxActor*> actors;
};
}
// FUNCTION: 0x0081E7F0
void Physics::PhysicsActor::SetGlobalOrientation(void* quat) {
 for (unsigned i = 0; i < actors.size(); ++i) {
  NxActor*& actor = actors[i];
  NxQuat out;
  const NxQuat* q = (NxQuat*)ToNxQuat(&out, quat);
  scene->SetActorGlobalOrientation(actor, q);
 }
}
