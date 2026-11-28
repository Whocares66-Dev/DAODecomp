#pragma once
// GUI::FloatyPool<T>: the chunk pool the floaty layer keeps one of per floaty
// kind (StatsFloaty, MessageFloaty, IconFloaty, ActionBarFloaty,
// OffscreenIndicatorFloaty, DebugWorldSpaceTextFloaty), the same shape as
// ChunkPool<N>. Layout proven by the constructor 0x0063DE60 (items +0x10, count
// +0x20, Mutex +0x24); sizeof is 0x44 with the Mutex as declared, while the
// library's data rows put the statics 0x48 apart (the Mutex tail is unproven).
#include <stddef.h>
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/ScopedLock.h"

namespace GUI
{
template <class T> class FloatyPool
{
  public:
    FloatyPool(unsigned int n);    // 0x0063DE60 (StatsFloaty) and the other kinds
    ~FloatyPool();                 // 0x0063CEA0 ...
    bool Grow(unsigned int n);     // 0x0063D340 ...
    T *Acquire();                  // 0x0063D3F0 ...
    T *AcquireAndConstruct();      // 0x0063DEF0 ...
    void Release(void *floatyRef); // 0x0063C540 ...
    void ReleaseAll();             // 0x0063CC00 ...

    ECBase::ECDynArray<void *> chunks; // +0x00 raw allocations made by Grow
    ECBase::ECDynArray<T *> items;     // +0x10 one slot per floaty; the first `count` are in use
    unsigned int count;                // +0x20
    Multithreading::Mutex mutex;       // +0x24
};
} // namespace GUI

// sizeof does not depend on T
namespace GUI
{
struct FloatyPoolProbe;
}
typedef char FloatyPool_size_0x44[sizeof(GUI::FloatyPool<GUI::FloatyPoolProbe>) == 0x44 ? 1 : -1];
typedef char FloatyPool_items_0x10[offsetof(GUI::FloatyPool<GUI::FloatyPoolProbe>, items) == 0x10 ? 1 : -1];
typedef char FloatyPool_count_0x20[offsetof(GUI::FloatyPool<GUI::FloatyPoolProbe>, count) == 0x20 ? 1 : -1];
typedef char FloatyPool_mutex_0x24[offsetof(GUI::FloatyPool<GUI::FloatyPoolProbe>, mutex) == 0x24 ? 1 : -1];
