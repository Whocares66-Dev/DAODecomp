#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#include <NxQuat.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Core { class Core { public: template<class T> int VectorIndexOf(T* value); }; }
namespace Physics { template<class T> class PhysicsNxActorVariableSet { public: virtual ~PhysicsNxActorVariableSet(); }; }
namespace ECBase {
template<class T> struct ECDynArray : public Core::Core {
 int unk0; T* first; T* last; T* end; static T s_default;
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
 T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return first[n]; }
 T* At(unsigned int index) { if (index < size()) return &(*this)[index]; return &s_default; }
};
}
namespace Physics {
class VariableSetPool { public:
 char pad0[0x10]; ECBase::ECDynArray<PhysicsNxActorVariableSet<NxQuat>*> slots; unsigned int inUse; Multithreading::Mutex mutex;
 void Release(void** slot);
};
}
// FUNCTION: 0x00823580
void Physics::VariableSetPool::Release(void** effectSlot)
{
 unsigned int idx;
 Multithreading::ScopedLock lock(&mutex, false);
 lock.Lock(-1);
 idx = slots.VectorIndexOf((unsigned int*)effectSlot);
 if (idx == 0xffffffff) return;
 if (idx >= inUse) return;
 PhysicsNxActorVariableSet<NxQuat>** slot = (PhysicsNxActorVariableSet<NxQuat>**)effectSlot;
 (*slot)->~PhysicsNxActorVariableSet();
 inUse = inUse - 1;
 *slots.At(idx) = *slots.At(inUse);
 *slots.At(inUse) = *slot;
 *slot = 0;
}
