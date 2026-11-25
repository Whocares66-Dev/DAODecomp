#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "OffscreenIndicatorFloaty.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

#include <ECBase/ECDynArray.h>
namespace Core { class Core { public: template<class T> int VectorIndexOf(T* value); }; }
namespace Multithreading {


}
namespace GUI {
template<class T> class FloatyPool { public: char pad0[0x10]; ECBase::ECDynArray<T*> items; unsigned int count; Multithreading::Mutex mutex; void Release(void*); };
// FUNCTION: 0x0063C9C0
template<class T> void FloatyPool<T>::Release(void* floatyRef) {
 unsigned int idx;
 Multithreading::ScopedLock lock(&mutex, false);
 lock.Lock(-1);
 idx = ((Core::Core*)&items)->VectorIndexOf((unsigned int*)floatyRef);
 if (idx == 0xffffffff) return;
 if (idx >= count) return;
 T** slot = (T**)floatyRef;
 (*slot)->~T();
 count = count - 1;
 *items.GetOrDefault(idx) = *items.GetOrDefault(count);
 *items.GetOrDefault(count) = *slot;
 *slot = 0;
}
template void FloatyPool<OffscreenIndicatorFloaty>::Release(void*);
}
