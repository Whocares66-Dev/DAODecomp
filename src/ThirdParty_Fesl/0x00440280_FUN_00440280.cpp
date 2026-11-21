#include <string.h>
typedef struct {
 void* FUN_0041CE80(unsigned, int);
 void FUN_0041CEC0(void*, int);
 int unk0;
 int *unk4;
 __forceinline void release(int* p, int* end) { if (p != unk4) FUN_0041CEC0(p,(end-p)*4); }
} FeslAllocator;
struct FeslArray { int *first, *last, *end; FeslAllocator allocator; };
__forceinline void backward(int* first, int* last, int* dest) {
 int bytes = (char*)last-(char*)first;
 memmove(dest-(last-first),first,bytes);
}
// Inserts an element into a growable array.
// FUNCTION: 0x00440280
void __fastcall FUN_00440280(FeslArray* self, void*, int* pos, int* value) {
 int* last = self->last;
 if (last != self->end) {
  int* source = value;
  if (value >= pos && value < last) source = value+1;
  if (last) *last = last[-1];
  backward(pos,self->last-1,self->last);
  *pos = *source;
  ++self->last;
 } else {
  int count = last-self->first;
  int capacity; if (count != 0) capacity = count + count; else capacity = 1;
  int* dst = capacity ? (int*)self->allocator.FUN_0041CE80(capacity*4,0) : 0;
  int n = (char*)pos-(char*)self->first;
  int* p = (int*)memmove(dst,self->first,n) + (n >> 2);
  if (p) *p = *value;
  n = (char*)self->last-(char*)pos;
  int* finish = (int*)memmove(p+1,pos,n)+(n >> 2);
  if (self->first) self->allocator.release(self->first,self->end);
  self->first = dst; self->last = finish; self->end = dst+capacity;
 }
}
