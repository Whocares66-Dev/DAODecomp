#include <intrin.h>
struct NodeA { char pad[0x13d8]; NodeA* next; };
struct NodeB { char pad[0x11dc]; NodeB* next; };
struct Link { Link* prev; Link* next; };
struct List { char pad[12]; List* prev; List* next; };
struct List2 { char pad[20]; List2* prev; List2* next; };
struct Entry { char pad[8]; List list; char rest[20]; };
struct State { char pad[0x1c]; NodeA* a; int b, c, d; Link link; int x; List2 list; char pad54[12]; NodeB* e; int f, g, h; char pad70[8]; Entry* entries; int sub; unsigned count; };
namespace GMemory { void __stdcall Free(void*); }
void __fastcall FUN_009D78F0(void*);
__forceinline void ResetLink(Link* p) { p->prev=p; p->next=p; }
__forceinline void ResetList(List* p) { p->prev=p; p->next=p; }
__forceinline void ResetList2(List2* p) { p->prev=p; p->next=p; }
// Resets linked lists and frees their allocation blocks.
// FUNCTION: 0x009DD630
void __fastcall FUN_009DD630(State* s) {
 FUN_009D78F0(&s->sub);
 ResetLink(&s->link); ResetList2(&s->list);
 for (unsigned i=0; i<s->count; ++i) ResetList(&s->entries[i].list);
 NodeA* a = s->a;
 while (a) { NodeA* next = a->next; GMemory::Free(a); a = next; }
 s->a=0; s->b=0; s->c=0x7f; s->d=0;
 _ReadWriteBarrier(); NodeB* b = s->e;
 while (b) { NodeB* next = b->next; GMemory::Free(b); b = next; }
 s->e=0; s->f=0; s->h=0; s->g=0x7f; _ReadWriteBarrier(); s->x=0; s->count=0;
}



