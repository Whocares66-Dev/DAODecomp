namespace GMemory { void __stdcall Free(void*); }
struct Obj;
struct Ops { void* unk0; void (__fastcall *release)(Obj*, int); };
struct Obj { int unk0, unk4; Ops* unk8; };
struct Smart { Obj* p; __forceinline ~Smart() { if(p) p->unk8->release(p,0); } };
struct Item { int unk0, unk4; Smart unk8; int unkC, unk10; __forceinline void Init() {unk0=0;unk4=0;unk8.p=0;unkC=0;unk10=0;} };
struct Array {
 Item* data; unsigned size, capacity; void FUN_00925040(unsigned); void FUN_00922A50(unsigned);
 __forceinline void ReserveZero(unsigned requested) {
  unsigned flags=capacity>>30;
  if(flags) {
   if((unsigned char)(flags>>1)&1) { if(requested < (capacity & 0x3fffffff)) return; }
   if(flags&1) return;
  }
  (volatile unsigned&)capacity=capacity & 0xc0000000;
  Item* ptr=(Item* volatile&)data;
  if(ptr) GMemory::Free(ptr);
  data=0;
 }
};
// Resizes an array, releasing removed entries and clearing new entries.
// FUNCTION: 0x00925040
void Array::FUN_00925040(unsigned n) {
 unsigned old=size; size=n;
 for(unsigned i=n; i<old; ++i) data[i].~Item();
 unsigned cap=capacity & 0x3fffffff;
 if(!n) ReserveZero(n);
 else if(size>cap || size<=(cap>>1)) FUN_00922A50(size+(size>>2));
 for(unsigned i=old; i<n; ++i) { Item* p=data+i; if(p) p->Init(); }
}
