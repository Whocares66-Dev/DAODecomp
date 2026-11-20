#include <string.h>
extern char DAT_00AE5504[];
namespace Physics { struct MemoryReadStream { int unk0; void vfunction8(const char*); }; }
struct FixedPool {
 int mpHead; Physics::MemoryReadStream stream; char* mpBufferBegin; char* mpBufferEnd; int nodeSize;
 void FUN_00421070(char*,int,int,int,int);
 __forceinline void Init(char* base) { mpHead=0; stream.vfunction8(DAT_00AE5504); FUN_00421070(base,0x4b0,0x18,4,0); mpBufferBegin=base; nodeSize=0x18; mpBufferEnd=base+0x4b0; }
};
struct Params { char* buf; };
struct Lst {
 Lst *next,*prev; int a,b;
 __forceinline void Init() { memset(this,0,16); }
};
struct Obj {
 int unk0;
 union { Lst list; struct { Lst* next; Lst* prev; int a,b; }; };
 int c; FixedPool pool;
 Obj(Params* p);
};
// Initializes a linked-list sentinel and its fixed pool of 24-byte nodes.
// FUNCTION: 0x00438140
Obj::Obj(Params* p) { list.Init(); c=0;
 char* base=p->buf; pool.Init(base);
 prev=&list; next=&list; a=0; *(bool*)&b=false; c=0;
}



