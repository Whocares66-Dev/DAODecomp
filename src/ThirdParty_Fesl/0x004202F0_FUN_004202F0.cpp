#include <stdio.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); bool FUN_004202F0(const char*, void*, int); };
class FeslAllocator { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual char* alloc(unsigned, int); virtual void free(char*, int); };
struct FeslLogVtable { void* pad[5]; void (__cdecl *log)(void*, int, const char*); };
struct FeslLog { FeslLogVtable* vtable; };
extern FeslAllocator* DAT_00c1d9e0;
extern FeslLog* DAT_00c1d9e8;
namespace DirtySDK { int __cdecl TagFieldGetString(int, char*, int, const char*); int __cdecl Base64Decode(int, char*, void*); }
// Decodes a named tag field into the supplied buffer.
// FUNCTION: 0x004202F0
bool TagFieldOwner::FUN_004202F0(const char* key, void* out, int size) {
 if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
 unsigned n = ((unsigned)(size + 2) / 3) * 4 + 1;
 char* buf = DAT_00c1d9e0->alloc(n, 2);
 if (!buf) { DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0, "--- out of memory\n"); return false; }
 int field = FUN_0041FC40(key);
 if (field) {
  DirtySDK::TagFieldGetString(field, buf, n, "");
  if (n & 1) {   DirtySDK::Base64Decode(((size + 2) / 3) * 4, buf, out); } else {   DirtySDK::Base64Decode(((size + 2) / 3) * 4, buf, out); }
  if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
  DAT_00c1d9e0->free(buf, 2);
  return true;
 }
 *buf = 0;
 if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
 DAT_00c1d9e0->free(buf, 2);
 return false;
}
