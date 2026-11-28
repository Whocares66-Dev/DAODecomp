#include "GUI/FloatyPool.h"

#include <new>

#include "ActionBarFloaty.h"
#include "DebugWorldSpaceTextFloaty.h"
#include "IconFloaty.h"
#include "MessageFloaty.h"
#include "StatsFloaty.h"
#include "OffscreenIndicatorFloaty.h"
#include "dao_vc8_intrin.h"

#pragma intrinsic(_ReadWriteBarrier)

// These member calls remain out of line in the executable.
template <> int ECBase::ECDynArray<unsigned int>::IndexOf(const unsigned int &);
template <> void std::vector<void *>::push_back(void *const &);
template <> void std::vector<unsigned int>::resize(size_type);
template <> void std::vector<DebugWorldSpaceTextFloaty *>::resize(size_type);

template <> StatsFloaty *&ECBase::ECDynArray<StatsFloaty *>::operator[](unsigned int);
template <> MessageFloaty *&ECBase::ECDynArray<MessageFloaty *>::operator[](unsigned int);
template <> IconFloaty *&ECBase::ECDynArray<IconFloaty *>::operator[](unsigned int);
template <> ActionBarFloaty *&ECBase::ECDynArray<ActionBarFloaty *>::operator[](unsigned int);
template <> OffscreenIndicatorFloaty *&ECBase::ECDynArray<OffscreenIndicatorFloaty *>::operator[](unsigned int);
template <> DebugWorldSpaceTextFloaty *&ECBase::ECDynArray<DebugWorldSpaceTextFloaty *>::operator[](unsigned int);

template <> std::vector<void *>::size_type std::vector<void *>::size() const;
template <> ECBase::ECDynArray<void *>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<StatsFloaty *>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<MessageFloaty *>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<IconFloaty *>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<ActionBarFloaty *>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<OffscreenIndicatorFloaty *>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<DebugWorldSpaceTextFloaty *>::ECDynArray(unsigned int);

namespace
{

// The growth loop keeps its byte offset in the stack slot used by push_back.
template <class T>
__forceinline void SlotAtOffset(ECBase::ECDynArray<T> &array, unsigned int index,
                                const volatile unsigned int &byteOffset, T *&slot)
{
    if (index < array.InlineSize())
    {
        slot = array.RawFirst();
        _ReadWriteBarrier();
        slot = reinterpret_cast<T *>(reinterpret_cast<char *>(slot) + byteOffset);
    }
    else
    {
        slot = &ECBase::ECDynArray<T>::s_default;
    }
}

} // namespace

namespace GUI
{

template <class T> void FloatyPool<T>::Release(void *floatyRef)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx =
        reinterpret_cast<ECBase::ECDynArray<unsigned int> &>(items).IndexOf(*static_cast<unsigned int *>(floatyRef));
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= count)
    {
        return;
    }
    T **slot = static_cast<T **>(floatyRef);
    (*slot)->~T();
    --count;
    *items.GetOrDefault(idx) = *items.GetOrDefault(count);
    *items.GetOrDefault(count) = *slot;
    *slot = 0;
}

// FUNCTION: 0x0063C540 GUI::FloatyPool<StatsFloaty>::Release
template void FloatyPool<StatsFloaty>::Release(void *);
// FUNCTION: 0x0063C660 GUI::FloatyPool<MessageFloaty>::Release
template void FloatyPool<MessageFloaty>::Release(void *);
// FUNCTION: 0x0063C780 GUI::FloatyPool<IconFloaty>::Release
template void FloatyPool<IconFloaty>::Release(void *);
// FUNCTION: 0x0063C8A0 GUI::FloatyPool<ActionBarFloaty>::Release
template void FloatyPool<ActionBarFloaty>::Release(void *);
// FUNCTION: 0x0063C9C0 GUI::FloatyPool<OffscreenIndicatorFloaty>::Release
template void FloatyPool<OffscreenIndicatorFloaty>::Release(void *);
// FUNCTION: 0x0063CAE0 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::Release
template void FloatyPool<DebugWorldSpaceTextFloaty>::Release(void *);

