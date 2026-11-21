#include <string.h>
void __stdcall FUN_0041CEC0(void*,int);
// The allocator call sites supply their context in ecx; the shared stdcall deallocator ignores it.
// Keep the actual free-function declaration and adapt its call ABI explicitly.
namespace Physics { struct MemoryReadStream { MemoryReadStream* vfunction8(const void*); __forceinline void Release(void* p,int n) { typedef void (__thiscall *Deallocate)(MemoryReadStream*, void*, int); ((Deallocate)&FUN_0041CEC0)(this,p,n); } }; }
struct FeslBuffer { char *begin,*current,*end; Physics::MemoryReadStream alloc; void FUN_00433270(const char*,const char*); };
struct Range;
struct FUN_00438D90_Obj { FeslBuffer a,b; FUN_00438D90_Obj* FUN_00438D90(int*,int*); };
struct Pair { void* first; bool second; };
struct FUN_0043BFD0_Obj { Pair FUN_0043BFD0(const Range*); };
struct FUN_0043C1F0_Obj { int unk0; FUN_0043BFD0_Obj tree; void FUN_0043C1F0(const char*,const char*); };
__forceinline void cleanup(FeslBuffer& f) { int n = f.end-f.begin; if(n>1 && f.begin) f.alloc.Release(f.begin,n); }
// Builds a pair of strings and inserts it into the collection.
// FUNCTION: 0x0043C1F0
void FUN_0043C1F0_Obj::FUN_0043C1F0(const char* a, const char* b) {
 Physics::MemoryReadStream x; Physics::MemoryReadStream* xp=x.vfunction8("EASTL basic_string");
 FeslBuffer first; first.begin=0; first.current=0; first.end=0; first.alloc.vfunction8(xp);
 first.FUN_00433270(a,a+strlen(a));
 Physics::MemoryReadStream* yp=((Physics::MemoryReadStream*)&a)->vfunction8("EASTL basic_string");
 FeslBuffer second; second.begin=0; second.current=0; second.end=0; second.alloc.vfunction8(yp);
 second.FUN_00433270(b,b+strlen(b));
 FUN_00438D90_Obj pair;
 tree.FUN_0043BFD0((Range*)pair.FUN_00438D90((int*)&first,(int*)&second));
 cleanup(pair.b); cleanup(pair.a); cleanup(second); cleanup(first);
}




