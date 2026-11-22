struct Value {
 unsigned char type, pad1, pad2, pad3; int data[3];
 Value() { type = 0; }
 void FUN_00983360();
 Value* FUN_00982A50(const Value*);
 void FUN_00983480(const Value*);
};
struct State { Value* top; Value* first; Value* end; int unk0c; int unk10; int pages; };
struct Context;
void __fastcall FUN_00925520(State*);
void __fastcall FUN_00926290(Context*);
void __fastcall FUN_00980BF0(State*);
Value* __fastcall FUN_00982A50(Value*,void*,const Value*);
void __fastcall FUN_00983480(Value*,void*,const Value*);
struct GASFnCall;
struct Wrapper { void FUN_00980CD0(GASFnCall*, int); };
struct HashKeyObj { unsigned unk0, unk04, unk08, refs, hash; };
struct Key { HashKeyObj* obj; };
struct Item { int pad[3]; Value val; };
struct Entry { int a; Item item; int pad[1]; };
struct Table { int a; unsigned mask; int b; Entry entries[1]; };
struct HashSetT { Table* table; int FUN_0099B9D0(Key*, unsigned); void* FUN_0099C900(Key*); };
struct GASFnCall {
 virtual ~GASFnCall() throw() { FUN_00980BF0((State*)((char*)this+12)); }
 int unk04, unk08; int data[6];
 GASFnCall(Value*, void*, void*, int, int);
};
struct Env { void** vt; int pad04; void** refvt; int pad0c; int pad10[23]; };
struct Receiver;
struct ReceiverVtable { void* p[5]; Env* (__thiscall *getEnv)(Receiver*); };
struct Interface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void get(void*, Key*, Value*); };
struct Receiver { ReceiverVtable* vt; int pad[3]; Interface iface; int pad14[5]; HashSetT* set; };
struct Frame { int pad[2]; State stack; int pad20[23]; unsigned char version; };
// Looks up a property and invokes its handler with four values.
// FUNCTION: 0x0099D3C0
bool __fastcall FUN_0099D3C0(Receiver* self, void*, Frame* frame, Key* key, Value* arg, Value* result) {
 Value property;
 Interface* log;
 log = &self->iface;
 self->iface.get(frame, key, &property);
 HashSetT* set = self->set;
 Value returned; returned.type = 0;
 Item* item;
 if (frame->version > 6) {
  Table* table = set->table;
  if (!table) goto fail_property;
  int index = set->FUN_0099B9D0(key, key->obj->hash & table->mask);
  if (index < 0) goto fail_property;
  Entry* entry = (Entry*)((char*)table + 12 + index*36);
  if (!entry) goto fail_property;
  item = &entry->item;
 } else item = (Item*)set->FUN_0099C900(key);
 if (!item || !self->set) goto fail_returned;
 {
 State* s = &frame->stack;
 s->top++;
 if (s->top >= s->end) FUN_00925520(s);
 if (s->top) s->top->FUN_00982A50(&item->val);
 s->top++;
 if (s->top >= s->end) FUN_00925520(s);
 if (s->top) s->top->FUN_00982A50(arg);
 s->top++;
 if (s->top >= s->end) FUN_00925520(s);
 if (s->top) s->top->FUN_00982A50(&property);
 Value k; k.type = 5; k.data[0] = (int)key->obj; ++key->obj->refs;
 s->top++;
 if (s->top >= s->end) FUN_00925520(s);
 if (s->top) s->top->FUN_00982A50(&k);
 if (k.type >= 5) k.FUN_00983360();
 Env* env = self->vt->getEnv(self);
 Interface* log2;
 if (env) { ((void (__thiscall *)(Env*))env->refvt[0])(env); log2 = (Interface*)((char*)env + 0x6c); }
 else log2 = log;
 int callbuf[9];
 GASFnCall* call = (GASFnCall*)callbuf;
 int index2 = (int)(s->top - s->first) + s->pages*32 - 32;
 ((Wrapper*)item)->FUN_00980CD0(&call->GASFnCall::GASFnCall(&returned, log2, frame, 4, index2), 0);
 call->GASFnCall::~GASFnCall();
 for (int i = 4; i; --i) {
  if (s->top->type >= 5) s->top->FUN_00983360();
  --s->top;
  if (s->top < s->first) FUN_00926290((Context*)s);
 }
 result->FUN_00983480(&returned);
 if (env) ((void (__fastcall *)(Env*, int))env->refvt[1])(env, 0);
 if (returned.type >= 5) returned.FUN_00983360();
 if (property.type >= 5) property.FUN_00983360();
 return true;
 }
fail_returned:
 if (returned.type >= 5) returned.FUN_00983360();
fail_property:
 if (property.type >= 5) property.FUN_00983360();
 return false;
}
