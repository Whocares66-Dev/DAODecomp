#include "GUI/FloatyPool.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "OffscreenIndicatorFloaty.h"  // verified class header (tools/adopt.py)
#include <ECBase/ECDynArray.h>
#include <new>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Core { class Core { public: template<class T> int VectorIndexOf(T* value); }; }
namespace Multithreading {


}
namespace GUI {

namespace GUI {

template class FloatyPool<OffscreenIndicatorFloaty>;
}

// From src/GUI/0x0063C9C0_GUI_FloatyPool_Release.cpp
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

// From src/GUI/0x0063E2B0_GUI_FloatyPool_AcquireAndConstruct.cpp
// FUNCTION: 0x0063E2B0
template <>
OffscreenIndicatorFloaty* GUI::FloatyPool<OffscreenIndicatorFloaty>::AcquireAndConstruct()
{
    OffscreenIndicatorFloaty* p = Acquire();
    if (p != 0) {
        new (p) OffscreenIndicatorFloaty();
    }
    return p;
}
