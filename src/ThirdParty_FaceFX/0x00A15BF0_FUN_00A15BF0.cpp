#include <new>
namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned); void __cdecl FxFree(void*, unsigned); } }
struct Src { unsigned* data; int unk4; unsigned count; };
struct FxArray { unsigned* data; unsigned count; unsigned index; void* FUN_00A156C0(Src*); };
struct Obj { int value; FxArray part; Obj(const Obj& o) : value(o.value) { part.FUN_00A156C0((Src*)&o.part); } };
void FUN_00A15800(Obj*, const Obj*);
void FUN_00A15960(int, int);
__forceinline void CopyObj(Obj* dst, const Obj& src) { new (dst) Obj(src); }
struct Buffer { Obj* data; unsigned capacity; unsigned count; ~Buffer() { FUN_00A15960((int)data, (int)(data + count)); OC3Ent::Face::FxFree(data, capacity * 16); } };
template<class T> __forceinline void Swap(T& a, T& b) { T t=a; a=b; b=t; }
struct FxContainer { Obj* data; unsigned capacity; unsigned count; void FUN_00A15BF0(const Obj*); };
// Appends an object, growing and copying the backing storage when necessary.
// FUNCTION: 0x00A15BF0
void FxContainer::FUN_00A15BF0(const Obj* item) {
 if (count >= capacity) {
  unsigned n; if (capacity == 0) n = 1; else { n = capacity * 2; if (!n) goto zero; }
  Obj* p; p = (Obj*)OC3Ent::Face::FxAlloc(n * 16); goto ready; zero: p = 0; ready:
  Buffer b = { p, n, 0 };
  while (b.count < count) {
   const Obj& src = data[b.count];
   Obj* dst = p + b.count;
   CopyObj(dst, src);
   ++b.count;
  }
  FUN_00A15800(p + b.count, item);
  ++b.count;
  Swap(data, b.data); Swap(capacity, b.capacity); Swap(count, b.count);


 } else { FUN_00A15800(data + count, item); ++count; }
}



