// best attempt, score 0 (0 = match), neon, from a run that did not finish (no-result: rate limited: agy usage limit: AGY_ERROR: {"short_error":"RESOURCE_EXHAUSTED (code 429): Individual quota reached. Pleas)
#include <string.h>
#include <new>
namespace Physics { struct MemoryReadStream { MemoryReadStream* vfunction8(const char*); void* FUN_0041CE80(unsigned,int); void FUN_0041CEC0(void*,int); }; }
extern char DAT_00C1DA14[];
struct Entry { char* first; char* last; char* end; Physics::MemoryReadStream allocator; };
struct Vector { Entry* first; Entry* last; Entry* end; Physics::MemoryReadStream allocator; void FUN_0043A9E0(Entry*, Entry*); void FUN_00438650(Entry*,Entry*); };
struct Item { char pad[0x4c]; char name[40]; int value; char pad78[12]; char enabled; char tail[3]; };
struct Group { char pad[0x50]; Item* first; Item* last; char tail[12]; };
struct Node { virtual void f0(); virtual int f1(); };
struct List { virtual void f0(); virtual void f1(); virtual Node* find(const char*); };
struct State { char pad[0x50]; List list; char pad54[0x8c]; Group* first; Group* last; void FUN_0043C480(int**, int*); };
namespace Fesl { struct Allocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* allocate(unsigned,int); static Allocator* GetInstance(); }; }
void __fastcall FUN_0043B390(State*);
// Collects enabled item names and resolves their values.
// FUNCTION: 0x0043C480
void State::FUN_0043C480(int** out, int* count) {
 Vector v; v.first=0; v.last=0; v.end=0; v.allocator.vfunction8("EASTL vector");
 for(Group* g=first;g!=last;++g) for(Item* i=g->first;i!=g->last;++i) if(i->value>0 && i->enabled) {
   Physics::MemoryReadStream a; Entry s; Physics::MemoryReadStream* t=a.vfunction8("EASTL basic_string"); s.first=0; s.last=0; s.end=0; s.allocator.vfunction8((const char*)t);
   char* src=i->name; char* e=src+strlen(src); unsigned n=e-src+1;
   if(n>1) { s.last=(char*)s.allocator.FUN_0041CE80(n,0); s.end=s.last+n; } else { s.last=DAT_00C1DA14; s.end=DAT_00C1DA14+1; }
   s.first=s.last; char* dst=s.first; memmove(dst,src,e-src); s.last=dst+(e-src); *s.last=0;
   if(v.last<v.end) { Entry* p=v.last++; if(p) { p->first=0; p->last=0; p->end=0; p->allocator.vfunction8((const char*)&s.allocator); char* copyEnd=s.last; char* copyBegin=s.first; unsigned len=copyEnd-copyBegin+1; if(len>1) { p->first=(char*)p->allocator.FUN_0041CE80(len,0); p->last=p->first; p->end=p->first+len; } else { p->first=DAT_00C1DA14; p->last=DAT_00C1DA14; p->end=DAT_00C1DA14+1; } char* dst=p->first; memmove(dst,copyBegin,copyEnd-copyBegin); p->last=dst+(copyEnd-copyBegin); *p->last=0; } } else v.FUN_0043A9E0(v.last,&s);
   if(s.end-s.first>1 && s.first) s.allocator.FUN_0041CEC0(s.first,s.end-s.first);
 }
 int nTotal=v.last-v.first; *count=nTotal;
 if(nTotal) { Fesl::Allocator* alloc=Fesl::Allocator::GetInstance(); unsigned num=v.last-v.first; int* result=(int*)alloc->allocate(num*sizeof(int),2); Entry* e=v.first; FUN_0043B390(this); int idx=0; for(;e!=v.last;++e,++idx) { const char* name=e->first; Node* node=list.find(name); result[idx]=node->f1(); } *out=result; }
 v.FUN_00438650(v.first,v.last); if(v.first!=0) v.allocator.FUN_0041CEC0(v.first,(v.end-v.first)*sizeof(Entry));
}
