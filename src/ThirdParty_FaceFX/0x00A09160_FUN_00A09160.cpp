#include <string.h>
namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned); void __cdecl FxFree(void*, unsigned); } }
struct FxString {
 char* data; unsigned capacity, length, unkC;
 __forceinline void assign(const unsigned* r) {
  if (this != (const FxString*)(r - 2)) {
   unsigned n; char* p;
   if (!*r) { n = 0; p = 0; } else { n = *r + 1; if (!n) p = 0; else p = (char*)OC3Ent::Face::FxAlloc(n); }
   memcpy(p, *(char**)(r - 2), *r);
   unsigned len = *r;
   if (len) p[len] = 0;
   char* old = data; (char* volatile&)data = p;
   unsigned oldCapacity = (volatile unsigned&)capacity; capacity = n; ((unsigned*)r)[-4] = len;
   OC3Ent::Face::FxFree(old, oldCapacity);
   unkC = r[1];
  }
 }
 __forceinline void destroy() { OC3Ent::Face::FxFree(data, capacity); data = 0; length = 0; capacity = 0; }
};
struct FxArray { FxString* data; unsigned unk4, size; void FUN_00A09160(unsigned); };
// Removes the indexed string and shifts subsequent strings down.
// FUNCTION: 0x00A09160
void FxArray::FUN_00A09160(unsigned index) {
 FxString* p = data + index;
 if (p != data + size - 1) {
  FxString* next = p;
  do { p->assign(&(next+1)->length); ++p; ++next; } while (p != data + size - 1);
 }
 --size;
 FxString* last = data + size;
 if (last) last->destroy();
 last = data + size;
 *last = FxString();
}
