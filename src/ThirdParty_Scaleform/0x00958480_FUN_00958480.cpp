struct RefObj { int unk0[3]; int refs; unsigned hash; void FUN_009802B0(); };
struct Value { unsigned char type; char pad[15]; void FUN_00983360(); };
struct Node { RefObj* ref; Value value; Node* next; bool keep; };
struct Entry { int unk0; Node* node; int unk8; };
struct Table { int count; unsigned mask; int unk8; Entry entries[1]; };
struct Hash { Table* table; void FUN_00953720(RefObj**); };
struct Key { RefObj* ref; };
struct Arg;
struct Sink { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Add(void*,Node*,Value*,bool*); };
struct Arg { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void* Process(); char pad[0x68]; Sink sink; Key* FUN_0097DC20(); };
struct Owner { char pad[0xa14]; Hash hash; };
namespace GMemory { void __stdcall Free(void*); }
int __fastcall FUN_0097C0A0(Table**,void*,RefObj**,unsigned);
void __fastcall FUN_00956380(Table**,void*,RefObj***);
// Processes a hash chain, retaining marked nodes and releasing the others.
// FUNCTION: 0x00958480
void __fastcall FUN_00958480(Owner* self, void*, Arg* arg) {
 Key* key=arg->FUN_0097DC20();
 RefObj** obj=&key->ref;
 obj += 3;
 Hash* hash=&self->hash;
 Table* table=hash->table;

 if (!table) return;
 int index=((int (__thiscall *)(Table**, RefObj**, unsigned))FUN_0097C0A0)(&hash->table,obj,(*obj)->hash & table->mask);
 if(index<0) return;
 Entry* entry=&table->entries[index];
 if(!entry) return;
 Node* initial=entry->node;
 Node* head=0;
 Node* tail=0;
 for(Node* node=initial; node;) {
  bool flag=false;
  arg->sink.Add(arg->Process(),node,&node->value,&flag);
  Node* next=node->next;
  if(node->keep) {
   if(!head) head=tail=node;
   else { tail->next=node; tail=node; }
   node->next=0;
  } else {
   if(node->value.type>=5) node->value.FUN_00983360();
   RefObj* ref=node->ref;
   if(--ref->refs==0) ref->FUN_009802B0();
   GMemory::Free(node);
  }
  node=next;
 }
 if(head) {
  if(head==initial) return;
  RefObj** k=obj;
  Node** p=&head;
  struct Pair { RefObj** key; Node** value; } pair={k,p};
  ((void (__thiscall *)(Table**, RefObj***))FUN_00956380)(&hash->table,(RefObj***)&pair);
 } else hash->FUN_00953720(obj);
}