template <class T> void FloatyPool<T>::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            T **ref;
            if (i < items.InlineSize())
            {
                ref = items.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<T *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

// FUNCTION: 0x0063CC00 GUI::FloatyPool<StatsFloaty>::ReleaseAll
template void FloatyPool<StatsFloaty>::ReleaseAll();
// FUNCTION: 0x0063CC50 GUI::FloatyPool<MessageFloaty>::ReleaseAll
template void FloatyPool<MessageFloaty>::ReleaseAll();
// FUNCTION: 0x0063CCA0 GUI::FloatyPool<IconFloaty>::ReleaseAll
template void FloatyPool<IconFloaty>::ReleaseAll();
// FUNCTION: 0x0063CCF0 GUI::FloatyPool<ActionBarFloaty>::ReleaseAll
template void FloatyPool<ActionBarFloaty>::ReleaseAll();
// FUNCTION: 0x0063CD40 GUI::FloatyPool<OffscreenIndicatorFloaty>::ReleaseAll
template void FloatyPool<OffscreenIndicatorFloaty>::ReleaseAll();
// FUNCTION: 0x0063CD90 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::ReleaseAll
template void FloatyPool<DebugWorldSpaceTextFloaty>::ReleaseAll();

template <class T> FloatyPool<T>::~FloatyPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (chunks.size() > 0)
    {
        do
        {
            ::operator delete(chunks[i]);
            ++i;
        } while (i < chunks.size());
    }
}

// FUNCTION: 0x0063CEA0 GUI::FloatyPool<StatsFloaty>::~FloatyPool
template FloatyPool<StatsFloaty>::~FloatyPool();
// FUNCTION: 0x0063CF50 GUI::FloatyPool<MessageFloaty>::~FloatyPool
template FloatyPool<MessageFloaty>::~FloatyPool();
// FUNCTION: 0x0063D000 GUI::FloatyPool<IconFloaty>::~FloatyPool
template FloatyPool<IconFloaty>::~FloatyPool();
// FUNCTION: 0x0063D0B0 GUI::FloatyPool<ActionBarFloaty>::~FloatyPool
template FloatyPool<ActionBarFloaty>::~FloatyPool();
// FUNCTION: 0x0063D160 GUI::FloatyPool<OffscreenIndicatorFloaty>::~FloatyPool
template FloatyPool<OffscreenIndicatorFloaty>::~FloatyPool();
// FUNCTION: 0x0063D210 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::~FloatyPool
template FloatyPool<DebugWorldSpaceTextFloaty>::~FloatyPool();

template <class T> bool FloatyPool<T>::Grow(unsigned int n)
{
    // The pool rounds each slot up to a 16-byte stride.
    const unsigned int stride = (sizeof(T) + 15) & ~15u;
    unsigned int slots = n;
    if (slots <= 1)
    {
        slots = 1;
    }
    char *block = static_cast<char *>(::operator new(slots * stride));
    if (block == 0)
    {
        return false;
    }
    n = reinterpret_cast<unsigned int>(block);
    chunks.push_back(reinterpret_cast<void *const &>(n));
    ECBase::ECDynArray<T *> *list = &items;
    unsigned int index = list->InlineSize();
    reinterpret_cast<std::vector<unsigned int> &>(*list).resize(index + slots);
    if (slots > 0)
    {
        n = index * sizeof(T *);
        do
        {
            T **slot;
            SlotAtOffset(*list, index, n, slot);
            _ReadWriteBarrier();
            n += sizeof(T *);
            *slot = reinterpret_cast<T *>(block);
            ++index;
            block += stride;
            --slots;
        } while (slots != 0);
    }
    return true;
}

template <class T> T *FloatyPool<T>::Acquire()
{
    T *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int capacity = items.InlineSize();
        unsigned int index = count;
        if (index < capacity)
        {
            count = index + 1;
            result = *items.GetOrDefault(index);
        }
        else
        {
            if (capacity <= 1)
            {
                capacity = 1;
            }
            if (Grow(capacity))
            {
                index = count;
                count = index + 1;
                result = items[index];
            }
        }
        lock.Unlock();
    }
    return result;
}

