namespace GMemory { void __stdcall Free(void*); }
struct GFxArrayData { void* data; unsigned size, capacity; void FUN_0095CEE0(unsigned); };
struct Obj { int pad0[5]; GFxArrayData unk14; int unk20; };
Obj* __fastcall FUN_0095D1F0(Obj*);
struct GArrayData {
 Obj* data; unsigned size, capacity;
 void FUN_00922BC0(unsigned);
 void FUN_0095D220(unsigned);
 __forceinline void ClearCapacity() {
  unsigned mode=capacity >> 30;
  if (mode) {
   if ((unsigned char)(mode >> 1) & 1) { if ((capacity & 0x3fffffff)>0) return; }
   if (mode & 1) return;
  }
  capacity &= 0xc0000000;
  if(data) GMemory::Free(data);
  data=0;
 }
};
// Resizes the array, destroying removed elements and initializing new ones.
// FUNCTION: 0x0095D220
void GArrayData::FUN_0095D220(unsigned n) {
 unsigned old = size;
 size = n;
 if (n < old) {
  for (unsigned i = n; i < old; ++i) {
   GFxArrayData* p = &data[i].unk14;
   p->FUN_0095CEE0(0);
   if (p->data) GMemory::Free(p->data);
  }
 }
 unsigned count = capacity & 0x3fffffff;
 if (!n) ClearCapacity();
 else if (size > count || size <= count / 2) FUN_00922BC0(size + size / 4);
 for (unsigned i = old; i < n; ++i) {
  Obj* p = data + i;
  if (p) FUN_0095D1F0(p);
 }
}


