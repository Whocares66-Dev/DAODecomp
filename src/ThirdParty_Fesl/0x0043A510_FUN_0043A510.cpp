#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace Fesl { class FeslDate { public: virtual ~FeslDate() {} }; }
extern int DAT_00AE56F8;
struct Elem { int data[8]; };
struct Block { Elem *first, *last, *end; int alloc; void FUN_00438ED0(Elem*, Elem*); };
void __stdcall FUN_0041CEC0(void*, int);
struct FeslRecord { char *first, *last, *end; int alloc; int vtable; Block block; int pad[(0x78-0x24)/4]; Fesl::FeslDate date; void FUN_0043A510(); };
__forceinline void clearblock(Block* b) {
 b->FUN_00438ED0(b->first, b->last);
 if (b->first) ((void (__thiscall *)(int*, void*, int))FUN_0041CEC0)(&b->alloc, b->first, (b->end - b->first) * 32);
}
// Destroys an embedded date and releases the record's buffers.
// FUNCTION: 0x0043A510
void FeslRecord::FUN_0043A510() {
 date.Fesl::FeslDate::~FeslDate(); _ReadWriteBarrier();
 Block* b = &block;
 vtable = (int)&DAT_00AE56F8; _ReadWriteBarrier();
 clearblock(b);
 if (end - first > 1 && first) ((void (__thiscall *)(int*, void*, int))FUN_0041CEC0)(&alloc, first, end - first);
}
