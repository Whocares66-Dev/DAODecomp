namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
struct Src { unsigned int* data; int unk4; unsigned count; };
struct FxArray { unsigned int* data; unsigned count; unsigned index; void* FUN_00A156C0(Src*); };
// Allocates storage and copies the source elements into it.
// FUNCTION: 0x00A156C0
void* FxArray::FUN_00A156C0(Src* src) {
 unsigned n = src->count;
 unsigned int* p;
 if (n == 0) p = 0; else p = (unsigned int*)OC3Ent::Face::FxAlloc(n * 4);
 data = p; count = n; index = 0;
 while (index < src->count) {
  unsigned int* dest = data + index;
  if (dest != 0) *dest = src->data[index];
  index++;
 }
 return this;
}


