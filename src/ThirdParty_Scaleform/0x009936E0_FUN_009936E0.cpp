#include <string.h>
#include "GRefCountBaseImpl.h"
// This header also declares its own base; isolate that declaration.
#define GRefCountBaseImpl TextImageRefCountBaseImpl
#include "GFxTextImageDesc.h"
#undef GRefCountBaseImpl
struct RefCountDispatch { void (__fastcall *f0)(GFxTextImageDesc*, int); void (__fastcall *f1)(GFxTextImageDesc*, int); };
struct Entry { int pad0[10]; GFxTextImageDesc* object; int unk2C; };
// Stand-in for the unnamed image-substitution array; no class name is proposed.
class Container {
public:
 Entry* entries; unsigned count;
 void FUN_009244B0(int);
 void FUN_009936E0(GFxTextImageDesc*);
};
// Removes matching entries and releases their objects.
// FUNCTION: 0x009936E0
void Container::FUN_009936E0(GFxTextImageDesc* object) {
 unsigned n = count;
 unsigned i = 0;
 while (i < n) {
  GFxTextImageDesc** entry = &entries[i].object;
  if (*entry == object) {
   if (count == 1) FUN_009244B0(0);
   else {
    GFxTextImageDesc* p = *(GFxTextImageDesc* volatile*)entry;
    if (p) reinterpret_cast<RefCountDispatch*>(p->unk8)->f1(p, 0);
    memmove(&entries[i], &entries[i+1], (count-i-1)*sizeof(Entry));
    --count;
   }
  } else { i += 1; }
 }
}


