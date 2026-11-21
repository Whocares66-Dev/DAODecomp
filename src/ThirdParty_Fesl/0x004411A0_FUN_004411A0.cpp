struct List { List* next; List* prev; void FUN_0043A8C0(); };
struct FeslList { FeslList* next; FeslList* prev; void Clear(); };
struct FeslDate { FeslDate* next; FeslDate* prev; ~FeslDate(); };
namespace Fesl { struct FeslDate { FeslDate* next; FeslDate* prev; ~FeslDate(); void FeslDate_Constructor_or_Destructor(); }; }
struct FeslContext { void FUN_0042E390(int); };
struct Service { virtual FeslContext* get() = 0; };
struct Manager { virtual void f00()=0; virtual void f04()=0; virtual void f08()=0; virtual void f0c()=0; virtual void f10()=0; virtual void f14()=0; virtual void f18()=0; virtual void f1c()=0; virtual void f20()=0; virtual void f24()=0; virtual void f28()=0; virtual void f2c()=0; virtual void f30()=0; virtual void f34()=0; virtual void f38()=0; virtual void f3c()=0; virtual void f40()=0; virtual void f44()=0; virtual void f48()=0; virtual void f4c()=0; virtual void f50()=0; virtual void f54()=0; virtual void f58()=0; virtual void f5c()=0; virtual Service* get()=0; };
extern Manager* DAT_00C1D9E4;
struct FeslObject { void FUN_00441010(); };
// Clears lists and disconnects the object from its context.
// FUNCTION: 0x004411A0
void __fastcall FUN_004411A0(char* p) {
 List* a=(List*)(p+0x7c); a->FUN_0043A8C0(); a->next=a; a->prev=a;
 Fesl::FeslDate* b=(Fesl::FeslDate*)(p+0x8c); b->~FeslDate(); b->next=b; b->prev=b;
 Fesl::FeslDate* c=(Fesl::FeslDate*)(p+0x5c); c->FeslDate_Constructor_or_Destructor(); c->next=c; c->prev=c;
 a=(List*)(p+0x4c); a->FUN_0043A8C0(); a->next=a; a->prev=a;
 b=(Fesl::FeslDate*)(p+0x6c); b->~FeslDate(); b->next=b; b->prev=b;
 FeslList* d=(FeslList*)(p+0xf8); d->Clear(); d->next=d; d->prev=d;
 FeslDate* e=(FeslDate*)(p+0xec); e->~FeslDate(); e->next=e; e->prev=e;
 FeslContext* ctx=DAT_00C1D9E4->get()->get(); if(ctx) ctx->FUN_0042E390((int)(p-8));
 ((FeslObject*)(p-8))->FUN_00441010(); *(int*)(p+0x40)=2;
}
