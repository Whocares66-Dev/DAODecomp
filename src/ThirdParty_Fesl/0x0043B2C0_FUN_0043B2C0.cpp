#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace Fesl { class FeslDate { public: virtual ~FeslDate() {} int data[3]; }; }
extern int DAT_00AE56F8;
struct Elem { int data[8]; };
struct Block { Elem *first, *last, *end; int alloc; void FUN_00438ED0(Elem*, Elem*); };
void __stdcall FUN_0041CEC0(void*, int);
struct FeslRecord { char *first, *last, *end; int alloc; int vtable; Block block; int pad[(0x78-0x24)/4]; Fesl::FeslDate date; };
// Destroys a range of records and releases their buffers.
// FUNCTION: 0x0043B2C0
void __stdcall FUN_0043B2C0(FeslRecord* first, FeslRecord* last) {
 if (first < last) {
 Block* b = &first->block;
 do {
  ((Fesl::FeslDate*)((char*)b + 0x64))->Fesl::FeslDate::~FeslDate(); _ReadWriteBarrier();

  *(int*)((char*)b - 4) = (int)&DAT_00AE56F8; _ReadWriteBarrier();
  b->FUN_00438ED0(b->first, b->last);
  if (b->first) ((void (__thiscall *)(int*, void*, int))FUN_0041CEC0)(&b->alloc, b->first, (b->end-b->first)*32);
  if (*(char**)((char*)b - 12)-first->first > 1 && first->first) ((void (__thiscall *)(int*, void*, int))FUN_0041CEC0)((int*)((char*)b - 8), first->first, *(char**)((char*)b - 12)-first->first);
  ++first; b = (Block*)((char*)b + sizeof(FeslRecord));
 } while (first < last);
 }
}

