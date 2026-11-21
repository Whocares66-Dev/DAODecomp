#include <string.h>
namespace Physics { struct MemoryReadStream { const char* vfunction8(const char*); }; }
struct Span { char* first; char* last; };
struct FeslEntry { char* first; char* last; char pad[8]; char* value; char pad14[12]; };
void __stdcall FUN_0041CEC0(void*, int);
bool FUN_00438210(const Span*, const FeslEntry*);
FeslEntry* FUN_004387F0(FeslEntry*, FeslEntry*, Span*, unsigned char);
struct FeslBuffer { char* first; char* last; char* end; Physics::MemoryReadStream alloc; void FUN_00433270(const char*, const char*); };
struct EntryRange { FeslEntry* first; FeslEntry* second; __forceinline EntryRange(FeslEntry* a, FeslEntry* b) : first(a), second(b) {} };
__forceinline FeslEntry* FindRange(FeslEntry* const& first, FeslEntry* end, Span* const& key, const unsigned char& flag) {
 FeslEntry* it = FUN_004387F0(first, end, key, flag);
 EntryRange range(it, it);
 if (it != end && !FUN_00438210(key, it)) range.second = it + 1;
 return range.first != range.second ? range.first : end;
}
struct FeslLookup { int unk0; FeslEntry* first; FeslEntry* end; int unkC[2]; unsigned char flag; bool FUN_00439950(const char*, char*, size_t); };
// Looks up a key and copies its associated string.
// FUNCTION: 0x00439950
bool FeslLookup::FUN_00439950(const char* key, char* output, size_t size) {
 Physics::MemoryReadStream alloc;
 const char* name = alloc.vfunction8("EASTL basic_string");
 FeslBuffer str;
 str.first = 0; str.last = 0; str.end = 0;
 str.alloc.vfunction8(name);
 str.FUN_00433270(key, key + strlen(key));
 FeslEntry* result = FindRange(first, end, (Span*)&str, flag);
 if (result == end) {
  strncpy(output, "", size);
  if (str.end - str.first > 1 && str.first)
   ((void (__thiscall *)(Physics::MemoryReadStream*, void*, int))FUN_0041CEC0)(&str.alloc, str.first, str.end - str.first);
  return false;
 }
 if (!result->value) *output = 0; else strncpy(output, result->value, size);
 if (str.end - str.first > 1 && str.first)
  ((void (__thiscall *)(Physics::MemoryReadStream*, void*, int))FUN_0041CEC0)(&str.alloc, str.first, str.end - str.first);
 return true;
}