// FUNCTION: 0x0063D340 GUI::FloatyPool<StatsFloaty>::Grow
template bool FloatyPool<StatsFloaty>::Grow(unsigned int);
// FUNCTION: 0x0063D3F0 GUI::FloatyPool<StatsFloaty>::Acquire
template StatsFloaty *FloatyPool<StatsFloaty>::Acquire();
// FUNCTION: 0x0063D4E0 GUI::FloatyPool<MessageFloaty>::Grow
template bool FloatyPool<MessageFloaty>::Grow(unsigned int);
// FUNCTION: 0x0063D590 GUI::FloatyPool<MessageFloaty>::Acquire
template MessageFloaty *FloatyPool<MessageFloaty>::Acquire();
// FUNCTION: 0x0063D680 GUI::FloatyPool<IconFloaty>::Grow
template bool FloatyPool<IconFloaty>::Grow(unsigned int);
// FUNCTION: 0x0063D730 GUI::FloatyPool<IconFloaty>::Acquire
template IconFloaty *FloatyPool<IconFloaty>::Acquire();
// FUNCTION: 0x0063D820 GUI::FloatyPool<ActionBarFloaty>::Grow
template bool FloatyPool<ActionBarFloaty>::Grow(unsigned int);
// FUNCTION: 0x0063D8D0 GUI::FloatyPool<ActionBarFloaty>::Acquire
template ActionBarFloaty *FloatyPool<ActionBarFloaty>::Acquire();
// FUNCTION: 0x0063D9C0 GUI::FloatyPool<OffscreenIndicatorFloaty>::Grow
template bool FloatyPool<OffscreenIndicatorFloaty>::Grow(unsigned int);
// FUNCTION: 0x0063DA70 GUI::FloatyPool<OffscreenIndicatorFloaty>::Acquire
template OffscreenIndicatorFloaty *FloatyPool<OffscreenIndicatorFloaty>::Acquire();

// FUNCTION: 0x0063DB60
template <> bool FloatyPool<DebugWorldSpaceTextFloaty>::Grow(unsigned int slots)
{
    if (slots <= 1)
    {
        slots = 1;
    }
    const unsigned int stride = (sizeof(DebugWorldSpaceTextFloaty) + 15) & ~15u;
    char *block = static_cast<char *>(::operator new(slots * stride));
    if (block == 0)
    {
        return false;
    }
    chunks.push_back(block);
    unsigned int used = items.InlineSize();
    items.resize(used + slots);
    for (unsigned int i = 0; i < slots; ++i, block += stride)
    {
        *items.GetOrDefault(used + i) = reinterpret_cast<DebugWorldSpaceTextFloaty *>(block);
    }
    return true;
}

// FUNCTION: 0x0063DC10 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::Acquire
template DebugWorldSpaceTextFloaty *FloatyPool<DebugWorldSpaceTextFloaty>::Acquire();

template <class T> FloatyPool<T>::FloatyPool(unsigned int initial) : chunks(0), items(0), count(0), mutex(false, 0)
{
    if (initial > 0)
    {
        Grow(initial);
    }
}

template <class T> T *FloatyPool<T>::AcquireAndConstruct()
{
    T *p = Acquire();
    if (p != 0)
    {
        new (p) T();
    }
    return p;
}

// FUNCTION: 0x0063DE60 GUI::FloatyPool<StatsFloaty>::FloatyPool
template FloatyPool<StatsFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063DEF0 GUI::FloatyPool<StatsFloaty>::AcquireAndConstruct
template StatsFloaty *FloatyPool<StatsFloaty>::AcquireAndConstruct();
// FUNCTION: 0x0063DF50 GUI::FloatyPool<MessageFloaty>::FloatyPool
template FloatyPool<MessageFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063DFE0 GUI::FloatyPool<MessageFloaty>::AcquireAndConstruct
template MessageFloaty *FloatyPool<MessageFloaty>::AcquireAndConstruct();
// FUNCTION: 0x0063E040 GUI::FloatyPool<IconFloaty>::FloatyPool
template FloatyPool<IconFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063E0D0 GUI::FloatyPool<IconFloaty>::AcquireAndConstruct
template IconFloaty *FloatyPool<IconFloaty>::AcquireAndConstruct();
// FUNCTION: 0x0063E130 GUI::FloatyPool<ActionBarFloaty>::FloatyPool
template FloatyPool<ActionBarFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063E1C0 GUI::FloatyPool<ActionBarFloaty>::AcquireAndConstruct
template ActionBarFloaty *FloatyPool<ActionBarFloaty>::AcquireAndConstruct();
// FUNCTION: 0x0063E220 GUI::FloatyPool<OffscreenIndicatorFloaty>::FloatyPool
template FloatyPool<OffscreenIndicatorFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063E2B0 GUI::FloatyPool<OffscreenIndicatorFloaty>::AcquireAndConstruct
template OffscreenIndicatorFloaty *FloatyPool<OffscreenIndicatorFloaty>::AcquireAndConstruct();
// FUNCTION: 0x0063E310 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::FloatyPool
template FloatyPool<DebugWorldSpaceTextFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063E3A0 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::AcquireAndConstruct
template DebugWorldSpaceTextFloaty *FloatyPool<DebugWorldSpaceTextFloaty>::AcquireAndConstruct();

} // namespace GUI
