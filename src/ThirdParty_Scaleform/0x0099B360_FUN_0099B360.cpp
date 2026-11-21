struct RefCount { char pad[12]; int count; };
struct Fallback;
struct ScaleformTarget { RefCount* value; };
struct ScaleformCaller { char pad[16]; ScaleformTarget* FUN_00982D00(Fallback*); };
struct RefThingCtor { unsigned char tag; unsigned char pad1, pad2, pad3; RefCount* value; int pad8[2]; RefThingCtor* FUN_00982C00(RefCount*); void FUN_00983360(); __forceinline void Set(RefCount* p) { if (tag >= 5) FUN_00983360(); tag = 5; value = p; ++p->count; } };
struct Fallback { char pad[0x78]; struct Context* context; };
struct Context { char pad[0x134]; RefCount* unk134; int unk138; RefCount* unk13C; };
struct Object { virtual void f0(); virtual void f1(); virtual int f2(); };
struct Args { int unk0; RefThingCtor* result; Object* object; char pad[12]; Fallback* fallback; };
// Sets the result to a context value or a value obtained from the input object.
// FUNCTION: 0x0099B360
void FUN_0099B360(Args* a) {
 if (a->object->f2() == 0x17) { Context* c = a->fallback->context; RefThingCtor* r = a->result; if (r->tag >= 5) r->FUN_00983360(); r->tag = 5; r->value = c->unk134; ++r->value->count; return; }
 switch (a->object->f2()) { case 2: case 3: case 4: case 5: {
  RefThingCtor temp;
  RefCount* p = a->object ? (RefCount*)((char*)a->object - 0x6c) : 0;
  ScaleformTarget* target = ((ScaleformCaller*)temp.FUN_00982C00(p))->FUN_00982D00(a->fallback);
  RefThingCtor* r = a->result; if (r->tag >= 5) r->FUN_00983360(); r->tag = 5; r->value = target->value; ++r->value->count;
  if (temp.tag >= 5) temp.FUN_00983360();
 break; } default: { Context* c = a->fallback->context; RefThingCtor* r = a->result; if (r->tag >= 5) r->FUN_00983360(); r->tag = 5; r->value = c->unk13C; ++r->value->count; } }
}



