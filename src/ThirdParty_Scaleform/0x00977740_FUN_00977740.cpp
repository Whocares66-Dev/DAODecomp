#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct GLock { void Lock(); void Unlock(); };
struct Pool; struct Source; struct Obj; struct Context { void FUN_009DDD80(Obj*); };
template<class T> struct GArrayDataBase { int a,b,c; GArrayDataBase():a(0),b(0),c(0) {} void Clear(); };
struct VObject { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void Release(void*,int); };
struct Pair { VObject* ptr; int value; };
struct Data { int unk0; GArrayDataBase<int> a; GArrayDataBase<int> b; Pair pair; char unk24,unk25; Data():unk0(0),pair(),unk24(0),unk25(0) {} };
struct Holder;
struct Node { Node* next; Node* prev; Data* data; Holder* owner; };
struct SourceRef { char pad[0x14]; Obj* obj; }; struct Input { SourceRef* ref; };
void* __fastcall FUN_00972AF0(Pool*);
void __fastcall FUN_00972C10(Data*);
void __fastcall FUN_00973F10(Data*);
Data* __fastcall FUN_00974AB0(Data*);
void __fastcall FUN_009DDD80(Context*,void*,Obj*);
struct Holder { char pad[0x20]; Pool* unused; char pad24[12]; Node* head; int unk34; Context* context; char pad3c[0x9c0]; GLock lock; void Set(Obj*); void FUN_00975B90(Data*,void*,Input*,void*,int,void*,unsigned); Node* FUN_00977740(Node*,void*,Input*,void*,int,void*,unsigned); };
// Updates or creates an entry and associates it with the supplied input.
// FUNCTION: 0x00977740
Node* Holder::FUN_00977740(Node* node, void* p2, Input* p3, void* p4, int p5, void* p6, unsigned p7) {
 lock.Lock(); Set(p3->ref->obj);
 if (node) {
  if (node->owner == this) {
   if (node->data) {
    if (p7) FUN_00973F10(node->data);
    else { void* p = GMemory::Alloc(0x28); node->data = p ? FUN_00974AB0((Data*)p) : 0; }
   }
   goto done;
  }
  Data* d = node->data;
  if (d) {
   VObject* obj = d->pair.ptr; if (obj) obj->Release(&d->pair,3);
   Pair* pair = &d->pair; pair->ptr=0; pair->value=0;
   d->b.Clear(); d->a.Clear(); FUN_00972C10(d); GMemory::Free(d);
  }
 }
 node = (Node*)FUN_00972AF0((Pool*)((char*)this+0x20)); node->owner=this;
 { void* p=GMemory::Alloc(0x28); node->data=p ? new(p) Data : 0; }
 node->next=head; node->prev=(Node*)&head; head->prev=node; head=node;
 done:
 FUN_00975B90(node->data,p2,p3,p4,p5,p6,p7);
 ((Context*)((char*)this+0x38))->FUN_009DDD80(p3->ref->obj);
 lock.Unlock(); return node;
}


