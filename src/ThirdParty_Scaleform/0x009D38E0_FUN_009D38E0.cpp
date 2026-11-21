namespace GMemory { void __stdcall Free(void*); }
struct FUN_009D1C40_Data { int unk00, unk04, unk08, unk0C, unk10; void* unk14; unsigned unk18, unk1C; void* unk20[2]; };
FUN_009D1C40_Data* __fastcall FUN_009D1C40(FUN_009D1C40_Data*);
struct GFxArrayData { FUN_009D1C40_Data* data; unsigned unk4, capacity; void FUN_00979560(unsigned); void FUN_009D38E0(unsigned); };
// Resizes the array and initializes or destroys its elements.
__forceinline bool Scaleform_CanClear(unsigned c) {
 unsigned flags = c >> 30;
 if (flags) {
  if (((flags >> 1) & 1) ? true : false) {
   if ((c & 0x3fffffff) > 0) return false;
  }
  if ((flags & 1) ? true : false) return false;
 }
 return true;
}
__forceinline void Scaleform_Release(void** pair) {
 if (pair[0]) {
  void* obj = pair[0];
  typedef void (__thiscall *Release)(void*, void*, int);
  ((Release*)(*(void**)obj))[16](obj, pair, 2);
 }
 pair[0] = 0; pair[1] = 0;
}
__forceinline void Scaleform_Destroy(FUN_009D1C40_Data* p) {
 Scaleform_Release(p->unk20);
 p->unk18 = 0;
 if (Scaleform_CanClear(p->unk1C)) {
  p->unk1C &= 0xc0000000;
  if (p->unk14) GMemory::Free(p->unk14);
  p->unk14 = 0;
 } else if (p->unk14) GMemory::Free(p->unk14);
}
// FUNCTION: 0x009D38E0
void GFxArrayData::FUN_009D38E0(unsigned n) {
 unsigned old = unk4; unk4 = n;
 if (n < old) {
  unsigned offset = n * 40;
  unsigned count = old - n;
  do {
   Scaleform_Destroy((FUN_009D1C40_Data*)((char*)data + offset));
   offset += 40;
  } while (--count);
 }
 unsigned c = capacity; unsigned size = c & 0x3fffffff;
 if (!n) {
  if (Scaleform_CanClear(c)) {
   capacity = c & 0xc0000000;
   if (data) GMemory::Free(data);
   data = 0;
  }
 } else if (unk4 > size || unk4 <= (size >> 1)) FUN_00979560(unk4 + (unk4 >> 2));
 for (unsigned i = old; i < n; ++i) {
  FUN_009D1C40_Data* p = &data[i];
  if (p) FUN_009D1C40(p);
 }
}
