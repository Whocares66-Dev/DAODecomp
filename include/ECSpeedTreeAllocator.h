#pragma once
// ECSpeedTreeAllocator: the engine's SpeedTree allocator. RTTI:
// ECSpeedTreeAllocator -> CSpeedTreeAllocator, no other base. Vftable
// 0x00AF6FA0, 3 slots:
//   0 0x0052BE40 deleting destructor: stores the base's vftable 0x00AF6E80 and
//   frees the object with 0x004136C0; 1 0x0052D6C0 Allocate: `mov eax,[esp+4];
//   push eax; call 0x00413660 (engine operator new); ret 8`, i.e. two stack
//     arguments of which the first is the size;
//   2 0x00510F00 Free: passes its stack argument to 0x004136C0 (engine operator
//   delete), `ret 4`.
// Size 4: the one object is the global g_speedTreeAllocator at 0x00BF7460
// (.data, holds the vftable pointer, a data word the library names), and the
// next symbol, the typeinfo of CSpeedTreeAllocator, starts at 0x00BF7464; no
// constructor or member access exists, so no member is declared. Its atexit
// destructor (0x00AD5D40) stores the base's vftable. Both methods are inline:
// the linker folded them into identical bodies (the FMOD allocation callback
// 0x0052D6C0, ScaleformMemoryAllocator::Free 0x00510F00).
#include "CSpeedTreeAllocator.h"

class ECSpeedTreeAllocator : public CSpeedTreeAllocator
{
  public:
    virtual void *Allocate(unsigned int size, const char *tag)
    {
        return ::operator new(size);
    }
    virtual void Free(void *memory)
    {
        ::operator delete(memory);
    }
};
typedef char ECSpeedTreeAllocator_size[sizeof(ECSpeedTreeAllocator) == 4 ? 1 : -1];
