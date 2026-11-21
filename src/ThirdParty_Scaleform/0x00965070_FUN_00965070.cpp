struct Outer;
struct Node;
struct Data { char pad[0x14]; int value; };
struct Ref { Data* data; };
struct Node { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f24(Ref*); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual int f38(); virtual void f3c(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void unused24(); virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29(); virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34(); virtual void f35(); virtual void f36(); virtual unsigned f94(); char pad4[0x20]; Node* next; char pad28[0x42]; unsigned char flags; };
struct OuterVTable { void* slots[16]; void* (__thiscall *f40)(Outer*); };
struct Collection { void FUN_009DB570(int, Node*); };
struct Outer { OuterVTable* v; char pad4[0xa0]; Collection collection; };
void __fastcall FUN_00964E90(Outer*);
void* __fastcall FUN_0097B210(void*);
struct Target { void FUN_00958480(void*); };
// Adds a node, updates its flags, and performs type-dependent processing.
// FUNCTION: 0x00965070
void __fastcall FUN_00965070(Outer* self, void*, int a, Node* node, Ref* ref) {
 if (ref->data->value) node->f24(ref);
 for (Node* p = node->next; p; p = p->next) {
  if (p->f38()) { node->flags |= 1; node->f3c(); break; }
 }
 self->collection.FUN_009DB570(a, node);
 if (ref->data->value) switch (node->f94()) { case 2: case 3: case 4: case 5: {
  void* p = FUN_0097B210(node);
  ((Target*)self->v->f40(self))->FUN_00958480(p); break; }
 }
 FUN_00964E90(self);
}



