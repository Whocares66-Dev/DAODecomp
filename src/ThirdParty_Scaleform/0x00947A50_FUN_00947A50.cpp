#include <new>
class GMemory { public: static void __stdcall Free(void*); };
struct Element {
 unsigned unk0, unk4, unk8, unkC; unsigned char unk10; char pad11[3];
 Element() { unkC=0; unk8=0; unk4=0; unk0=0; unk10=1; }
};
struct CapacityBits { unsigned capacity:30; unsigned flags:2; };
// The callers embed this array; its class name is not established.
struct {
 Element* data;
 unsigned size;
 unsigned capacityValue;
 void FUN_00922A50(unsigned count);
 __forceinline void Release(unsigned count) {
  unsigned value = capacityValue;
  unsigned capacity = ((CapacityBits*)&capacityValue)->capacity;
  unsigned flags = ((CapacityBits*)&capacityValue)->flags;
  if (flags) {
   if (((unsigned char)(value >> 31)) & 1) {
    if (count < capacity) return;
   }
   if ((flags & 1) && !count) return;
  }
  capacityValue = (value & 0xc0000000) | count;
  if (data) GMemory::Free(data);
  data = 0;
 }
 __forceinline void Resize(unsigned count) {
  unsigned capacity = ((CapacityBits*)&capacityValue)->capacity;
  size = count;
  if (!count) Release(0);
  else if(count > capacity || count <= (capacity >> 1)) FUN_00922A50(count+(count>>2));
 }
 // Resizes an array and initializes newly added elements.
 // FUNCTION: 0x00947A50
 __declspec(noinline) void FUN_00947A50(unsigned count) {
  unsigned old = size;
  Resize(count);
  for(unsigned i=old;i<count;++i) new (data+i) Element;
 }
} arrayInstance;
// Retain the out-of-line member for compilation.
void Emit(unsigned count) { arrayInstance.FUN_00947A50(count); }
